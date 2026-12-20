// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Internal C11 compositor helpers included by `shim/raven_bridge.c`.
// Implements 4-corner border-radius, 4-corner rounded clipping (with Vulkan
// zero-copy SPIR-V image/SVG/subrect shader + C11 fallback), pixel-space CSS
// linear/radial gradients, inset & cutout shadows, 2D affine transform stack,
// image subrects, and bounded software offscreen layers.

#ifndef GOOSE_RAVEN_COMPOSITOR_H
#define GOOSE_RAVEN_COMPOSITOR_H

// ============================================================================
// Pure-C11 finite/trig/sideband/SDF utilities (zero <math.h> dependency)
// ============================================================================

static int gr_is_finite(float v) {
    uint32_t bits = 0;
    memcpy(&bits, &v, sizeof(bits));
    return (bits & 0x7F800000u) != 0x7F800000u;
}

static float gr_clampf(float v, float lo, float hi) {
    if (!(v >= lo)) { return lo; }
    if (v > hi) { return hi; }
    return v;
}

static float gr_minf(float a, float b) {
    return (a < b) ? a : b;
}

static float gr_maxf(float a, float b) {
    return (a > b) ? a : b;
}

static float gr_floorf(float v) {
    if (!gr_is_finite(v)) { return 0.0f; }
    if (v > 2147483520.0f || v < -2147483520.0f) { return v; }
    int32_t i = (int32_t)v;
    float fi = (float)i;
    return (fi > v) ? (fi - 1.0f) : fi;
}

static void gr_sin_cos_deg(float deg, float *out_s, float *out_c) {
    if (!gr_is_finite(deg) || gr_fabsf(deg) > 1e7f) {
        *out_s = 0.0f;
        *out_c = 1.0f;
        return;
    }
    // Range-reduce to [-45, 45] deg using quadrant index q.
    float qf = gr_floorf(deg * (1.0f / 90.0f) + 0.5f);
    float rem_deg = deg - qf * 90.0f;
    float x = rem_deg * 0.017453292519943295f;
    float x2 = x * x;
    float s = x * (1.0f - x2 * (1.0f / 6.0f - x2 * (1.0f / 120.0f - x2 * (1.0f / 5040.0f))));
    float c = 1.0f - x2 * (0.5f - x2 * (1.0f / 24.0f - x2 * (1.0f / 720.0f - x2 * (1.0f / 40320.0f))));
    int32_t q = (int32_t)qf;
    int quad = (int)(((uint32_t)q) & 3u);
    if (quad == 0) {
        *out_s = s;
        *out_c = c;
    } else if (quad == 1) {
        *out_s = c;
        *out_c = -s;
    } else if (quad == 2) {
        *out_s = -s;
        *out_c = -c;
    } else {
        *out_s = -c;
        *out_c = s;
    }
}

static float gr_atan_unit(float z) {
    float offset = 0.0f;
    float u = z;
    if (z > 0.41421356237f) {
        offset = 0.78539816339f;
        u = (z - 1.0f) / (z + 1.0f);
    }
    float u2 = u * u;
    float p = u * (1.0f - u2 * (1.0f / 3.0f
        - u2 * (1.0f / 5.0f
        - u2 * (1.0f / 7.0f
        - u2 * (1.0f / 9.0f
        - u2 * (1.0f / 11.0f))))));
    return offset + p;
}

static float gr_atan2f(float y, float x) {
    if (!gr_is_finite(y) || !gr_is_finite(x)) {
        return 0.0f;
    }
    float ax = gr_fabsf(x);
    float ay = gr_fabsf(y);
    if (ax == 0.0f && ay == 0.0f) {
        return 0.0f;
    }
    float a = (ay > ax) ? (1.57079632679f - gr_atan_unit(ax / ay)) : gr_atan_unit(ay / ax);
    if (x < 0.0f) {
        a = 3.14159265359f - a;
    }
    if (y < 0.0f) {
        a = -a;
    }
    return a;
}

static uint32_t gr_read_u32_le(const uint8_t *p) {
    return (uint32_t)p[0]
        | ((uint32_t)p[1] << 8)
        | ((uint32_t)p[2] << 16)
        | ((uint32_t)p[3] << 24);
}

static float gr_read_f32_le(const uint8_t *p) {
    uint32_t bits = gr_read_u32_le(p);
    float v = 0.0f;
    memcpy(&v, &bits, sizeof(v));
    return v;
}

static uint64_t gr_fnv1a_bytes(uint64_t h, const void *data, size_t len) {
    const uint8_t *p = (const uint8_t *)data;
    for (size_t i = 0; i < len; i++) {
        h ^= (uint64_t)p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

static uint64_t gr_fnv1a_u32(uint64_t h, uint32_t v) {
    return gr_fnv1a_bytes(h, &v, sizeof(v));
}

static uint64_t gr_fnv1a_i32(uint64_t h, int32_t v) {
    return gr_fnv1a_bytes(h, &v, sizeof(v));
}

static float gr_hash_dither(int px, int py) {
    uint32_t h1 = (uint32_t)px * 374761393u + (uint32_t)py * 668265263u;
    h1 = (h1 ^ (h1 >> 13)) * 1274126177u;
    h1 ^= (h1 >> 16);
    uint32_t h2 = h1 * 2246822519u + 3266489917u;
    h2 ^= (h2 >> 15);
    float u1 = (float)(h1 & 0xFFFFu) * (1.0f / 65536.0f);
    float u2 = (float)(h2 & 0xFFFFu) * (1.0f / 65536.0f);
    return (u1 - u2) * 0.5f;
}

static int gr_sideband_slice(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    const uint8_t     **out_ptr,
    size_t             *out_len
) {
    size_t ts = (size_t)c->text_start;
    size_t tl = (size_t)c->text_len;
    if (tl == 0u) {
        *out_ptr = NULL;
        *out_len = 0u;
        return 1;
    }
    if (!slot->text_buf || ts > slot->text_len || tl > slot->text_len - ts) {
        *out_ptr = NULL;
        *out_len = 0u;
        return 0;
    }
    *out_ptr = slot->text_buf + ts;
    *out_len = tl;
    return 1;
}

static GrRadii8 gr_radii8_zero(void) {
    GrRadii8 z;
    memset(&z, 0, sizeof(z));
    return z;
}

static void gr_clamp_radii8(float w, float h, const GrRadii8 *in_r, GrRadii8 *out_r) {
    if (!gr_is_finite(w) || !gr_is_finite(h) || w <= 0.0f || h <= 0.0f) {
        *out_r = gr_radii8_zero();
        return;
    }
    float rx[4], ry[4];
    for (int i = 0; i < 4; i++) {
        rx[i] = (gr_is_finite(in_r->rx[i]) && in_r->rx[i] > 0.0f) ? in_r->rx[i] : 0.0f;
        ry[i] = (gr_is_finite(in_r->ry[i]) && in_r->ry[i] > 0.0f) ? in_r->ry[i] : 0.0f;
        // CSS Backgrounds 3 §5.1: if either axis of a corner is 0, the corner is square.
        if (rx[i] <= 0.0f || ry[i] <= 0.0f) {
            rx[i] = 0.0f;
            ry[i] = 0.0f;
        }
    }
    // CSS Backgrounds 3 §5.5 overlapping corner reduction across horizontal and vertical axes.
    float f = 1.0f;
    if (rx[0] + rx[1] > w) { f = gr_minf(f, w / (rx[0] + rx[1])); }
    if (rx[3] + rx[2] > w) { f = gr_minf(f, w / (rx[3] + rx[2])); }
    if (ry[0] + ry[3] > h) { f = gr_minf(f, h / (ry[0] + ry[3])); }
    if (ry[1] + ry[2] > h) { f = gr_minf(f, h / (ry[1] + ry[2])); }
    if (f < 1.0f) {
        for (int i = 0; i < 4; i++) {
            rx[i] *= f;
            ry[i] *= f;
        }
    }
    for (int i = 0; i < 4; i++) {
        out_r->rx[i] = rx[i];
        out_r->ry[i] = ry[i];
    }
}

static int gr_radii8_is_circular(const GrRadii8 *r) {
    for (int i = 0; i < 4; i++) {
        if (gr_fabsf(r->rx[i] - r->ry[i]) > 0.01f) {
            return 0;
        }
    }
    return 1;
}

static int gr_radii8_is_uniform_circular(const GrRadii8 *r) {
    if (!gr_radii8_is_circular(r)) {
        return 0;
    }
    return gr_fabsf(r->rx[0] - r->rx[1]) <= 0.01f
        && gr_fabsf(r->rx[0] - r->rx[2]) <= 0.01f
        && gr_fabsf(r->rx[0] - r->rx[3]) <= 0.01f;
}

static float gr_radii8_max(const GrRadii8 *r) {
    float m = 0.0f;
    for (int i = 0; i < 4; i++) {
        m = gr_maxf(m, gr_maxf(r->rx[i], r->ry[i]));
    }
    return m;
}

static int gr_extract_radii8(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    float               w,
    float               h,
    GrRadii8           *out_r,
    size_t             *out_off
) {
    *out_off = 0u;
    int has_r4 = ((c->flags & GR_DL_FLAG_RADII4) != 0u);
    int has_r8 = ((c->flags & GR_DL_FLAG_RADII8) != 0u);
    if (has_r4 && has_r8) {
        return 0;
    }
    if (has_r8) {
        const uint8_t *sb = NULL;
        size_t sb_len = 0u;
        if (!gr_sideband_slice(slot, c, &sb, &sb_len) || sb_len < 32u) {
            return 0;
        }
        GrRadii8 raw;
        for (int i = 0; i < 4; i++) {
            raw.rx[i] = gr_read_f32_le(sb + (size_t)i * 8u);
            raw.ry[i] = gr_read_f32_le(sb + (size_t)i * 8u + 4u);
            if (!gr_is_finite(raw.rx[i]) || !gr_is_finite(raw.ry[i])) {
                return 0;
            }
        }
        gr_clamp_radii8(w, h, &raw, out_r);
        *out_off = 32u;
        return 1;
    }
    if (has_r4) {
        const uint8_t *sb = NULL;
        size_t sb_len = 0u;
        if (!gr_sideband_slice(slot, c, &sb, &sb_len) || sb_len < 16u) {
            return 0;
        }
        GrRadii8 raw;
        for (int i = 0; i < 4; i++) {
            float v = gr_read_f32_le(sb + (size_t)i * 4u);
            if (!gr_is_finite(v)) {
                return 0;
            }
            raw.rx[i] = v;
            raw.ry[i] = v;
        }
        gr_clamp_radii8(w, h, &raw, out_r);
        *out_off = 16u;
        return 1;
    }
    if (!gr_is_finite(c->p0)) {
        return 0;
    }
    float u = (c->p0 > 0.0f) ? c->p0 : 0.0f;
    GrRadii8 raw = { { u, u, u, u }, { u, u, u, u } };
    gr_clamp_radii8(w, h, &raw, out_r);
    return 1;
}

static int gr_extract_layer_radii8(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    float               w,
    float               h,
    GrRadii8           *out_r,
    size_t             *out_off
) {
    if ((c->flags & (GR_DL_FLAG_RADII4 | GR_DL_FLAG_RADII8)) != 0u) {
        return gr_extract_radii8(slot, c, w, h, out_r, out_off);
    }
    *out_r = gr_radii8_zero();
    *out_off = 0u;
    return 1;
}

// Analytical gradient-normalized signed distance to an ellipse quadrant (`dx, dy >= 0`).
// Exact at circular corners (`rx == ry`) and exact unit gradient on elliptical boundaries.
static float gr_sd_ellipse_quadrant(float dx, float dy, float rx, float ry) {
    if (gr_fabsf(rx - ry) <= 0.01f) {
        return gr_sqrtf(dx * dx + dy * dy) - rx;
    }
    if (rx <= 1e-4f || ry <= 1e-4f) {
        return gr_maxf(dx - rx, dy - ry);
    }
    float qx = dx / rx;
    float qy = dy / ry;
    float k0 = gr_sqrtf(qx * qx + qy * qy);
    if (k0 < 1e-6f) {
        return -gr_minf(rx, ry);
    }
    float gx = qx / rx;
    float gy = qy / ry;
    float k1 = gr_sqrtf(gx * gx + gy * gy);
    if (k1 < 1e-9f) {
        return -gr_minf(rx, ry);
    }
    return k0 * (k0 - 1.0f) / k1;
}

// Signed distance to a CSS 8-radius elliptical rounded box in local `[0..w] x [0..h]` coords.
static float gr_sd_round_box8_local(float lx, float ly, float w, float h, const GrRadii8 *r) {
    if (r->rx[0] > 0.0f && r->ry[0] > 0.0f && lx < r->rx[0] && ly < r->ry[0]) {
        return gr_sd_ellipse_quadrant(r->rx[0] - lx, r->ry[0] - ly, r->rx[0], r->ry[0]);
    }
    if (r->rx[1] > 0.0f && r->ry[1] > 0.0f && lx > w - r->rx[1] && ly < r->ry[1]) {
        return gr_sd_ellipse_quadrant(lx - (w - r->rx[1]), r->ry[1] - ly, r->rx[1], r->ry[1]);
    }
    if (r->rx[2] > 0.0f && r->ry[2] > 0.0f && lx > w - r->rx[2] && ly > h - r->ry[2]) {
        return gr_sd_ellipse_quadrant(lx - (w - r->rx[2]), ly - (h - r->ry[2]), r->rx[2], r->ry[2]);
    }
    if (r->rx[3] > 0.0f && r->ry[3] > 0.0f && lx < r->rx[3] && ly > h - r->ry[3]) {
        return gr_sd_ellipse_quadrant(r->rx[3] - lx, ly - (h - r->ry[3]), r->rx[3], r->ry[3]);
    }
    float dx = gr_maxf(-lx, lx - w);
    float dy = gr_maxf(-ly, ly - h);
    if (dx > 0.0f && dy > 0.0f) {
        return gr_sqrtf(dx * dx + dy * dy);
    }
    return gr_maxf(dx, dy);
}

static void gr_calc_bounded_dims(
    float    w,
    float    h,
    int      max_dim,
    uint32_t max_pixels,
    int      min_dim,
    int     *out_w,
    int     *out_h,
    float   *out_scale
) {
    float max_side = gr_maxf(w, h);
    float sc = (max_side > (float)max_dim) ? ((float)max_dim / max_side) : 1.0f;
    float area = (w * sc) * (h * sc);
    if (area > (float)max_pixels && area > 1.0f) {
        sc *= gr_sqrtf((float)max_pixels / area);
    }
    int ow = (int)gr_clampf(w * sc + 0.5f, (float)min_dim, (float)max_dim);
    int oh = (int)gr_clampf(h * sc + 0.5f, (float)min_dim, (float)max_dim);
    while ((uint64_t)(uint32_t)ow * (uint64_t)(uint32_t)oh > (uint64_t)max_pixels) {
        if (ow >= oh && ow > min_dim) { ow--; }
        else if (oh > min_dim) { oh--; }
        else { break; }
    }
    *out_w = ow;
    *out_h = oh;
    *out_scale = sc;
}

// ============================================================================
// 2D Affine Transform Stack (`GrMat2D`, typedef in raven_bridge.c)
// ============================================================================

static GrMat2D gr_mat_identity(void) {
    GrMat2D m = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    return m;
}

static GrMat2D gr_mat_mul(GrMat2D p, GrMat2D q) {
    GrMat2D out;
    out.a  = p.a * q.a + p.c * q.b;
    out.b  = p.b * q.a + p.d * q.b;
    out.c  = p.a * q.c + p.c * q.d;
    out.d  = p.b * q.c + p.d * q.d;
    out.tx = p.a * q.tx + p.c * q.ty + p.tx;
    out.ty = p.b * q.tx + p.d * q.ty + p.ty;
    return out;
}

static int gr_mat_is_finite(GrMat2D m) {
    return gr_is_finite(m.a) && gr_is_finite(m.b) && gr_is_finite(m.c)
        && gr_is_finite(m.d) && gr_is_finite(m.tx) && gr_is_finite(m.ty);
}

static int gr_mat_is_axis_aligned(GrMat2D m) {
    return gr_fabsf(m.b) < 1e-4f && gr_fabsf(m.c) < 1e-4f;
}

static void gr_mat_apply(GrMat2D m, float x, float y, float *ox, float *oy) {
    *ox = m.a * x + m.c * y + m.tx;
    *oy = m.b * x + m.d * y + m.ty;
}

static int gr_mat_invert(GrMat2D m, GrMat2D *out) {
    float det = m.a * m.d - m.b * m.c;
    if (!gr_is_finite(det) || gr_fabsf(det) < 1e-9f) {
        return 0;
    }
    float inv_det = 1.0f / det;
    out->a  =  m.d * inv_det;
    out->b  = -m.b * inv_det;
    out->c  = -m.c * inv_det;
    out->d  =  m.a * inv_det;
    out->tx = -(out->a * m.tx + out->c * m.ty);
    out->ty = -(out->b * m.tx + out->d * m.ty);
    return gr_mat_is_finite(*out);
}

static void gr_mat_transform_aabb(
    GrMat2D m,
    float   x,
    float   y,
    float   w,
    float   h,
    float  *ax0,
    float  *ay0,
    float  *ax1,
    float  *ay1
) {
    float cx[4], cy[4];
    gr_mat_apply(m, x, y, &cx[0], &cy[0]);
    gr_mat_apply(m, x + w, y, &cx[1], &cy[1]);
    gr_mat_apply(m, x + w, y + h, &cx[2], &cy[2]);
    gr_mat_apply(m, x, y + h, &cx[3], &cy[3]);
    float x0 = cx[0], x1 = cx[0], y0 = cy[0], y1 = cy[0];
    for (int i = 1; i < 4; i++) {
        if (cx[i] < x0) { x0 = cx[i]; }
        if (cx[i] > x1) { x1 = cx[i]; }
        if (cy[i] < y0) { y0 = cy[i]; }
        if (cy[i] > y1) { y1 = cy[i]; }
    }
    *ax0 = x0;
    *ay0 = y0;
    *ax1 = x1;
    *ay1 = y1;
}

static int gr_mat_transform_rect_aa8(
    GrMat2D         m,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *in_r,
    float          *ox,
    float          *oy,
    float          *ow,
    float          *oh,
    GrRadii8       *out_r
) {
    float cw = (w > 0.0f) ? w : 0.0f;
    float ch = (h > 0.0f) ? h : 0.0f;
    float x0 = m.a * x + m.tx;
    float x1 = m.a * (x + cw) + m.tx;
    float y0 = m.d * y + m.ty;
    float y1 = m.d * (y + ch) + m.ty;
    if (!gr_is_finite(x0) || !gr_is_finite(x1) || !gr_is_finite(y0) || !gr_is_finite(y1)) {
        *ox = *oy = *ow = *oh = 0.0f;
        *out_r = gr_radii8_zero();
        return 0;
    }
    int flip_x = (x1 < x0);
    int flip_y = (y1 < y0);
    *ox = flip_x ? x1 : x0;
    *oy = flip_y ? y1 : y0;
    *ow = gr_fabsf(x1 - x0);
    *oh = gr_fabsf(y1 - y0);
    if (!gr_is_finite(*ow) || !gr_is_finite(*oh)) {
        *ox = *oy = *ow = *oh = 0.0f;
        *out_r = gr_radii8_zero();
        return 0;
    }
    float sx = gr_fabsf(m.a);
    float sy = gr_fabsf(m.d);
    GrRadii8 tr;
    for (int i = 0; i < 4; i++) {
        tr.rx[i] = in_r->rx[i] * sx;
        tr.ry[i] = in_r->ry[i] * sy;
    }
    if (flip_x) {
        float t0 = tr.rx[0]; tr.rx[0] = tr.rx[1]; tr.rx[1] = t0;
        float t3 = tr.rx[3]; tr.rx[3] = tr.rx[2]; tr.rx[2] = t3;
        float u0 = tr.ry[0]; tr.ry[0] = tr.ry[1]; tr.ry[1] = u0;
        float u3 = tr.ry[3]; tr.ry[3] = tr.ry[2]; tr.ry[2] = u3;
    }
    if (flip_y) {
        float t0 = tr.rx[0]; tr.rx[0] = tr.rx[3]; tr.rx[3] = t0;
        float t1 = tr.rx[1]; tr.rx[1] = tr.rx[2]; tr.rx[2] = t1;
        float u0 = tr.ry[0]; tr.ry[0] = tr.ry[3]; tr.ry[3] = u0;
        float u1 = tr.ry[1]; tr.ry[1] = tr.ry[2]; tr.ry[2] = u1;
    }
    gr_clamp_radii8(*ow, *oh, &tr, out_r);
    return 1;
}

// ============================================================================
// Vulkan SPIR-V GPU fragment shader helpers (`Rshader_create` + `Rdraw_shader`)
// ============================================================================

// Defense(shader_compile_latch): sets tried_flag before calling Rshader_create
// so broken or unsupported SPIR-V is not recompiled on every paint callback.
// Cost: repeated shader creation stalls frame pacing on drivers lacking SPIR-V.
static GrRid ensure_vulkan_shader(
    const uint32_t *spv,
    size_t          spv_bytes,
    GrRid          *slot_id,
    int            *tried_flag
) {
    if (!g_gfx.use_vulkan_shaders) {
        return GR_R_INVALID_ID;
    }
    if (rid_valid(*slot_id)) {
        return *slot_id;
    }
    if (*tried_flag) {
        return GR_R_INVALID_ID;
    }
    *tried_flag = 1;
    GrRid sh = g_gfx.api.Rshader_create(spv, spv_bytes, 0u);
    if (rid_valid(sh) && g_gfx.api.Rshader_is_valid(sh)) {
        *slot_id = sh;
        return sh;
    }
    if (rid_valid(sh)) {
        g_gfx.api.Rshader_destroy(sh);
    }
    return GR_R_INVALID_ID;
}

static GrRid ensure_vulkan_image_uv_shader(void) {
    return ensure_vulkan_shader(
        g_gr_spv_image_uv, sizeof(g_gr_spv_image_uv),
        &g_gfx.shader_image_uv, &g_gfx.shader_image_uv_tried
    );
}

static GrRid ensure_vulkan_round_rect_shader(void) {
    return ensure_vulkan_shader(
        g_gr_spv_round_rect, sizeof(g_gr_spv_round_rect),
        &g_gfx.shader_round_rect, &g_gfx.shader_round_rect_tried
    );
}

static GrRid ensure_vulkan_grad_linear_shader(void) {
    return ensure_vulkan_shader(
        g_gr_spv_grad_linear, sizeof(g_gr_spv_grad_linear),
        &g_gfx.shader_grad_linear, &g_gfx.shader_grad_linear_tried
    );
}

static GrRid ensure_vulkan_grad_radial_shader(void) {
    return ensure_vulkan_shader(
        g_gr_spv_grad_radial, sizeof(g_gr_spv_grad_radial),
        &g_gfx.shader_grad_radial, &g_gfx.shader_grad_radial_tried
    );
}

static GrRid ensure_vulkan_shadow_shader(void) {
    return ensure_vulkan_shader(
        g_gr_spv_shadow, sizeof(g_gr_spv_shadow),
        &g_gfx.shader_shadow, &g_gfx.shader_shadow_tried
    );
}

static float gr_pack_radii_pair(float rx, float ry, float w, float h) {
    uint32_t qx = (uint32_t)gr_clampf((rx / w) * 4092.0f + 0.5f, 0.0f, 4092.0f);
    uint32_t qy = (uint32_t)gr_clampf((ry / h) * 4092.0f + 0.5f, 0.0f, 4092.0f);
    return (float)(qx * 4096u + qy);
}

static int try_draw_round_rect_gpu(
    GrRPainter     *painter,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *radii,
    float           outline_thick,
    float           r,
    float           g,
    float           b,
    float           a
) {
    if (w <= 0.0f || h <= 0.0f) {
        return 0;
    }
    GrRid sh = ensure_vulkan_round_rect_shader();
    if (!rid_valid(sh)) {
        return 0;
    }
    RavenShaderLookArg look;
    g_gfx.api.Rshader_look_init(&look);
    look.color[0] = r;
    look.color[1] = g;
    look.color[2] = b;
    look.color[3] = a;
    look.radius = (outline_thick > 0.0f) ? gr_minf(outline_thick, gr_minf(w, h) * 0.5f) : 0.0f;
    for (int i = 0; i < 4; i++) {
        look.params[i] = gr_pack_radii_pair(radii->rx[i], radii->ry[i], w, h);
    }
    look.animate = GR_R_FALSE;
    look.pointer = GR_R_FALSE;
    g_gfx.api.Rdraw_shader(painter, sh, x, y, w, h, &look);
    return 1;
}

static int try_draw_outer_shadow_gpu(
    GrRPainter     *painter,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *radii,
    float           blur,
    float           pad,
    int             cutout,
    float           cut_ox,
    float           cut_oy,
    float           cut_w,
    float           cut_h,
    const GrRadii8 *cut_r,
    float           r,
    float           g,
    float           b,
    float           a
) {
    if (blur <= 0.5f || !gr_radii8_is_uniform_circular(radii)) {
        return 0;
    }
    if (cutout) {
        if (!cut_r || gr_fabsf(cut_ox) > 0.01f || gr_fabsf(cut_oy) > 0.01f
            || gr_fabsf(cut_w - w) > 0.01f || gr_fabsf(cut_h - h) > 0.01f
            || !gr_radii8_is_uniform_circular(cut_r)
            || gr_fabsf(cut_r->rx[0] - radii->rx[0]) > 0.01f)
        {
            return 0;
        }
    }
    float tot_w = w + 2.0f * pad;
    float tot_h = h + 2.0f * pad;
    if (!gr_is_finite(tot_w) || !gr_is_finite(tot_h) || tot_w <= 0.0f || tot_h <= 0.0f) {
        return 0;
    }
    GrRid sh = ensure_vulkan_shadow_shader();
    if (!rid_valid(sh)) {
        return 0;
    }
    RavenShaderLookArg look;
    g_gfx.api.Rshader_look_init(&look);
    look.color[0] = r;
    look.color[1] = g;
    look.color[2] = b;
    look.color[3] = a;
    look.color2[0] = cutout ? 0.5f : 0.0f;
    look.color2[1] = 0.5f;
    look.color2[2] = 0.5f;
    look.color2[3] = 1.0f;
    look.radius = 0.0f;
    look.params[0] = pad / tot_w;
    look.params[1] = pad / tot_h;
    look.params[2] = radii->rx[0] / tot_w;
    look.params[3] = (blur * 0.5f) / tot_w;
    look.animate = GR_R_FALSE;
    look.pointer = GR_R_FALSE;
    g_gfx.api.Rdraw_shader(painter, sh, x - pad, y - pad, tot_w, tot_h, &look);
    return 1;
}

static int try_draw_inset_shadow_gpu(
    GrRPainter     *painter,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *radii,
    float           ox,
    float           oy,
    float           blur,
    float           spread,
    float           r,
    float           g,
    float           b,
    float           a
) {
    if (blur <= 0.5f || !gr_radii8_is_uniform_circular(radii)) {
        return 0;
    }
    if (spread < 0.0f || w - 2.0f * spread <= 0.0f || h - 2.0f * spread <= 0.0f) {
        return 0;
    }
    if (gr_fabsf(ox) > w || gr_fabsf(oy) > h) {
        return 0;
    }
    GrRid sh = ensure_vulkan_shadow_shader();
    if (!rid_valid(sh)) {
        return 0;
    }
    float hr = (radii->rx[0] > 0.0f) ? gr_maxf(0.0f, radii->rx[0] - spread) : 0.0f;
    RavenShaderLookArg look;
    g_gfx.api.Rshader_look_init(&look);
    look.color[0] = r;
    look.color[1] = g;
    look.color[2] = b;
    look.color[3] = a;
    look.color2[0] = 1.0f;
    look.color2[1] = 0.5f + ox / (2.0f * w);
    look.color2[2] = 0.5f + oy / (2.0f * h);
    look.color2[3] = 1.0f;
    look.radius = radii->rx[0];
    look.params[0] = spread / w;
    look.params[1] = spread / h;
    look.params[2] = hr / w;
    look.params[3] = (blur * 0.5f) / w;
    look.animate = GR_R_FALSE;
    look.pointer = GR_R_FALSE;
    g_gfx.api.Rdraw_shader(painter, sh, x, y, w, h, &look);
    return 1;
}

static int try_draw_image_uv_gpu(
    GrRPainter        *painter,
    GrRid              tex_id,
    float              dx,
    float              dy,
    float              dw,
    float              dh,
    const float        uv[4],
    float              r,
    float              g,
    float              b,
    float              a,
    const GrClipEntry *clips,
    int                clip_depth
) {
    GrRid sh = ensure_vulkan_image_uv_shader();
    if (!rid_valid(sh)) {
        return 0;
    }
    // Count affecting rounded clips; GPU single-pass handles 0 or 1 uniform rounded clip.
    int rclip_idx = -1;
    int rclip_cnt = 0;
    for (int i = 0; i < clip_depth; i++) {
        if (!clips[i].has_radius) { continue; }
        float cr_max = gr_radii8_max(&clips[i].radii);
        float rx = clips[i].x - dx;
        float ry = clips[i].y - dy;
        if ((rx + cr_max <= 0.0f && rx + clips[i].w - cr_max >= dw)
            || (ry + cr_max <= 0.0f && ry + clips[i].h - cr_max >= dh))
        {
            continue;
        }
        rclip_cnt++;
        rclip_idx = i;
    }
    if (rclip_cnt > 1) {
        return 0;
    }
    if (rclip_cnt == 1 && !gr_radii8_is_uniform_circular(&clips[rclip_idx].radii)) {
        return 0;
    }

    RavenShaderLookArg look;
    g_gfx.api.Rshader_look_init(&look);
    look.color[0] = r;
    look.color[1] = g;
    look.color[2] = b;
    look.color[3] = a;
    look.texture = tex_id;
    look.animate = GR_R_FALSE;
    look.pointer = GR_R_FALSE;

    float uw = uv[2] - uv[0];
    float vh = uv[3] - uv[1];
    if (rclip_cnt == 0) {
        look.radius = 0.0f;
        look.params[0] = uv[0];
        look.params[1] = uv[1];
        look.params[2] = uw;
        look.params[3] = vh;
        g_gfx.api.Rdraw_shader(painter, sh, dx, dy, dw, dh, &look);
        return 1;
    }

    const GrClipEntry *cl = &clips[rclip_idx];
    float ix0 = gr_maxf(dx, cl->x);
    float iy0 = gr_maxf(dy, cl->y);
    float ix1 = gr_minf(dx + dw, cl->x + cl->w);
    float iy1 = gr_minf(dy + dh, cl->y + cl->h);
    if (ix1 <= ix0 || iy1 <= iy0) {
        return 1;
    }
    look.radius = cl->radii.rx[0];
    look.params[0] = uv[0] + ((cl->x - dx) / dw) * uw;
    look.params[1] = uv[1] + ((cl->y - dy) / dh) * vh;
    look.params[2] = (cl->w / dw) * uw;
    look.params[3] = (cl->h / dh) * vh;
    g_gfx.api.Rdraw_push_clip_rect(painter, ix0, iy0, ix1 - ix0, iy1 - iy0);
    g_gfx.api.Rdraw_shader(painter, sh, cl->x, cl->y, cl->w, cl->h, &look);
    g_gfx.api.Rdraw_pop_clip_rect(painter);
    return 1;
}

// ============================================================================
// 8-Radius Elliptical / 4-Corner Rounded Rect, Outline & Glass
// ============================================================================

static GrRid resolve_sdf_shape_tex(
    float           w,
    float           h,
    const GrRadii8 *r,
    float           outline_thick
) {
    if (!gr_is_finite(w) || !gr_is_finite(h) || w <= 0.0f || h <= 0.0f) {
        return GR_R_INVALID_ID;
    }
    uint64_t key = 14695981039346656037ULL;
    key = gr_fnv1a_i32(key, 0x53485032);
    key = gr_fnv1a_i32(key, gr_q_halfpx(w));
    key = gr_fnv1a_i32(key, gr_q_halfpx(h));
    for (int i = 0; i < 4; i++) {
        key = gr_fnv1a_i32(key, gr_q_halfpx(r->rx[i]));
        key = gr_fnv1a_i32(key, gr_q_halfpx(r->ry[i]));
    }
    key = gr_fnv1a_i32(key, gr_q_halfpx(outline_thick));

    for (int i = 0; i < GR_GRAD_CACHE_SLOTS; i++) {
        GrGradEntry *e = &g_gfx.grad_cache[i];
        if (e->active && e->hash == key) {
            e->last_use = ++g_gfx.cache_tick;
            e->last_frame = g_gfx.paint_frame_seq;
            return e->tex;
        }
    }

    int slot_idx = -1;
    uint64_t oldest = UINT64_MAX;
    for (int i = 0; i < GR_GRAD_CACHE_SLOTS; i++) {
        if (!g_gfx.grad_cache[i].active) {
            slot_idx = i;
            break;
        }
        if (g_gfx.grad_cache[i].last_frame < g_gfx.paint_frame_seq
            && g_gfx.grad_cache[i].last_use < oldest)
        {
            oldest = g_gfx.grad_cache[i].last_use;
            slot_idx = i;
        }
    }
    if (slot_idx < 0 && !deferred_tex_has_capacity()) {
        return GR_R_INVALID_ID;
    }

    int out_w = 4, out_h = 4;
    float scale = 1.0f;
    gr_calc_bounded_dims(w, h, GR_GRAD_MAX_DIM, GR_GRAD_MAX_PIXELS, 4, &out_w, &out_h, &scale);

    size_t dst_bytes = (size_t)out_w * (size_t)out_h * 4u;
    uint8_t *dst = (uint8_t *)malloc(dst_bytes);
    if (!dst) {
        return GR_R_INVALID_ID;
    }
    float inv_ow = 1.0f / (float)out_w;
    float inv_oh = 1.0f / (float)out_h;
    GrRadii8 raw_ir;
    for (int i = 0; i < 4; i++) {
        raw_ir.rx[i] = gr_maxf(0.0f, r->rx[i] - outline_thick);
        raw_ir.ry[i] = gr_maxf(0.0f, r->ry[i] - outline_thick);
    }
    float iw = w - 2.0f * outline_thick;
    float ih = h - 2.0f * outline_thick;
    GrRadii8 ir = gr_radii8_zero();
    if (outline_thick > 0.0f && iw > 0.0f && ih > 0.0f) {
        gr_clamp_radii8(iw, ih, &raw_ir, &ir);
    }

    for (int py = 0; py < out_h; py++) {
        float ly = ((float)py + 0.5f) * inv_oh * h;
        uint8_t *row = dst + (size_t)py * (size_t)out_w * 4u;
        for (int px = 0; px < out_w; px++) {
            float lx = ((float)px + 0.5f) * inv_ow * w;
            float d_out = gr_sd_round_box8_local(lx, ly, w, h, r);
            float cov = gr_clampf(0.5f - d_out * scale, 0.0f, 1.0f);
            if (outline_thick > 0.0f && iw > 0.0f && ih > 0.0f) {
                float d_in = gr_sd_round_box8_local(lx - outline_thick, ly - outline_thick, iw, ih, &ir);
                float in_cov = gr_clampf(0.5f - d_in * scale, 0.0f, 1.0f);
                cov *= (1.0f - in_cov);
            }
            uint8_t *dp = row + (size_t)px * 4u;
            dp[0] = 255u;
            dp[1] = 255u;
            dp[2] = 255u;
            dp[3] = (uint8_t)gr_clampf(cov * 255.0f + 0.5f, 0.0f, 255.0f);
        }
    }

    GrRid tex = g_gfx.api.Rtexture_create_from_pixels(dst, out_w, out_h);
    free(dst);
    if (!rid_valid(tex)) {
        return GR_R_INVALID_ID;
    }
    if (slot_idx >= 0) {
        GrGradEntry *e = &g_gfx.grad_cache[slot_idx];
        if (e->active && rid_valid(e->tex)) {
            (void)deferred_tex_enqueue(e->tex);
        }
        e->active = 1;
        e->hash = key;
        e->tex = tex;
        e->last_use = ++g_gfx.cache_tick;
        e->last_frame = g_gfx.paint_frame_seq;
    } else if (!deferred_tex_enqueue(tex)) {
        return GR_R_INVALID_ID;
    }
    return tex;
}

static void draw_rect8_raw(
    GrRPainter     *painter,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *radii,
    float           r,
    float           g,
    float           b,
    float           a
) {
    if (w <= 0.0f || h <= 0.0f || a <= 0.001f) {
        return;
    }
    if (gr_radii8_is_uniform_circular(radii)) {
        g_gfx.api.Rdraw_rect(painter, x, y, w, h, radii->rx[0], r, g, b, a);
        return;
    }
    if (try_draw_round_rect_gpu(painter, x, y, w, h, radii, 0.0f, r, g, b, a)) {
        return;
    }
    float half_min = gr_minf(w, h) * 0.5f;
    if (gr_radii8_is_circular(radii) && gr_radii8_max(radii) <= half_min + 0.01f) {
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float qx[4] = { x, x + hw, x + hw, x };
        float qy[4] = { y, y, y + hh, y + hh };
        float qw[4] = { hw, w - hw, w - hw, hw };
        float qh[4] = { hh, hh, h - hh, h - hh };
        for (int q = 0; q < 4; q++) {
            g_gfx.api.Rdraw_push_clip_rect(painter, qx[q], qy[q], qw[q], qh[q]);
            g_gfx.api.Rdraw_rect(painter, x, y, w, h, radii->rx[q], r, g, b, a);
            g_gfx.api.Rdraw_pop_clip_rect(painter);
        }
        return;
    }
    GrRid tex = resolve_sdf_shape_tex(w, h, radii, 0.0f);
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, x, y, w, h, r, g, b, a);
        return;
    }
    g_gfx.api.Rdraw_rect(painter, x, y, w, h, gr_radii8_max(radii), r, g, b, a);
}

static void draw_rect_outline8_raw(
    GrRPainter     *painter,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *radii,
    float           thick,
    float           r,
    float           g,
    float           b,
    float           a
) {
    if (w <= 0.0f || h <= 0.0f || thick <= 0.0f || a <= 0.001f) {
        return;
    }
    if (gr_radii8_is_uniform_circular(radii)) {
        g_gfx.api.Rdraw_rect_outline(painter, x, y, w, h, radii->rx[0], thick, r, g, b, a);
        return;
    }
    if (try_draw_round_rect_gpu(painter, x, y, w, h, radii, thick, r, g, b, a)) {
        return;
    }
    float half_min = gr_minf(w, h) * 0.5f;
    if (gr_radii8_is_circular(radii) && gr_radii8_max(radii) <= half_min + 0.01f) {
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float qx[4] = { x, x + hw, x + hw, x };
        float qy[4] = { y, y, y + hh, y + hh };
        float qw[4] = { hw, w - hw, w - hw, hw };
        float qh[4] = { hh, hh, h - hh, h - hh };
        for (int q = 0; q < 4; q++) {
            g_gfx.api.Rdraw_push_clip_rect(painter, qx[q], qy[q], qw[q], qh[q]);
            g_gfx.api.Rdraw_rect_outline(painter, x, y, w, h, radii->rx[q], thick, r, g, b, a);
            g_gfx.api.Rdraw_pop_clip_rect(painter);
        }
        return;
    }
    GrRid tex = resolve_sdf_shape_tex(w, h, radii, thick);
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, x, y, w, h, r, g, b, a);
        return;
    }
    g_gfx.api.Rdraw_rect_outline(painter, x, y, w, h, gr_radii8_max(radii), thick, r, g, b, a);
}

static void draw_glass8_raw(
    GrRPainter     *painter,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *radii,
    float           r,
    float           g,
    float           b,
    float           a
) {
    if (w <= 0.0f || h <= 0.0f) {
        return;
    }
    if (gr_radii8_is_uniform_circular(radii)) {
        g_gfx.api.Rdraw_glass(painter, x, y, w, h, radii->rx[0], r, g, b, a);
        return;
    }
    float half_min = gr_minf(w, h) * 0.5f;
    if (gr_radii8_is_circular(radii) && gr_radii8_max(radii) <= half_min + 0.01f) {
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float qx[4] = { x, x + hw, x + hw, x };
        float qy[4] = { y, y, y + hh, y + hh };
        float qw[4] = { hw, w - hw, w - hw, hw };
        float qh[4] = { hh, hh, h - hh, h - hh };
        for (int q = 0; q < 4; q++) {
            g_gfx.api.Rdraw_push_clip_rect(painter, qx[q], qy[q], qw[q], qh[q]);
            g_gfx.api.Rdraw_glass(painter, x, y, w, h, radii->rx[q], r, g, b, a);
            g_gfx.api.Rdraw_pop_clip_rect(painter);
        }
        return;
    }
    g_gfx.api.Rdraw_glass(painter, x, y, w, h, gr_minf(gr_radii8_max(radii), half_min), r, g, b, a);
}

static void draw_rect8_with_rounded_clips(
    GrRPainter        *painter,
    float              x,
    float              y,
    float              w,
    float              h,
    const GrRadii8    *radii,
    float              r,
    float              g,
    float              b,
    float              a,
    const GrClipEntry *clips,
    int                clip_depth
) {
    int ridx = -1;
    for (int i = clip_depth - 1; i >= 0; i--) {
        if (clips[i].has_radius) {
            ridx = i;
            break;
        }
    }
    if (ridx < 0) {
        draw_rect8_raw(painter, x, y, w, h, radii, r, g, b, a);
        return;
    }
    const GrClipEntry *cl = &clips[ridx];
    float ix0 = gr_maxf(x, cl->x);
    float iy0 = gr_maxf(y, cl->y);
    float ix1 = gr_minf(x + w, cl->x + cl->w);
    float iy1 = gr_minf(y + h, cl->y + cl->h);
    float iw = ix1 - ix0;
    float ih = iy1 - iy0;
    if (iw <= 0.0f || ih <= 0.0f) {
        return;
    }
    float cr_max = gr_radii8_max(&cl->radii);
    if ((ix0 >= cl->x + cr_max && ix1 <= cl->x + cl->w - cr_max)
        || (iy0 >= cl->y + cr_max && iy1 <= cl->y + cl->h - cr_max))
    {
        draw_rect8_raw(painter, x, y, w, h, radii, r, g, b, a);
        return;
    }
    if (gr_radii8_max(radii) < 0.25f) {
        g_gfx.api.Rdraw_push_clip_rect(painter, ix0, iy0, iw, ih);
        draw_rect8_raw(painter, cl->x, cl->y, cl->w, cl->h, &cl->radii, r, g, b, a);
        g_gfx.api.Rdraw_pop_clip_rect(painter);
        return;
    }
    int flush_l = (ix0 <= cl->x + 0.5f);
    int flush_r = (ix1 >= cl->x + cl->w - 0.5f);
    int flush_t = (iy0 <= cl->y + 0.5f);
    int flush_b = (iy1 >= cl->y + cl->h - 0.5f);
    if (flush_l && flush_r && flush_t && flush_b) {
        GrRadii8 eff;
        for (int k = 0; k < 4; k++) {
            eff.rx[k] = gr_maxf(radii->rx[k], cl->radii.rx[k]);
            eff.ry[k] = gr_maxf(radii->ry[k], cl->radii.ry[k]);
        }
        draw_rect8_raw(painter, ix0, iy0, iw, ih, &eff, r, g, b, a);
        return;
    }
    draw_rect8_raw(painter, x, y, w, h, radii, r, g, b, a);
}

// ============================================================================
// Extended 4-Corner Rounded Clip + Subrect Image Resolver (CPU fallback)
// ============================================================================

static void gr_clamp_subrect_uv(
    const float uv[4],
    int         sw,
    int         sh,
    float      *su,
    float      *sv
) {
    if (sw > 0) {
        float half_u = 0.5f / (float)sw;
        if (uv[2] - uv[0] > half_u * 2.0f) {
            *su = gr_clampf(*su, uv[0] + half_u, uv[2] - half_u);
        } else {
            *su = 0.5f * (uv[0] + uv[2]);
        }
    }
    if (sh > 0) {
        float half_v = 0.5f / (float)sh;
        if (uv[3] - uv[1] > half_v * 2.0f) {
            *sv = gr_clampf(*sv, uv[1] + half_v, uv[3] - half_v);
        } else {
            *sv = 0.5f * (uv[1] + uv[3]);
        }
    }
}

static GrRid resolve_clipped_subrect_image(
    GrRid              tex_id,
    float              ix,
    float              iy,
    float              iw,
    float              ih,
    const float        uv[4],
    const GrClipEntry *clips,
    int                clip_depth
) {
    if (iw <= 0.0f || ih <= 0.0f) {
        return GR_R_INVALID_ID;
    }
    int is_subrect = (uv[0] > 0.0001f || uv[1] > 0.0001f || uv[2] < 0.9999f || uv[3] < 0.9999f);

    float rel_box[GR_MAX_AFFECT_CLIPS][4];
    GrRadii8 rel_r[GR_MAX_AFFECT_CLIPS];
    int32_t q_clips[GR_MAX_AFFECT_CLIPS][12];
    int affect_count = 0;

    for (int i = 0; i < clip_depth; i++) {
        if (!clips[i].has_radius) {
            continue;
        }
        float cr_max = gr_radii8_max(&clips[i].radii);
        float rx = clips[i].x - ix;
        float ry = clips[i].y - iy;
        float rw = clips[i].w;
        float rh = clips[i].h;
        if ((rx + cr_max <= 0.0f && rx + rw - cr_max >= iw)
            || (ry + cr_max <= 0.0f && ry + rh - cr_max >= ih))
        {
            continue;
        }
        if (affect_count < GR_MAX_AFFECT_CLIPS) {
            rel_box[affect_count][0] = rx;
            rel_box[affect_count][1] = ry;
            rel_box[affect_count][2] = rw;
            rel_box[affect_count][3] = rh;
            rel_r[affect_count] = clips[i].radii;
            q_clips[affect_count][0] = gr_q_halfpx(rx);
            q_clips[affect_count][1] = gr_q_halfpx(ry);
            q_clips[affect_count][2] = gr_q_halfpx(rw);
            q_clips[affect_count][3] = gr_q_halfpx(rh);
            for (int j = 0; j < 4; j++) {
                q_clips[affect_count][4 + j] = gr_q_halfpx(clips[i].radii.rx[j]);
                q_clips[affect_count][8 + j] = gr_q_halfpx(clips[i].radii.ry[j]);
            }
            affect_count++;
        }
    }

    if (affect_count == 0 && !is_subrect) {
        return tex_id;
    }
    GrTexSource *src = tex_src_find(tex_id);
    if (!src) {
        return tex_id;
    }

    int32_t q_iw = gr_q_halfpx(iw);
    int32_t q_ih = gr_q_halfpx(ih);
    int32_t q_uv[4] = {
        gr_q_halfpx(uv[0] * 1024.0f),
        gr_q_halfpx(uv[1] * 1024.0f),
        gr_q_halfpx(uv[2] * 1024.0f),
        gr_q_halfpx(uv[3] * 1024.0f)
    };

    for (int i = 0; i < GR_MASK_CACHE_SLOTS; i++) {
        GrMaskEntry *e = &g_gfx.mask_cache[i];
        if (!e->active || e->src_tex != tex_id || e->src_gen != src->gen
            || e->q_iw != q_iw || e->q_ih != q_ih || e->clip_count != affect_count
            || memcmp(e->q_uv, q_uv, sizeof(q_uv)) != 0)
        {
            continue;
        }
        int match = 1;
        for (int k = 0; k < affect_count; k++) {
            if (memcmp(e->q_clips[k], q_clips[k], sizeof(q_clips[k])) != 0) {
                match = 0;
                break;
            }
        }
        if (match) {
            e->last_use = ++g_gfx.cache_tick;
            e->last_frame = g_gfx.paint_frame_seq;
            return e->masked_tex;
        }
    }

    // Defense(mask_cache_frame_fence): skips entries used in the current paint
    // pass and falls back to tex_id when deferred retirement queue is full.
    // Cost: evicting a live mask texture destroys GPU resources mid-frame.
    int slot_idx = -1;
    uint64_t oldest = UINT64_MAX;
    for (int i = 0; i < GR_MASK_CACHE_SLOTS; i++) {
        if (!g_gfx.mask_cache[i].active) {
            slot_idx = i;
            break;
        }
        if (g_gfx.mask_cache[i].last_frame < g_gfx.paint_frame_seq
            && g_gfx.mask_cache[i].last_use < oldest)
        {
            oldest = g_gfx.mask_cache[i].last_use;
            slot_idx = i;
        }
    }
    if (slot_idx < 0 && !deferred_tex_has_capacity()) {
        return tex_id;
    }

    int target_w = (int)gr_clampf(iw * 2.0f + 0.5f, 8.0f, 1024.0f);
    int target_h = (int)gr_clampf(ih * 2.0f + 0.5f, 8.0f, 1024.0f);

    int sub_sw = (int)gr_clampf((uv[2] - uv[0]) * (float)src->w + 0.5f, 1.0f, 16384.0f);
    int sub_sh = (int)gr_clampf((uv[3] - uv[1]) * (float)src->h + 0.5f, 1.0f, 16384.0f);
    int out_w = (sub_sw >= target_w && sub_sw <= 512) ? sub_sw : target_w;
    int out_h = (sub_sh >= target_h && sub_sh <= 512) ? sub_sh : target_h;
    if (out_w < 1) { out_w = 1; }
    if (out_h < 1) { out_h = 1; }

    size_t dst_bytes = (size_t)out_w * (size_t)out_h * 4u;
    uint8_t *dst = (uint8_t *)malloc(dst_bytes);
    if (!dst) {
        return tex_id;
    }

    int same_size = (!is_subrect && out_w == (int)src->w && out_h == (int)src->h);
    float inv_ow = 1.0f / (float)out_w;
    float inv_oh = 1.0f / (float)out_h;
    float uw = uv[2] - uv[0];
    float vh = uv[3] - uv[1];

    for (int py = 0; py < out_h; py++) {
        float fy = ((float)py + 0.5f) * inv_oh;
        float ly = fy * ih;
        float sv = uv[1] + fy * vh;
        uint8_t *row_dst = dst + (size_t)py * (size_t)out_w * 4u;
        const uint8_t *row_src = same_size ? (src->rgba + (size_t)py * (size_t)out_w * 4u) : NULL;
        for (int px = 0; px < out_w; px++) {
            float fx = ((float)px + 0.5f) * inv_ow;
            float lx = fx * iw;
            float su = uv[0] + fx * uw;

            float cov = 1.0f;
            for (int k = 0; k < affect_count; k++) {
                float sd = gr_sd_round_box8_local(
                    lx - rel_box[k][0], ly - rel_box[k][1], rel_box[k][2], rel_box[k][3], &rel_r[k]
                );
                float c = 0.5f - sd;
                if (c <= 0.0f) {
                    cov = 0.0f;
                    break;
                }
                if (c < 1.0f) {
                    cov *= c;
                }
            }

            uint8_t rgba_px[4];
            if (same_size) {
                const uint8_t *sp = row_src + (size_t)px * 4u;
                rgba_px[0] = sp[0];
                rgba_px[1] = sp[1];
                rgba_px[2] = sp[2];
                rgba_px[3] = sp[3];
            } else {
                float csu = su, csv = sv;
                if (is_subrect) {
                    gr_clamp_subrect_uv(uv, (int)src->w, (int)src->h, &csu, &csv);
                }
                sample_rgba_bilinear(src->rgba, (int)src->w, (int)src->h, csu, csv, rgba_px);
            }
            if (cov < 1.0f) {
                rgba_px[3] = (uint8_t)gr_clampf((float)rgba_px[3] * cov + 0.5f, 0.0f, 255.0f);
            }
            uint8_t *dp = row_dst + (size_t)px * 4u;
            dp[0] = rgba_px[0];
            dp[1] = rgba_px[1];
            dp[2] = rgba_px[2];
            dp[3] = rgba_px[3];
        }
    }

    GrRid masked = g_gfx.api.Rtexture_create_from_pixels(dst, out_w, out_h);
    free(dst);
    if (!rid_valid(masked)) {
        return tex_id;
    }
    if (slot_idx >= 0) {
        GrMaskEntry *e = &g_gfx.mask_cache[slot_idx];
        if (e->active && rid_valid(e->masked_tex)) {
            (void)deferred_tex_enqueue(e->masked_tex);
        }
        e->active = 1;
        e->src_tex = tex_id;
        e->src_gen = src->gen;
        e->q_iw = q_iw;
        e->q_ih = q_ih;
        memcpy(e->q_uv, q_uv, sizeof(q_uv));
        e->clip_count = affect_count;
        for (int k = 0; k < affect_count; k++) {
            memcpy(e->q_clips[k], q_clips[k], sizeof(q_clips[k]));
        }
        e->masked_tex = masked;
        e->last_use = ++g_gfx.cache_tick;
        e->last_frame = g_gfx.paint_frame_seq;
    } else if (!deferred_tex_enqueue(masked)) {
        return tex_id;
    }
    return masked;
}

// ============================================================================
// Extended 4-Corner Outer Shadow (with optional cutout) & Inset Shadow
// ============================================================================

static float shadow_erf_interval_1d(float p, float x0, float x1, float inv_s2) {
    if (x1 <= x0) {
        return 0.0f;
    }
    float a = gr_erf_approx((p - x0) * inv_s2);
    float b = gr_erf_approx((p - x1) * inv_s2);
    return gr_clampf(0.5f * (a - b), 0.0f, 1.0f);
}

static float shadow_rounded8_alpha(
    float           lx,
    float           ly,
    float           w,
    float           h,
    const GrRadii8 *r,
    float           sigma,
    float           inv_s2
) {
    if (gr_radii8_max(r) < 0.5f) {
        return shadow_erf_interval_1d(lx, 0.0f, w, inv_s2)
            * shadow_erf_interval_1d(ly, 0.0f, h, inv_s2);
    }
    float span = 2.5f * sigma;
    float y_lo = gr_maxf(0.0f, ly - span);
    float y_hi = gr_minf(h, ly + span);
    if (y_hi <= y_lo) {
        return 0.0f;
    }
    const int kSlices = 8;
    float dy = (y_hi - y_lo) / (float)kSlices;
    float sum = 0.0f;
    for (int s = 0; s < kSlices; s++) {
        float ya = y_lo + (float)s * dy;
        float yb = ya + dy;
        float ym = 0.5f * (ya + yb);
        float row_x0 = 0.0f;
        float row_x1 = w;
        if (r->rx[0] > 0.0f && r->ry[0] > 0.0f && ym < r->ry[0]) {
            float cy = (r->ry[0] - ym) / r->ry[0];
            float q = 1.0f - cy * cy;
            row_x0 = r->rx[0] * (1.0f - ((q > 0.0f) ? gr_sqrtf(q) : 0.0f));
        } else if (r->rx[3] > 0.0f && r->ry[3] > 0.0f && ym > h - r->ry[3]) {
            float cy = (ym - (h - r->ry[3])) / r->ry[3];
            float q = 1.0f - cy * cy;
            row_x0 = r->rx[3] * (1.0f - ((q > 0.0f) ? gr_sqrtf(q) : 0.0f));
        }
        if (r->rx[1] > 0.0f && r->ry[1] > 0.0f && ym < r->ry[1]) {
            float cy = (r->ry[1] - ym) / r->ry[1];
            float q = 1.0f - cy * cy;
            row_x1 = (w - r->rx[1]) + r->rx[1] * ((q > 0.0f) ? gr_sqrtf(q) : 0.0f);
        } else if (r->rx[2] > 0.0f && r->ry[2] > 0.0f && ym > h - r->ry[2]) {
            float cy = (ym - (h - r->ry[2])) / r->ry[2];
            float q = 1.0f - cy * cy;
            row_x1 = (w - r->rx[2]) + r->rx[2] * ((q > 0.0f) ? gr_sqrtf(q) : 0.0f);
        }
        float wy = 0.5f * (gr_erf_approx((yb - ly) * inv_s2) - gr_erf_approx((ya - ly) * inv_s2));
        if (wy > 0.0f && row_x1 > row_x0) {
            sum += wy * shadow_erf_interval_1d(lx, row_x0, row_x1, inv_s2);
        }
    }
    return gr_clampf(sum, 0.0f, 1.0f);
}

// Invariant(shadow_cutout_bit2): GR_DL_FLAG_SHADOW_CUTOUT aliases bit 2 with
// GR_DL_FLAG_GRAD_RADIAL, so this decoder runs only for CMD_SHADOW; empty tail
// preserves legacy self-cutout, while present tails require 16 or >=48 bytes.
// Cost: malformed tails or cross-opcode reads cause OOB reads or bad cutouts.
static int gr_decode_shadow_cutout(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    size_t              off,
    const GrRadii8     *shadow_r,
    int                *out_cutout,
    float              *out_x,
    float              *out_y,
    float              *out_w,
    float              *out_h,
    GrRadii8           *out_r
) {
    *out_cutout = ((c->flags & GR_DL_FLAG_SHADOW_CUTOUT) != 0u) ? 1 : 0;
    *out_x = c->x;
    *out_y = c->y;
    *out_w = c->w;
    *out_h = c->h;
    *out_r = *shadow_r;
    if (!(*out_cutout)) {
        return 1;
    }
    const uint8_t *sb = NULL;
    size_t sb_len = 0u;
    if (!gr_sideband_slice(slot, c, &sb, &sb_len)) {
        return 0;
    }
    if (sb_len <= off) {
        // Legacy backward-compatible self-cutout against shadow's own rect.
        return 1;
    }
    size_t rem = sb_len - off;
    if (rem != 16u && rem < 48u) {
        return 0;
    }
    float cx = gr_read_f32_le(sb + off);
    float cy = gr_read_f32_le(sb + off + 4u);
    float cw = gr_read_f32_le(sb + off + 8u);
    float ch = gr_read_f32_le(sb + off + 12u);
    if (!gr_is_finite(cx) || !gr_is_finite(cy) || !gr_is_finite(cw) || !gr_is_finite(ch)
        || cw < 0.0f || ch < 0.0f)
    {
        return 0;
    }
    *out_x = cx;
    *out_y = cy;
    *out_w = cw;
    *out_h = ch;
    if (rem >= 48u) {
        GrRadii8 raw_cr;
        for (int k = 0; k < 4; k++) {
            raw_cr.rx[k] = gr_read_f32_le(sb + off + 16u + (size_t)k * 8u);
            raw_cr.ry[k] = gr_read_f32_le(sb + off + 16u + (size_t)k * 8u + 4u);
            if (!gr_is_finite(raw_cr.rx[k]) || !gr_is_finite(raw_cr.ry[k])) {
                return 0;
            }
        }
        gr_clamp_radii8(cw, ch, &raw_cr, out_r);
        return 1;
    }
    float sp_x = (c->w - cw) * 0.5f;
    float sp_y = (c->h - ch) * 0.5f;
    GrRadii8 raw_cr;
    for (int k = 0; k < 4; k++) {
        raw_cr.rx[k] = (shadow_r->rx[k] > 0.0f) ? gr_maxf(0.0f, shadow_r->rx[k] - sp_x) : 0.0f;
        raw_cr.ry[k] = (shadow_r->ry[k] > 0.0f) ? gr_maxf(0.0f, shadow_r->ry[k] - sp_y) : 0.0f;
    }
    gr_clamp_radii8(cw, ch, &raw_cr, out_r);
    return 1;
}

static GrRid resolve_shadow8_tex(
    float           w,
    float           h,
    const GrRadii8 *r,
    float           blur,
    int32_t         pad_px,
    int             is_inset,
    int             cutout,
    float           cut_ox,
    float           cut_oy,
    float           cut_w,
    float           cut_h,
    const GrRadii8 *cut_r,
    float           ox,
    float           oy,
    float           spread
) {
    float pad = is_inset ? 0.0f : (float)pad_px;
    float tot_w = w + 2.0f * pad;
    float tot_h = h + 2.0f * pad;
    if (!(tot_w > 0.0f && tot_w < 1e30f) || !(tot_h > 0.0f && tot_h < 1e30f)) {
        return GR_R_INVALID_ID;
    }

    int32_t qw = gr_q_halfpx(w);
    int32_t qh = gr_q_halfpx(h);
    int32_t qrx[4] = { gr_q_halfpx(r->rx[0]), gr_q_halfpx(r->rx[1]), gr_q_halfpx(r->rx[2]), gr_q_halfpx(r->rx[3]) };
    int32_t qry[4] = { gr_q_halfpx(r->ry[0]), gr_q_halfpx(r->ry[1]), gr_q_halfpx(r->ry[2]), gr_q_halfpx(r->ry[3]) };
    int32_t qb = gr_q_halfpx(blur);
    int32_t qox = gr_q_halfpx(ox);
    int32_t qoy = gr_q_halfpx(oy);
    int32_t qsp = gr_q_halfpx(spread);
    uint64_t cut_hash = 0u;
    if (!is_inset && cutout && cut_r) {
        cut_hash = 14695981039346656037ULL;
        cut_hash = gr_fnv1a_i32(cut_hash, gr_q_halfpx(cut_ox));
        cut_hash = gr_fnv1a_i32(cut_hash, gr_q_halfpx(cut_oy));
        cut_hash = gr_fnv1a_i32(cut_hash, gr_q_halfpx(cut_w));
        cut_hash = gr_fnv1a_i32(cut_hash, gr_q_halfpx(cut_h));
        for (int k = 0; k < 4; k++) {
            cut_hash = gr_fnv1a_i32(cut_hash, gr_q_halfpx(cut_r->rx[k]));
            cut_hash = gr_fnv1a_i32(cut_hash, gr_q_halfpx(cut_r->ry[k]));
        }
    }

    for (int i = 0; i < GR_SHADOW_CACHE_SLOTS; i++) {
        GrShadowEntry *e = &g_gfx.shadow_cache[i];
        if (e->active
            && e->q_w == qw && e->q_h == qh
            && memcmp(e->q_rx, qrx, sizeof(qrx)) == 0
            && memcmp(e->q_ry, qry, sizeof(qry)) == 0
            && e->q_blur == qb && e->pad_px == pad_px
            && e->is_inset == is_inset && e->cutout == cutout
            && e->cut_hash == cut_hash
            && e->q_ox == qox && e->q_oy == qoy && e->q_spread == qsp)
        {
            e->last_use = ++g_gfx.cache_tick;
            e->last_frame = g_gfx.paint_frame_seq;
            return e->tex;
        }
    }

    int slot_idx = -1;
    uint64_t oldest = UINT64_MAX;
    for (int i = 0; i < GR_SHADOW_CACHE_SLOTS; i++) {
        if (!g_gfx.shadow_cache[i].active) {
            slot_idx = i;
            break;
        }
        if (g_gfx.shadow_cache[i].last_frame < g_gfx.paint_frame_seq
            && g_gfx.shadow_cache[i].last_use < oldest)
        {
            oldest = g_gfx.shadow_cache[i].last_use;
            slot_idx = i;
        }
    }
    if (slot_idx < 0 && !deferred_tex_has_capacity()) {
        return GR_R_INVALID_ID;
    }

    int out_w = 8, out_h = 8;
    float scale = 1.0f;
    if (blur <= 0.5f) {
        // Keep zero-blur hairline & spread-ring shadows crisp up to 1024px wide (bounded area).
        gr_calc_bounded_dims(tot_w, tot_h, GR_GRAD_MAX_DIM, GR_GRAD_MAX_PIXELS, 8, &out_w, &out_h, &scale);
    } else {
        float max_dim = gr_maxf(tot_w, tot_h);
        scale = (max_dim > (float)GR_SHADOW_MAX_DIM) ? ((float)GR_SHADOW_MAX_DIM / max_dim) : 1.0f;
        out_w = (int)gr_clampf(tot_w * scale + 0.5f, 8.0f, (float)GR_SHADOW_MAX_DIM);
        out_h = (int)gr_clampf(tot_h * scale + 0.5f, 8.0f, (float)GR_SHADOW_MAX_DIM);
    }

    float hx = ox + spread;
    float hy = oy + spread;
    float hw_hole = w - 2.0f * spread;
    float hh_hole = h - 2.0f * spread;
    if (is_inset && (!gr_is_finite(hx) || !gr_is_finite(hy)
        || !gr_is_finite(hw_hole) || !gr_is_finite(hh_hole)))
    {
        return GR_R_INVALID_ID;
    }

    size_t dst_bytes = (size_t)out_w * (size_t)out_h * 4u;
    uint8_t *dst = (uint8_t *)malloc(dst_bytes);
    if (!dst) {
        return GR_R_INVALID_ID;
    }

    float sigma = blur * 0.5f;
    float inv_s2 = (sigma > 0.01f) ? (1.0f / (sigma * 1.41421356f)) : 0.0f;
    float inv_ow = 1.0f / (float)out_w;
    float inv_oh = 1.0f / (float)out_h;

    GrRadii8 hr = gr_radii8_zero();
    if (is_inset && hw_hole > 0.0f && hh_hole > 0.0f) {
        GrRadii8 raw_hr;
        for (int k = 0; k < 4; k++) {
            raw_hr.rx[k] = (r->rx[k] > 0.0f) ? gr_maxf(0.0f, r->rx[k] - spread) : 0.0f;
            raw_hr.ry[k] = (r->ry[k] > 0.0f) ? gr_maxf(0.0f, r->ry[k] - spread) : 0.0f;
        }
        gr_clamp_radii8(hw_hole, hh_hole, &raw_hr, &hr);
    }

    for (int py = 0; py < out_h; py++) {
        float ly = ((float)py + 0.5f) * inv_oh * tot_h - pad;
        uint8_t *row = dst + (size_t)py * (size_t)out_w * 4u;
        for (int px = 0; px < out_w; px++) {
            float lx = ((float)px + 0.5f) * inv_ow * tot_w - pad;
            float cov = 0.0f;
            if (is_inset) {
                float d_outer = gr_sd_round_box8_local(lx, ly, w, h, r);
                float outer_cov = gr_clampf(0.5f - d_outer * scale, 0.0f, 1.0f);
                if (outer_cov > 0.0f) {
                    if (hw_hole <= 0.0f || hh_hole <= 0.0f) {
                        cov = outer_cov;
                    } else if (blur <= 0.5f) {
                        float d_hole = gr_sd_round_box8_local(lx - hx, ly - hy, hw_hole, hh_hole, &hr);
                        float hole_cov = gr_clampf(0.5f - d_hole * scale, 0.0f, 1.0f);
                        cov = outer_cov * (1.0f - hole_cov);
                    } else {
                        float hole_a = shadow_rounded8_alpha(
                            lx - hx, ly - hy, hw_hole, hh_hole, &hr, sigma, inv_s2
                        );
                        cov = outer_cov * (1.0f - hole_a);
                    }
                }
            } else {
                cov = (blur <= 0.5f)
                    ? gr_clampf(0.5f - gr_sd_round_box8_local(lx, ly, w, h, r) * scale, 0.0f, 1.0f)
                    : shadow_rounded8_alpha(lx, ly, w, h, r, sigma, inv_s2);
                if (cutout && cov > 0.0f && cut_r && cut_w > 0.0f && cut_h > 0.0f) {
                    float d_in = gr_sd_round_box8_local(lx - cut_ox, ly - cut_oy, cut_w, cut_h, cut_r);
                    float in_cov = gr_clampf(0.5f - d_in * scale, 0.0f, 1.0f);
                    cov *= (1.0f - in_cov);
                }
            }
            uint8_t *dp = row + (size_t)px * 4u;
            dp[0] = 255u;
            dp[1] = 255u;
            dp[2] = 255u;
            dp[3] = (uint8_t)gr_clampf(cov * 255.0f + 0.5f, 0.0f, 255.0f);
        }
    }

    GrRid tex = g_gfx.api.Rtexture_create_from_pixels(dst, out_w, out_h);
    free(dst);
    if (!rid_valid(tex)) {
        return GR_R_INVALID_ID;
    }
    if (slot_idx >= 0) {
        GrShadowEntry *e = &g_gfx.shadow_cache[slot_idx];
        if (e->active && rid_valid(e->tex)) {
            (void)deferred_tex_enqueue(e->tex);
        }
        e->active = 1;
        e->q_w = qw;
        e->q_h = qh;
        memcpy(e->q_rx, qrx, sizeof(qrx));
        memcpy(e->q_ry, qry, sizeof(qry));
        e->q_blur = qb;
        e->pad_px = pad_px;
        e->is_inset = is_inset;
        e->cutout = cutout;
        e->cut_hash = cut_hash;
        e->q_ox = qox;
        e->q_oy = qoy;
        e->q_spread = qsp;
        e->tex = tex;
        e->last_use = ++g_gfx.cache_tick;
        e->last_frame = g_gfx.paint_frame_seq;
    } else if (!deferred_tex_enqueue(tex)) {
        return GR_R_INVALID_ID;
    }
    return tex;
}

static void draw_outer_shadow8(
    GrRPainter     *painter,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *radii,
    float           blur,
    int             cutout,
    float           cut_ox,
    float           cut_oy,
    float           cut_w,
    float           cut_h,
    const GrRadii8 *cut_r,
    float           r,
    float           g,
    float           b,
    float           a
) {
    if (!gr_is_finite(x) || !gr_is_finite(y) || !gr_is_finite(w) || !gr_is_finite(h)
        || !gr_is_finite(blur) || w <= 0.0f || h <= 0.0f || a <= 0.001f)
    {
        return;
    }
    float b_clamped = (blur > 0.0f) ? gr_minf(blur, 256.0f) : 0.0f;
    if (b_clamped <= 0.5f && !cutout) {
        draw_rect8_raw(painter, x, y, w, h, radii, r, g, b, a);
        return;
    }
    int32_t pad_px = (b_clamped <= 0.5f) ? 2 : (int32_t)(b_clamped * 1.5f + 0.999f);
    if (pad_px < 2) { pad_px = 2; }
    if (pad_px > 128) { pad_px = 128; }
    float pad = (float)pad_px;

    if (try_draw_outer_shadow_gpu(
        painter, x, y, w, h, radii, b_clamped, pad, cutout,
        cut_ox, cut_oy, cut_w, cut_h, cut_r, r, g, b, a
    )) {
        return;
    }
    GrRid tex = resolve_shadow8_tex(
        w, h, radii, b_clamped, pad_px, 0, cutout,
        cut_ox, cut_oy, cut_w, cut_h, cut_r,
        0.0f, 0.0f, 0.0f
    );
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(
            painter, tex, x - pad, y - pad, w + 2.0f * pad, h + 2.0f * pad, r, g, b, a
        );
        return;
    }
    g_gfx.api.Rdraw_shadow(painter, x, y, w, h, gr_radii8_max(radii), b_clamped, r, g, b, a);
}

static void draw_inset_shadow8(
    GrRPainter     *painter,
    float           x,
    float           y,
    float           w,
    float           h,
    const GrRadii8 *radii,
    float           ox,
    float           oy,
    float           blur,
    float           spread,
    float           r,
    float           g,
    float           b,
    float           a
) {
    if (!gr_is_finite(x) || !gr_is_finite(y) || !gr_is_finite(w) || !gr_is_finite(h)
        || !gr_is_finite(ox) || !gr_is_finite(oy) || !gr_is_finite(blur)
        || !gr_is_finite(spread) || w <= 0.0f || h <= 0.0f || a <= 0.001f)
    {
        return;
    }
    float b_clamped = (blur > 0.0f) ? gr_minf(blur, 256.0f) : 0.0f;
    if (try_draw_inset_shadow_gpu(
        painter, x, y, w, h, radii, ox, oy, b_clamped, spread, r, g, b, a
    )) {
        return;
    }
    GrRid tex = resolve_shadow8_tex(
        w, h, radii, b_clamped, 0, 1, 0,
        0.0f, 0.0f, 0.0f, 0.0f, NULL,
        ox, oy, spread
    );
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, x, y, w, h, r, g, b, a);
    }
}

// ============================================================================
// Pixel-Space CSS Linear / Radial Gradient Decoder & Cached Rasterizer
// ============================================================================

typedef struct {
    int      is_radial;
    int      is_conic;
    int      repeating;
    float    angle_deg;
    float    cx;
    float    cy;
    float    rx;
    float    ry;
    float    opacity;
    int      stop_count;
    float    stop_pos[GR_MAX_GRADIENT_STOPS];
    uint32_t stop_rgba[GR_MAX_GRADIENT_STOPS];
} GrGradientSpec;

static int try_draw_gradient_gpu(
    GrRPainter           *painter,
    float                 x,
    float                 y,
    float                 w,
    float                 h,
    const GrRadii8       *radii,
    const GrGradientSpec *g,
    const GrClipEntry    *clips,
    int                   clip_depth
) {
    if (g->is_conic || g->stop_count != 2 || !gr_radii8_is_uniform_circular(radii)) {
        return 0;
    }
    for (int i = 0; i < clip_depth; i++) {
        if (!clips[i].has_radius) { continue; }
        float cr_max = gr_radii8_max(&clips[i].radii);
        float rx = clips[i].x - x;
        float ry = clips[i].y - y;
        if ((rx + cr_max <= 0.0f && rx + clips[i].w - cr_max >= w)
            || (ry + cr_max <= 0.0f && ry + clips[i].h - cr_max >= h))
        {
            continue;
        }
        return 0;
    }
    float p0 = g->stop_pos[0];
    float p1 = g->stop_pos[1];
    float span = p1 - p0;
    if (!gr_is_finite(span) || span <= 1e-5f) {
        return 0;
    }

    float r0, g0, b0, a0, r1, g1, b1, a1;
    unpack_rgba(g->stop_rgba[0], &r0, &g0, &b0, &a0);
    unpack_rgba(g->stop_rgba[1], &r1, &g1, &b1, &a1);
    a0 *= g->opacity;
    a1 *= g->opacity;

    RavenShaderLookArg look;
    g_gfx.api.Rshader_look_init(&look);
    look.color[0] = r0;
    look.color[1] = g0;
    look.color[2] = b0;
    look.color[3] = a0;
    look.color2[0] = r1;
    look.color2[1] = g1;
    look.color2[2] = b1;
    look.color2[3] = a1;
    look.radius = radii->rx[0];
    look.animate = GR_R_FALSE;
    look.pointer = GR_R_FALSE;

    GrRid sh = GR_R_INVALID_ID;
    if (!g->is_radial) {
        float s_ang = 0.0f, c_ang = 1.0f;
        gr_sin_cos_deg(g->angle_deg, &s_ang, &c_ang);
        float dx = s_ang;
        float dy = -c_ang;
        float grad_len = gr_fabsf(w * dx) + gr_fabsf(h * dy);
        if (!gr_is_finite(grad_len) || grad_len <= 1e-5f) {
            return 0;
        }
        float inv_len = 1.0f / grad_len;
        if (!g->repeating && span < inv_len) {
            return 0;
        }
        float inv_span = 1.0f / span;
        look.params[0] = (w * dx * inv_len) * inv_span;
        look.params[1] = (h * dy * inv_len) * inv_span;
        look.params[2] = (0.5f - 0.5f * (w * dx + h * dy) * inv_len - p0) * inv_span;
        look.params[3] = g->repeating ? 1.0f : 0.0f;
        if (!gr_is_finite(look.params[0]) || !gr_is_finite(look.params[1])
            || !gr_is_finite(look.params[2]))
        {
            return 0;
        }
        sh = ensure_vulkan_grad_linear_shader();
    } else {
        if (gr_fabsf(p0) > 1e-4f || p1 <= 1e-5f) {
            return 0;
        }
        float rx_eff = g->rx * p1;
        float ry_eff = g->ry * p1;
        if (!gr_is_finite(rx_eff) || !gr_is_finite(ry_eff) || rx_eff <= 1e-5f || ry_eff <= 1e-5f) {
            return 0;
        }
        if (!g->repeating && (w * rx_eff < 1.0f || h * ry_eff < 1.0f)) {
            return 0;
        }
        look.params[0] = g->cx;
        look.params[1] = g->cy;
        look.params[2] = g->repeating ? (-1.0f / rx_eff) : (1.0f / rx_eff);
        look.params[3] = 1.0f / ry_eff;
        if (!gr_is_finite(look.params[2]) || !gr_is_finite(look.params[3])) {
            return 0;
        }
        sh = ensure_vulkan_grad_radial_shader();
    }
    if (!rid_valid(sh)) {
        return 0;
    }
    g_gfx.api.Rdraw_shader(painter, sh, x, y, w, h, &look);
    return 1;
}

static int gr_decode_gradient(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    float               w,
    float               h,
    GrRadii8           *out_radii,
    GrGradientSpec     *out
) {
    if (!gr_is_finite(c->p1)) {
        return 0;
    }
    size_t off = 0u;
    if (!gr_extract_radii8(slot, c, w, h, out_radii, &off)) {
        return 0;
    }
    const uint8_t *sb = NULL;
    size_t sb_len = 0u;
    if (!gr_sideband_slice(slot, c, &sb, &sb_len)) {
        return 0;
    }

    // Invariant(gradient_flag_exclusivity): GR_DL_FLAG_GRAD_RADIAL (bit 2) and
    // GR_DL_FLAG_GRAD_CONIC cannot both be set, and RADIAL_GEOM requires 16
    // finite sideband bytes with rx and ry above 1e-6f to avoid division by zero.
    // Cost: ambiguous flags or tiny radii produce NaN UVs or out-of-bounds reads.
    memset(out, 0, sizeof(*out));
    out->is_radial = ((c->flags & GR_DL_FLAG_GRAD_RADIAL) != 0u) ? 1 : 0;
    out->is_conic  = ((c->flags & GR_DL_FLAG_GRAD_CONIC) != 0u) ? 1 : 0;
    if (out->is_radial && out->is_conic) {
        return 0;
    }
    out->repeating = ((c->flags & GR_DL_FLAG_GRAD_REPEATING) != 0u) ? 1 : 0;
    out->angle_deg = c->p1;
    out->cx = 0.5f;
    out->cy = 0.5f;
    out->rx = 0.70710678f;
    out->ry = 0.70710678f;
    out->opacity = 1.0f;

    if ((c->flags & GR_DL_FLAG_GRAD_RADIAL_GEOM) != 0u) {
        if (off > sb_len || sb_len - off < 16u) {
            return 0;
        }
        out->cx = gr_read_f32_le(sb + off);
        out->cy = gr_read_f32_le(sb + off + 4u);
        out->rx = gr_read_f32_le(sb + off + 8u);
        out->ry = gr_read_f32_le(sb + off + 12u);
        if (!gr_is_finite(out->cx) || !gr_is_finite(out->cy)
            || !gr_is_finite(out->rx) || !gr_is_finite(out->ry)
            || out->rx <= 1e-6f || out->ry <= 1e-6f)
        {
            return 0;
        }
        off += 16u;
    }

    if (off == sb_len) {
        // 2-stop fast path
        out->stop_count = 2;
        out->stop_pos[0] = 0.0f;
        out->stop_rgba[0] = c->rgba;
        out->stop_pos[1] = 1.0f;
        out->stop_rgba[1] = c->resource_id;
        return 1;
    }
    if (off > sb_len || sb_len - off < 4u) {
        return 0;
    }
    int scnt = (int)sb[off];
    off += 4u;
    if (scnt < 2 || scnt > GR_MAX_GRADIENT_STOPS) {
        return 0;
    }
    if (sb_len - off < (size_t)scnt * 8u) {
        return 0;
    }
    out->stop_count = scnt;
    out->opacity = (float)(c->rgba & 0xFFu) / 255.0f;
    for (int i = 0; i < scnt; i++) {
        float pos = gr_read_f32_le(sb + off + (size_t)i * 8u);
        uint32_t col = gr_read_u32_le(sb + off + (size_t)i * 8u + 4u);
        if (!gr_is_finite(pos)) {
            return 0;
        }
        if (i > 0 && pos < out->stop_pos[i - 1]) {
            pos = out->stop_pos[i - 1];
        }
        out->stop_pos[i] = pos;
        out->stop_rgba[i] = col;
    }
    return 1;
}

static void gr_accum_grad_span(
    const GrGradientSpec *g,
    float                 a,
    float                 b,
    float                 acc[4]
) {
    if (!gr_is_finite(a) || !gr_is_finite(b) || !(b > a)) {
        return;
    }
    int n = g->stop_count;
    float p0 = g->stop_pos[0];
    float p_last = g->stop_pos[n - 1];

    if (a < p0) {
        float u1 = gr_minf(b, p0);
        float len = u1 - a;
        if (gr_is_finite(len) && len > 0.0f) {
            float r, gg, bl, al;
            unpack_rgba(g->stop_rgba[0], &r, &gg, &bl, &al);
            acc[0] += r * al * len;
            acc[1] += gg * al * len;
            acc[2] += bl * al * len;
            acc[3] += al * len;
        }
    }

    if (b > p0 && a < p_last) {
        for (int i = 0; i < n - 1; i++) {
            float s0 = g->stop_pos[i];
            float s1 = g->stop_pos[i + 1];
            if (s1 <= a) { continue; }
            if (s0 >= b) { break; }
            float u0 = gr_maxf(a, s0);
            float u1 = gr_minf(b, s1);
            float len = u1 - u0;
            if (!gr_is_finite(len) || !(len > 0.0f)) { continue; }
            float span = s1 - s0;
            float f = 1.0f;
            if (gr_is_finite(span) && span > 1e-7f) {
                float mid = 0.5f * (u0 + u1);
                f = gr_clampf((mid - s0) / span, 0.0f, 1.0f);
            }
            float r0, g0, b0, a0, r1, g1, b1, a1;
            unpack_rgba(g->stop_rgba[i], &r0, &g0, &b0, &a0);
            unpack_rgba(g->stop_rgba[i + 1], &r1, &g1, &b1, &a1);
            float pr = r0 * a0 + (r1 * a1 - r0 * a0) * f;
            float pg = g0 * a0 + (g1 * a1 - g0 * a0) * f;
            float pb = b0 * a0 + (b1 * a1 - b0 * a0) * f;
            float pa = a0 + (a1 - a0) * f;
            acc[0] += pr * len;
            acc[1] += pg * len;
            acc[2] += pb * len;
            acc[3] += pa * len;
        }
    }

    if (b > p_last) {
        float u0 = gr_maxf(a, p_last);
        float len = b - u0;
        if (gr_is_finite(len) && len > 0.0f) {
            float r, gg, bl, al;
            unpack_rgba(g->stop_rgba[n - 1], &r, &gg, &bl, &al);
            acc[0] += r * al * len;
            acc[1] += gg * al * len;
            acc[2] += bl * al * len;
            acc[3] += al * len;
        }
    }
}

static void gr_accum_grad_repeating_span(
    const GrGradientSpec *g,
    float                 a_raw,
    float                 b_raw,
    float                 p0,
    float                 p_last,
    float                 period,
    float                 acc[4]
) {
    float len_raw = b_raw - a_raw;
    if (!gr_is_finite(len_raw) || !(len_raw > 1e-7f) || !gr_is_finite((a_raw - p0) / period)) {
        return;
    }
    float full_f = gr_floorf(len_raw / period);
    float rem = len_raw - full_f * period;
    if (full_f > 0.0f) {
        float p_acc[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        gr_accum_grad_span(g, p0, p_last, p_acc);
        acc[0] += p_acc[0] * full_f;
        acc[1] += p_acc[1] * full_f;
        acc[2] += p_acc[2] * full_f;
        acc[3] += p_acc[3] * full_f;
    }
    if (rem > 1e-7f) {
        float rel_a = (a_raw - p0) / period;
        float u0 = gr_clampf(p0 + (rel_a - gr_floorf(rel_a)) * period, p0, p_last);
        float u1 = u0 + rem;
        if (u1 <= p_last) {
            gr_accum_grad_span(g, u0, u1, acc);
        } else {
            gr_accum_grad_span(g, u0, p_last, acc);
            gr_accum_grad_span(g, p0, gr_minf(p0 + (u1 - p_last), p_last), acc);
        }
    }
}

static void gr_accum_grad_conic_interval(
    const GrGradientSpec *g,
    float                 u0,
    float                 u1,
    int                   is_rep,
    float                 p0,
    float                 p_last,
    float                 period,
    float                 acc[4]
) {
    if (!(u1 > u0)) {
        return;
    }
    if (is_rep) {
        gr_accum_grad_repeating_span(g, u0, u1, p0, p_last, period, acc);
    } else {
        gr_accum_grad_span(g, u0, u1, acc);
    }
}

static void gr_eval_gradient_stops(
    const GrGradientSpec *g,
    float                 t_raw,
    float                 dt_px,
    float                *out_r,
    float                *out_g,
    float                *out_b,
    float                *out_a
) {
    int n = g->stop_count;
    float p0 = g->stop_pos[0];
    float p_last = g->stop_pos[n - 1];
    if (!gr_is_finite(t_raw)) {
        t_raw = p0;
    }
    float period = p_last - p0;
    int is_rep = (g->repeating && gr_is_finite(period) && period > 1e-5f) ? 1 : 0;

    float t = t_raw;
    if (is_rep) {
        float rel = (t_raw - p0) / period;
        if (gr_is_finite(rel)) {
            t = p0 + (rel - gr_floorf(rel)) * period;
        } else {
            is_rep = 0;
        }
    }

    // Analytical 1px box-filter AA for conic angular seams and 0/360deg wrap seam.
    if (g->is_conic && gr_is_finite(dt_px) && dt_px > 1e-7f) {
        float w_dt = gr_minf(dt_px, 1.0f);
        float half = 0.5f * w_dt;
        float eps = 1e-5f * w_dt;
        float a_c = t_raw - half;
        float b_c = t_raw + half;
        int need_aa = 1;
        if (w_dt < 0.9999f && a_c >= 0.0f && b_c <= 1.0f) {
            if (!is_rep && (b_c <= p0 + eps || a_c >= p_last - eps)) {
                need_aa = 0;
            } else if (!is_rep || w_dt < period) {
                float t_lo = is_rep ? (t - half) : a_c;
                float t_hi = is_rep ? (t + half) : b_c;
                if (t_lo >= p0 - eps && t_hi <= p_last + eps) {
                    int seg = n - 2;
                    for (int i = 0; i < n - 1; i++) {
                        if (t <= g->stop_pos[i + 1]) {
                            seg = i;
                            break;
                        }
                    }
                    float s0 = g->stop_pos[seg];
                    float s1 = g->stop_pos[seg + 1];
                    if (t_lo >= s0 - eps && t_hi <= s1 + eps && (s1 - s0) > 1e-6f) {
                        need_aa = 0;
                    }
                }
            }
        }
        if (need_aa) {
            float acc[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
            if (w_dt >= 0.9999f) {
                gr_accum_grad_conic_interval(g, 0.0f, 1.0f, is_rep, p0, p_last, period, acc);
                w_dt = 1.0f;
            } else if (a_c < 0.0f) {
                gr_accum_grad_conic_interval(g, a_c + 1.0f, 1.0f, is_rep, p0, p_last, period, acc);
                gr_accum_grad_conic_interval(g, 0.0f, b_c, is_rep, p0, p_last, period, acc);
            } else if (b_c > 1.0f) {
                gr_accum_grad_conic_interval(g, a_c, 1.0f, is_rep, p0, p_last, period, acc);
                gr_accum_grad_conic_interval(g, 0.0f, b_c - 1.0f, is_rep, p0, p_last, period, acc);
            } else {
                gr_accum_grad_conic_interval(g, a_c, b_c, is_rep, p0, p_last, period, acc);
            }
            float inv_w = 1.0f / w_dt;
            float ca = gr_clampf(acc[3] * inv_w, 0.0f, 1.0f);
            float cr = 0.0f, cg = 0.0f, cb = 0.0f;
            if (ca > 1e-5f) {
                float inv_a = inv_w / ca;
                cr = gr_clampf(acc[0] * inv_a, 0.0f, 1.0f);
                cg = gr_clampf(acc[1] * inv_a, 0.0f, 1.0f);
                cb = gr_clampf(acc[2] * inv_a, 0.0f, 1.0f);
            }
            *out_r = cr;
            *out_g = cg;
            *out_b = cb;
            *out_a = ca;
            return;
        }
    }

    // Analytical 1px box-filter AA when the pixel footprint [t - 0.5*dt_px, t + 0.5*dt_px]
    // straddles a hard stop, stop boundary, or repeating wrap seam.
    if (!g->is_conic && gr_is_finite(dt_px) && dt_px > 1e-7f) {
        float half = 0.5f * dt_px;
        float eps = 1e-5f * dt_px;
        float a_raw = t_raw - half;
        float b_raw = t_raw + half;
        if (g->is_radial && a_raw < 0.0f) {
            a_raw = 0.0f;
        }
        float len_raw = b_raw - a_raw;
        if (gr_is_finite(len_raw) && len_raw > 1e-7f
            && (!is_rep || gr_is_finite((a_raw - p0) / period)))
        {
            int need_aa = 1;
            if (!is_rep) {
                if (b_raw <= p0 + eps || a_raw >= p_last - eps) {
                    need_aa = 0;
                }
            }
            if (need_aa && (!is_rep || len_raw < period)) {
                float t_lo = is_rep ? (t - (t_raw - a_raw)) : a_raw;
                float t_hi = is_rep ? (t + (b_raw - t_raw)) : b_raw;
                if (t_lo >= p0 - eps && t_hi <= p_last + eps) {
                    int seg = n - 2;
                    for (int i = 0; i < n - 1; i++) {
                        if (t <= g->stop_pos[i + 1]) {
                            seg = i;
                            break;
                        }
                    }
                    float s0 = g->stop_pos[seg];
                    float s1 = g->stop_pos[seg + 1];
                    if (t_lo >= s0 - eps && t_hi <= s1 + eps && (s1 - s0) > 1e-6f) {
                        need_aa = 0;
                    }
                }
            }
            if (need_aa) {
                float acc[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
                if (is_rep) {
                    gr_accum_grad_repeating_span(g, a_raw, b_raw, p0, p_last, period, acc);
                } else {
                    gr_accum_grad_span(g, a_raw, b_raw, acc);
                }
                float inv_w = 1.0f / len_raw;
                float ca = gr_clampf(acc[3] * inv_w, 0.0f, 1.0f);
                float cr = 0.0f, cg = 0.0f, cb = 0.0f;
                if (ca > 1e-5f) {
                    float inv_a = inv_w / ca;
                    cr = gr_clampf(acc[0] * inv_a, 0.0f, 1.0f);
                    cg = gr_clampf(acc[1] * inv_a, 0.0f, 1.0f);
                    cb = gr_clampf(acc[2] * inv_a, 0.0f, 1.0f);
                }
                *out_r = cr;
                *out_g = cg;
                *out_b = cb;
                *out_a = ca;
                return;
            }
        }
    }

    float cr = 0.0f, cg = 0.0f, cb = 0.0f, ca = 0.0f;
    if (t <= p0) {
        unpack_rgba(g->stop_rgba[0], &cr, &cg, &cb, &ca);
    } else if (t >= p_last) {
        unpack_rgba(g->stop_rgba[n - 1], &cr, &cg, &cb, &ca);
    } else {
        int seg = n - 2;
        for (int i = 0; i < n - 1; i++) {
            if (t <= g->stop_pos[i + 1]) {
                seg = i;
                break;
            }
        }
        float a_pos = g->stop_pos[seg];
        float b_pos = g->stop_pos[seg + 1];
        float r0, g0, b0, a0, r1, g1, b1, a1;
        unpack_rgba(g->stop_rgba[seg], &r0, &g0, &b0, &a0);
        unpack_rgba(g->stop_rgba[seg + 1], &r1, &g1, &b1, &a1);
        float span = b_pos - a_pos;
        float f = (gr_is_finite(span) && span > 1e-6f) ? gr_clampf((t - a_pos) / span, 0.0f, 1.0f) : 1.0f;
        // Premultiplied sRGB interpolation matches Chrome/CSS Images Level 4.
        ca = a0 + (a1 - a0) * f;
        if (ca > 1e-5f) {
            float inv_a = 1.0f / ca;
            cr = (r0 * a0 + (r1 * a1 - r0 * a0) * f) * inv_a;
            cg = (g0 * a0 + (g1 * a1 - g0 * a0) * f) * inv_a;
            cb = (b0 * a0 + (b1 * a1 - b0 * a0) * f) * inv_a;
        }
    }
    *out_r = cr;
    *out_g = cg;
    *out_b = cb;
    *out_a = ca;
}

static void gr_eval_gradient_pixel(
    const GrGradientSpec *g,
    float                 lx,
    float                 ly,
    float                 w,
    float                 h,
    float                 dx,
    float                 dy,
    float                 inv_len,
    float                 dlx_dpx,
    float                 dly_dpx,
    float                 dlx_dpy,
    float                 dly_dpy,
    float                 dt_px_lin,
    float                 dither,
    uint8_t               out[4]
) {
    float t = 0.0f;
    float dt_px = dt_px_lin;
    if (g->is_conic) {
        float cx_px = g->cx * w;
        float cy_px = g->cy * h;
        float px = lx - cx_px;
        float py = ly - cy_px;
        float r2 = px * px + py * py;
        float r = gr_sqrtf(r2);
        if (r < 0.5f) {
            t = 0.5f;
            dt_px = 1.0f;
        } else {
            float theta = gr_atan2f(px, -py);
            float ang_turns = g->angle_deg * (1.0f / 360.0f);
            ang_turns = ang_turns - gr_floorf(ang_turns);
            float rel = theta * 0.15915494309189535f - ang_turns;
            t = rel - gr_floorf(rel);
            if (!gr_is_finite(t) || t < 0.0f || t >= 1.0f) {
                t = 0.0f;
            }
            float inv_2pi_r2 = 0.15915494309189535f / r2;
            float gt_x = -py * inv_2pi_r2;
            float gt_y =  px * inv_2pi_r2;
            float dtx = gt_x * dlx_dpx + gt_y * dly_dpx;
            float dty = gt_x * dlx_dpy + gt_y * dly_dpy;
            dt_px = gr_minf(gr_sqrtf(dtx * dtx + dty * dty), 1.0f);
        }
    } else if (g->is_radial) {
        float u = (w > 0.0f) ? (lx / w) : 0.5f;
        float v = (h > 0.0f) ? (ly / h) : 0.5f;
        float du = (u - g->cx) / g->rx;
        float dv = (v - g->cy) / g->ry;
        t = gr_sqrtf(du * du + dv * dv);
        float rx_px = w * g->rx;
        float ry_px = h * g->ry;
        if (rx_px > 1e-5f && ry_px > 1e-5f) {
            if (t > 1e-6f) {
                float gt_x = du / (t * rx_px);
                float gt_y = dv / (t * ry_px);
                float dtx = gt_x * dlx_dpx + gt_y * dly_dpx;
                float dty = gt_x * dlx_dpy + gt_y * dly_dpy;
                dt_px = gr_sqrtf(dtx * dtx + dty * dty);
            } else {
                float sx_t = gr_sqrtf(dlx_dpx * dlx_dpx + dlx_dpy * dlx_dpy) / rx_px;
                float sy_t = gr_sqrtf(dly_dpx * dly_dpx + dly_dpy * dly_dpy) / ry_px;
                dt_px = gr_maxf(sx_t, sy_t);
            }
        } else {
            dt_px = 0.0f;
        }
    } else {
        float px = lx - w * 0.5f;
        float py = ly - h * 0.5f;
        t = (px * dx + py * dy) * inv_len + 0.5f;
    }

    float cr = 0.0f, cg = 0.0f, cb = 0.0f, ca = 0.0f;
    gr_eval_gradient_stops(g, t, dt_px, &cr, &cg, &cb, &ca);
    ca *= g->opacity;
    out[0] = (uint8_t)gr_clampf(cr * 255.0f + dither + 0.5f, 0.0f, 255.0f);
    out[1] = (uint8_t)gr_clampf(cg * 255.0f + dither + 0.5f, 0.0f, 255.0f);
    out[2] = (uint8_t)gr_clampf(cb * 255.0f + dither + 0.5f, 0.0f, 255.0f);
    out[3] = (uint8_t)gr_clampf(ca * 255.0f + 0.5f, 0.0f, 255.0f);
}

static GrRid resolve_gradient_tex(
    float                 x,
    float                 y,
    float                 w,
    float                 h,
    const GrRadii8       *radii,
    const GrGradientSpec *g,
    const GrClipEntry    *clips,
    int                   clip_depth
) {
    if (!gr_is_finite(w) || !gr_is_finite(h) || w <= 0.0f || h <= 0.0f) {
        return GR_R_INVALID_ID;
    }
    uint64_t key = 14695981039346656037ULL;
    key = gr_fnv1a_i32(key, 0x47524145);
    key = gr_fnv1a_i32(key, gr_q_halfpx(w));
    key = gr_fnv1a_i32(key, gr_q_halfpx(h));
    for (int i = 0; i < 4; i++) {
        key = gr_fnv1a_i32(key, gr_q_halfpx(radii->rx[i]));
        key = gr_fnv1a_i32(key, gr_q_halfpx(radii->ry[i]));
    }
    key = gr_fnv1a_i32(key, g->is_radial);
    key = gr_fnv1a_i32(key, g->is_conic);
    key = gr_fnv1a_i32(key, g->repeating);
    key = gr_fnv1a_i32(key, gr_q_halfpx(g->angle_deg * 8.0f));
    key = gr_fnv1a_i32(key, gr_q_halfpx(g->cx * 256.0f));
    key = gr_fnv1a_i32(key, gr_q_halfpx(g->cy * 256.0f));
    key = gr_fnv1a_i32(key, gr_q_halfpx(g->rx * 256.0f));
    key = gr_fnv1a_i32(key, gr_q_halfpx(g->ry * 256.0f));
    key = gr_fnv1a_i32(key, gr_q_halfpx(g->opacity * 255.0f));
    key = gr_fnv1a_i32(key, g->stop_count);
    for (int i = 0; i < g->stop_count; i++) {
        key = gr_fnv1a_i32(key, gr_q_halfpx(g->stop_pos[i] * 512.0f));
        key = gr_fnv1a_u32(key, g->stop_rgba[i]);
    }

    float rel_box[GR_MAX_AFFECT_CLIPS][4];
    GrRadii8 rel_r[GR_MAX_AFFECT_CLIPS];
    int affect_clips = 0;
    for (int i = 0; i < clip_depth && affect_clips < GR_MAX_AFFECT_CLIPS; i++) {
        if (!clips[i].has_radius) { continue; }
        float cr_max = gr_radii8_max(&clips[i].radii);
        float rx = clips[i].x - x;
        float ry = clips[i].y - y;
        if ((rx + cr_max <= 0.0f && rx + clips[i].w - cr_max >= w)
            || (ry + cr_max <= 0.0f && ry + clips[i].h - cr_max >= h))
        {
            continue;
        }
        rel_box[affect_clips][0] = rx;
        rel_box[affect_clips][1] = ry;
        rel_box[affect_clips][2] = clips[i].w;
        rel_box[affect_clips][3] = clips[i].h;
        rel_r[affect_clips] = clips[i].radii;
        key = gr_fnv1a_i32(key, gr_q_halfpx(rx));
        key = gr_fnv1a_i32(key, gr_q_halfpx(ry));
        key = gr_fnv1a_i32(key, gr_q_halfpx(clips[i].w));
        key = gr_fnv1a_i32(key, gr_q_halfpx(clips[i].h));
        for (int j = 0; j < 4; j++) {
            key = gr_fnv1a_i32(key, gr_q_halfpx(clips[i].radii.rx[j]));
            key = gr_fnv1a_i32(key, gr_q_halfpx(clips[i].radii.ry[j]));
        }
        affect_clips++;
    }

    for (int i = 0; i < GR_GRAD_CACHE_SLOTS; i++) {
        GrGradEntry *e = &g_gfx.grad_cache[i];
        if (e->active && e->hash == key) {
            e->last_use = ++g_gfx.cache_tick;
            e->last_frame = g_gfx.paint_frame_seq;
            return e->tex;
        }
    }

    int slot_idx = -1;
    uint64_t oldest = UINT64_MAX;
    for (int i = 0; i < GR_GRAD_CACHE_SLOTS; i++) {
        if (!g_gfx.grad_cache[i].active) {
            slot_idx = i;
            break;
        }
        if (g_gfx.grad_cache[i].last_frame < g_gfx.paint_frame_seq
            && g_gfx.grad_cache[i].last_use < oldest)
        {
            oldest = g_gfx.grad_cache[i].last_use;
            slot_idx = i;
        }
    }
    if (slot_idx < 0 && !deferred_tex_has_capacity()) {
        return GR_R_INVALID_ID;
    }

    int out_w = 4, out_h = 4;
    float scale = 1.0f;
    gr_calc_bounded_dims(w, h, GR_GRAD_MAX_DIM, GR_GRAD_MAX_PIXELS, 4, &out_w, &out_h, &scale);

    size_t dst_bytes = (size_t)out_w * (size_t)out_h * 4u;
    uint8_t *dst = (uint8_t *)malloc(dst_bytes);
    if (!dst) {
        return GR_R_INVALID_ID;
    }

    float s_ang = 0.0f, c_ang = 1.0f;
    gr_sin_cos_deg(g->angle_deg, &s_ang, &c_ang);
    float dx = s_ang;
    float dy = -c_ang;
    float grad_len = gr_fabsf(w * dx) + gr_fabsf(h * dy);
    float inv_len = (grad_len > 1e-5f) ? (1.0f / grad_len) : 0.0f;
    float inv_ow = 1.0f / (float)out_w;
    float inv_oh = 1.0f / (float)out_h;
    float step_x = w * inv_ow;
    float step_y = h * inv_oh;
    float dtx_lin = dx * step_x * inv_len;
    float dty_lin = dy * step_y * inv_len;
    float dt_px_lin = gr_sqrtf(dtx_lin * dtx_lin + dty_lin * dty_lin);
    int has_r = (gr_radii8_max(radii) > 0.25f);

    for (int py = 0; py < out_h; py++) {
        float ly = ((float)py + 0.5f) * inv_oh * h;
        uint8_t *row = dst + (size_t)py * (size_t)out_w * 4u;
        for (int px = 0; px < out_w; px++) {
            float lx = ((float)px + 0.5f) * inv_ow * w;
            uint8_t px_rgba[4];
            float dither = gr_hash_dither(px, py);
            gr_eval_gradient_pixel(
                g, lx, ly, w, h, dx, dy, inv_len,
                step_x, 0.0f, 0.0f, step_y, dt_px_lin,
                dither, px_rgba
            );

            float cov = 1.0f;
            if (has_r) {
                float d = gr_sd_round_box8_local(lx, ly, w, h, radii);
                cov = gr_clampf(0.5f - d * scale, 0.0f, 1.0f);
            }
            for (int k = 0; k < affect_clips && cov > 0.0f; k++) {
                float d = gr_sd_round_box8_local(
                    lx - rel_box[k][0], ly - rel_box[k][1],
                    rel_box[k][2], rel_box[k][3], &rel_r[k]
                );
                cov *= gr_clampf(0.5f - d * scale, 0.0f, 1.0f);
            }
            if (cov < 1.0f) {
                px_rgba[3] = (uint8_t)gr_clampf((float)px_rgba[3] * cov + 0.5f, 0.0f, 255.0f);
            }
            uint8_t *dp = row + (size_t)px * 4u;
            dp[0] = px_rgba[0];
            dp[1] = px_rgba[1];
            dp[2] = px_rgba[2];
            dp[3] = px_rgba[3];
        }
    }

    GrRid tex = g_gfx.api.Rtexture_create_from_pixels(dst, out_w, out_h);
    free(dst);
    if (!rid_valid(tex)) {
        return GR_R_INVALID_ID;
    }
    if (slot_idx >= 0) {
        GrGradEntry *e = &g_gfx.grad_cache[slot_idx];
        if (e->active && rid_valid(e->tex)) {
            (void)deferred_tex_enqueue(e->tex);
        }
        e->active = 1;
        e->hash = key;
        e->tex = tex;
        e->last_use = ++g_gfx.cache_tick;
        e->last_frame = g_gfx.paint_frame_seq;
    } else if (!deferred_tex_enqueue(tex)) {
        return GR_R_INVALID_ID;
    }
    return tex;
}

// ============================================================================
// Bounded Software Offscreen Layer & Rotated-Primitive Rasterizer
// ============================================================================

typedef struct {
    float *rgba; // premultiplied float RGBA [w * h * 4]
    int    w;
    int    h;
    float  origin_x;
    float  origin_y;
    float  scale_x; // logical -> buffer pixels
    float  scale_y;
} GrSoftBuf;

static void gr_soft_blend_over(GrSoftBuf *buf, int px, int py, float r, float g, float b, float a) {
    if (a <= 0.0001f || px < 0 || py < 0 || px >= buf->w || py >= buf->h) {
        return;
    }
    float *dst = buf->rgba + ((size_t)py * (size_t)buf->w + (size_t)px) * 4u;
    float sr = r * a;
    float sg = g * a;
    float sb = b * a;
    float inv_a = 1.0f - a;
    dst[0] = sr + dst[0] * inv_a;
    dst[1] = sg + dst[1] * inv_a;
    dst[2] = sb + dst[2] * inv_a;
    dst[3] = a  + dst[3] * inv_a;
}

static int gr_decode_clip_path(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    GrMat2D             xform,
    GrClipEntry        *out
) {
    memset(out, 0, sizeof(*out));
    GrMat2D inv_m;
    if (!gr_mat_invert(xform, &inv_m)) {
        return 0;
    }
    float det = gr_fabsf(xform.a * xform.d - xform.b * xform.c);
    float px_scale = gr_sqrtf(det);
    if (!gr_is_finite(px_scale) || px_scale <= 1e-6f) {
        return 0;
    }
    const uint8_t *sb = NULL;
    size_t sb_len = 0u;
    if (!gr_sideband_slice(slot, c, &sb, &sb_len) || sb_len < 8u) {
        return 0;
    }
    uint32_t pkind = gr_read_u32_le(sb);
    uint32_t cor = gr_read_u32_le(sb + 4u);
    float ax0 = 0.0f, ay0 = 0.0f, ax1 = 0.0f, ay1 = 0.0f;

    if (pkind == GR_CLIP_PATH_INSET) {
        if (sb_len != 56u || cor != 0u) {
            return 0;
        }
        float ix = gr_read_f32_le(sb + 8u);
        float iy = gr_read_f32_le(sb + 12u);
        float iw = gr_read_f32_le(sb + 16u);
        float ih = gr_read_f32_le(sb + 20u);
        if (!gr_is_finite(ix) || !gr_is_finite(iy) || !gr_is_finite(iw) || !gr_is_finite(ih)
            || iw < 0.0f || ih < 0.0f)
        {
            return 0;
        }
        GrRadii8 raw_r;
        for (int k = 0; k < 4; k++) {
            raw_r.rx[k] = gr_read_f32_le(sb + 24u + (size_t)k * 8u);
            raw_r.ry[k] = gr_read_f32_le(sb + 24u + (size_t)k * 8u + 4u);
            if (!gr_is_finite(raw_r.rx[k]) || !gr_is_finite(raw_r.ry[k])) {
                return 0;
            }
        }
        gr_clamp_radii8(iw, ih, &raw_r, &out->radii);
        out->local_x = ix;
        out->local_y = iy;
        out->local_w = iw;
        out->local_h = ih;
        gr_mat_transform_aabb(xform, ix, iy, iw, ih, &ax0, &ay0, &ax1, &ay1);
    } else if (pkind == GR_CLIP_PATH_CIRCLE) {
        if (sb_len != 20u || cor != 0u) {
            return 0;
        }
        float cx = gr_read_f32_le(sb + 8u);
        float cy = gr_read_f32_le(sb + 12u);
        float r = gr_read_f32_le(sb + 16u);
        if (!gr_is_finite(cx) || !gr_is_finite(cy) || !gr_is_finite(r) || r < 0.0f) {
            return 0;
        }
        out->local_x = cx;
        out->local_y = cy;
        out->local_w = r;
        out->local_h = r;
        gr_mat_transform_aabb(xform, cx - r, cy - r, r * 2.0f, r * 2.0f, &ax0, &ay0, &ax1, &ay1);
    } else if (pkind == GR_CLIP_PATH_ELLIPSE) {
        if (sb_len != 24u || cor != 0u) {
            return 0;
        }
        float cx = gr_read_f32_le(sb + 8u);
        float cy = gr_read_f32_le(sb + 12u);
        float rx = gr_read_f32_le(sb + 16u);
        float ry = gr_read_f32_le(sb + 20u);
        if (!gr_is_finite(cx) || !gr_is_finite(cy) || !gr_is_finite(rx) || !gr_is_finite(ry)
            || rx < 0.0f || ry < 0.0f)
        {
            return 0;
        }
        out->local_x = cx;
        out->local_y = cy;
        out->local_w = rx;
        out->local_h = ry;
        gr_mat_transform_aabb(xform, cx - rx, cy - ry, rx * 2.0f, ry * 2.0f, &ax0, &ay0, &ax1, &ay1);
    } else if (pkind == GR_CLIP_PATH_POLYGON) {
        if ((cor >> 17) != 0u) {
            return 0;
        }
        uint32_t n = cor & 0xFFFFu;
        uint32_t frule = (cor >> 16) & 1u;
        if (n < 3u || n > (uint32_t)GR_MAX_CLIP_POLYGON_VERTS || sb_len != 8u + (size_t)n * 8u) {
            return 0;
        }
        for (uint32_t k = 0; k < n; k++) {
            float vx = gr_read_f32_le(sb + 8u + (size_t)k * 8u);
            float vy = gr_read_f32_le(sb + 8u + (size_t)k * 8u + 4u);
            if (!gr_is_finite(vx) || !gr_is_finite(vy)) {
                return 0;
            }
            float wx = 0.0f, wy = 0.0f;
            gr_mat_apply(xform, vx, vy, &wx, &wy);
            if (!gr_is_finite(wx) || !gr_is_finite(wy)) {
                return 0;
            }
            if (k == 0u) {
                ax0 = ax1 = wx;
                ay0 = ay1 = wy;
            } else {
                if (wx < ax0) { ax0 = wx; }
                if (wx > ax1) { ax1 = wx; }
                if (wy < ay0) { ay0 = wy; }
                if (wy > ay1) { ay1 = wy; }
            }
        }
        out->poly_count = n;
        out->fill_rule = frule;
        out->poly_text_start = c->text_start + 8u;
    } else {
        return 0;
    }

    if (!gr_is_finite(ax0) || !gr_is_finite(ay0) || !gr_is_finite(ax1) || !gr_is_finite(ay1)
        || !gr_is_finite(ax1 - ax0) || !gr_is_finite(ay1 - ay0))
    {
        return 0;
    }
    out->x = ax0;
    out->y = ay0;
    out->w = ax1 - ax0;
    out->h = ay1 - ay0;
    out->path_kind = pkind;
    out->inv_xform = inv_m;
    out->px_scale = px_scale;
    return 1;
}

static int gr_polygon_point_inside(
    const float *vx,
    const float *vy,
    uint32_t     n,
    uint32_t     fill_rule,
    float        px,
    float        py
) {
    int winding = 0;
    for (uint32_t i = 0; i < n; i++) {
        uint32_t j = (i + 1u < n) ? (i + 1u) : 0u;
        float ax = vx[i], ay = vy[i];
        float bx = vx[j], by = vy[j];
        if (ay <= py) {
            if (by > py) {
                float cross = (bx - ax) * (py - ay) - (px - ax) * (by - ay);
                if (cross > 0.0f) { winding++; }
            }
        } else {
            if (by <= py) {
                float cross = (bx - ax) * (py - ay) - (px - ax) * (by - ay);
                if (cross < 0.0f) { winding--; }
            }
        }
    }
    return (fill_rule == GR_CLIP_FILL_EVENODD) ? ((winding & 1) != 0) : (winding != 0);
}

static float gr_clip_path_cov(
    const GrWindowSlot *slot,
    float               wx,
    float               wy,
    float               inv_sx,
    float               inv_sy,
    const GrClipEntry  *cl
) {
    if (wx < cl->x - 1.5f || wy < cl->y - 1.5f || wx > cl->x + cl->w + 1.5f || wy > cl->y + cl->h + 1.5f) {
        return 0.0f;
    }
    float lx = 0.0f, ly = 0.0f;
    gr_mat_apply(cl->inv_xform, wx, wy, &lx, &ly);
    if (cl->path_kind == GR_CLIP_PATH_INSET) {
        if (cl->local_w <= 0.0f || cl->local_h <= 0.0f) { return 0.0f; }
        float d = gr_sd_round_box8_local(
            lx - cl->local_x, ly - cl->local_y, cl->local_w, cl->local_h, &cl->radii
        );
        return gr_clampf(0.5f - d * cl->px_scale, 0.0f, 1.0f);
    }
    if (cl->path_kind == GR_CLIP_PATH_CIRCLE) {
        if (cl->local_w <= 0.0f) { return 0.0f; }
        float dx = lx - cl->local_x;
        float dy = ly - cl->local_y;
        float d = gr_sqrtf(dx * dx + dy * dy) - cl->local_w;
        return gr_clampf(0.5f - d * cl->px_scale, 0.0f, 1.0f);
    }
    if (cl->path_kind == GR_CLIP_PATH_ELLIPSE) {
        if (cl->local_w <= 0.0f || cl->local_h <= 0.0f) { return 0.0f; }
        float dx = gr_fabsf(lx - cl->local_x);
        float dy = gr_fabsf(ly - cl->local_y);
        float d = gr_sd_ellipse_quadrant(dx, dy, cl->local_w, cl->local_h);
        return gr_clampf(0.5f - d * cl->px_scale, 0.0f, 1.0f);
    }
    if (cl->path_kind == GR_CLIP_PATH_POLYGON) {
        uint32_t n = cl->poly_count;
        size_t off = (size_t)cl->poly_text_start;
        size_t need = (size_t)n * 8u;
        if (!slot->text_buf || n < 3u || n > (uint32_t)GR_MAX_CLIP_POLYGON_VERTS
            || off > slot->text_len || need > slot->text_len - off)
        {
            return 0.0f;
        }
        float vx[GR_MAX_CLIP_POLYGON_VERTS];
        float vy[GR_MAX_CLIP_POLYGON_VERTS];
        const uint8_t *pb = slot->text_buf + off;
        for (uint32_t k = 0; k < n; k++) {
            vx[k] = gr_read_f32_le(pb + (size_t)k * 8u);
            vy[k] = gr_read_f32_le(pb + (size_t)k * 8u + 4u);
        }
        float min_d2 = 1e30f;
        int winding = 0;
        for (uint32_t i = 0; i < n; i++) {
            uint32_t j = (i + 1u < n) ? (i + 1u) : 0u;
            float ax = vx[i], ay = vy[i];
            float bx = vx[j], by = vy[j];
            float ex = bx - ax, ey = by - ay;
            float elen2 = ex * ex + ey * ey;
            float t = (elen2 > 1e-12f)
                ? gr_clampf(((lx - ax) * ex + (ly - ay) * ey) / elen2, 0.0f, 1.0f)
                : 0.0f;
            float dx = lx - (ax + ex * t);
            float dy = ly - (ay + ey * t);
            float d2 = dx * dx + dy * dy;
            if (d2 < min_d2) { min_d2 = d2; }
            if (ay <= ly) {
                if (by > ly) {
                    float cross = ex * (ly - ay) - (lx - ax) * ey;
                    if (cross > 0.0f) { winding++; }
                }
            } else {
                if (by <= ly) {
                    float cross = ex * (ly - ay) - (lx - ax) * ey;
                    if (cross < 0.0f) { winding--; }
                }
            }
        }
        float dlx_x = cl->inv_xform.a * inv_sx;
        float dly_x = cl->inv_xform.b * inv_sx;
        float dlx_y = cl->inv_xform.c * inv_sy;
        float dly_y = cl->inv_xform.d * inv_sy;
        float step_r2 = (dlx_x * dlx_x + dly_x * dly_x) + (dlx_y * dlx_y + dly_y * dly_y);
        if (min_d2 > step_r2) {
            int inside = (cl->fill_rule == GR_CLIP_FILL_EVENODD) ? ((winding & 1) != 0) : (winding != 0);
            return inside ? 1.0f : 0.0f;
        }
        // 4x4 subpixel supersampling in the 1px boundary band for exact AA on both
        // evenodd holes, nonzero self-intersections, and acute vertices.
        static const float kSub[4] = { -0.375f, -0.125f, 0.125f, 0.375f };
        int hits = 0;
        for (int sy = 0; sy < 4; sy++) {
            float oy = kSub[sy];
            for (int sx = 0; sx < 4; sx++) {
                float ox = kSub[sx];
                float slx = lx + dlx_x * ox + dlx_y * oy;
                float sly = ly + dly_x * ox + dly_y * oy;
                hits += gr_polygon_point_inside(vx, vy, n, cl->fill_rule, slx, sly);
            }
        }
        return (float)hits * (1.0f / 16.0f);
    }
    return 0.0f;
}

static float gr_soft_clip_cov(
    const GrWindowSlot *slot,
    float               wx,
    float               wy,
    float               inv_sx,
    float               inv_sy,
    const GrClipEntry  *clips,
    int                 depth
) {
    float cov = 1.0f;
    for (int i = 0; i < depth; i++) {
        const GrClipEntry *cl = &clips[i];
        if (cl->path_kind != 0u) {
            float c = gr_clip_path_cov(slot, wx, wy, inv_sx, inv_sy, cl);
            if (c <= 0.0f) { return 0.0f; }
            cov *= c;
        } else if (!cl->has_radius) {
            if (wx < cl->x || wy < cl->y || wx >= cl->x + cl->w || wy >= cl->y + cl->h) {
                return 0.0f;
            }
        } else {
            float px_sc = (inv_sx > 0.0f && inv_sy > 0.0f) ? (1.0f / gr_maxf(inv_sx, inv_sy)) : 1.0f;
            float d = gr_sd_round_box8_local(wx - cl->x, wy - cl->y, cl->w, cl->h, &cl->radii);
            float c = gr_clampf(0.5f - d * px_sc, 0.0f, 1.0f);
            if (c <= 0.0f) { return 0.0f; }
            cov *= c;
        }
    }
    return cov;
}

static void gr_soft_bbox_pixels(
    const GrSoftBuf *buf,
    float            x0,
    float            y0,
    float            x1,
    float            y1,
    int             *px0,
    int             *py0,
    int             *px1,
    int             *py1
) {
    float fx0 = gr_floorf((x0 - buf->origin_x) * buf->scale_x) - 1.0f;
    float fy0 = gr_floorf((y0 - buf->origin_y) * buf->scale_y) - 1.0f;
    float fx1 = gr_floorf((x1 - buf->origin_x) * buf->scale_x) + 2.0f;
    float fy1 = gr_floorf((y1 - buf->origin_y) * buf->scale_y) + 2.0f;
    int ix0 = (int)gr_clampf(fx0, 0.0f, (float)buf->w);
    int iy0 = (int)gr_clampf(fy0, 0.0f, (float)buf->h);
    int ix1 = (int)gr_clampf(fx1, 0.0f, (float)buf->w);
    int iy1 = (int)gr_clampf(fy1, 0.0f, (float)buf->h);
    *px0 = ix0;
    *py0 = iy0;
    *px1 = ix1;
    *py1 = iy1;
}

static void gr_soft_raster_cmd(
    GrSoftBuf          *buf,
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    GrMat2D             xform,
    const GrClipEntry  *clips,
    int                 clip_depth
) {
    GrMat2D inv_m;
    if (!gr_mat_invert(xform, &inv_m)) {
        return;
    }
    float r, g, b, a;
    unpack_rgba(c->rgba, &r, &g, &b, &a);
    float inv_sx = (buf->scale_x > 0.0f) ? (1.0f / buf->scale_x) : 1.0f;
    float inv_sy = (buf->scale_y > 0.0f) ? (1.0f / buf->scale_y) : 1.0f;
    float px_scale = gr_minf(buf->scale_x, buf->scale_y);

    if (c->kind == GR_CMD_RECT || c->kind == GR_CMD_RECT_OUTLINE) {
        if (!gr_is_finite(c->x) || !gr_is_finite(c->y) || !gr_is_finite(c->w) || !gr_is_finite(c->h)
            || c->w <= 0.0f || c->h <= 0.0f || a <= 0.001f)
        {
            return;
        }
        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x, c->y, c->w, c->h, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        if (px0 >= px1 || py0 >= py1) {
            return;
        }
        GrRadii8 radii;
        size_t off = 0u;
        if (!gr_extract_radii8(slot, c, c->w, c->h, &radii, &off)) {
            return;
        }
        float thick = (c->kind == GR_CMD_RECT_OUTLINE) ? c->p1 : 0.0f;
        if (c->kind == GR_CMD_RECT_OUTLINE && (!gr_is_finite(thick) || thick <= 0.0f)) {
            return;
        }
        GrRadii8 raw_ir;
        for (int k = 0; k < 4; k++) {
            raw_ir.rx[k] = gr_maxf(0.0f, radii.rx[k] - thick);
            raw_ir.ry[k] = gr_maxf(0.0f, radii.ry[k] - thick);
        }
        float iw = c->w - 2.0f * thick;
        float ih = c->h - 2.0f * thick;
        GrRadii8 ir = gr_radii8_zero();
        if (c->kind == GR_CMD_RECT_OUTLINE && iw > 0.0f && ih > 0.0f) {
            gr_clamp_radii8(iw, ih, &raw_ir, &ir);
        }

        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(slot, wx, wy, inv_sx, inv_sy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                lx -= c->x;
                ly -= c->y;
                float d = gr_sd_round_box8_local(lx, ly, c->w, c->h, &radii);
                float cov = gr_clampf(0.5f - d * px_scale, 0.0f, 1.0f);
                if (c->kind == GR_CMD_RECT_OUTLINE && iw > 0.0f && ih > 0.0f && cov > 0.0f) {
                    float d_in = gr_sd_round_box8_local(lx - thick, ly - thick, iw, ih, &ir);
                    cov *= (1.0f - gr_clampf(0.5f - d_in * px_scale, 0.0f, 1.0f));
                }
                if (cov > 0.0f) {
                    gr_soft_blend_over(buf, px, py, r, g, b, a * cov * ccov);
                }
            }
        }
        return;
    }

    if (c->kind == GR_CMD_CIRCLE) {
        if (!gr_is_finite(c->x) || !gr_is_finite(c->y) || !gr_is_finite(c->p0)
            || c->p0 <= 0.0f || a <= 0.001f)
        {
            return;
        }
        float rad = c->p0;
        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x - rad, c->y - rad, rad * 2.0f, rad * 2.0f, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(slot, wx, wy, inv_sx, inv_sy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                float dx = lx - c->x;
                float dy = ly - c->y;
                float d = gr_sqrtf(dx * dx + dy * dy) - rad;
                float cov = gr_clampf(0.5f - d * px_scale, 0.0f, 1.0f);
                if (cov > 0.0f) {
                    gr_soft_blend_over(buf, px, py, r, g, b, a * cov * ccov);
                }
            }
        }
        return;
    }

    if (c->kind == GR_CMD_LINE) {
        if (!gr_is_finite(c->x) || !gr_is_finite(c->y) || !gr_is_finite(c->w)
            || !gr_is_finite(c->h) || !gr_is_finite(c->p1) || c->p1 <= 0.0f || a <= 0.001f)
        {
            return;
        }
        float x0, y0, x1, y1;
        gr_mat_apply(xform, c->x, c->y, &x0, &y0);
        gr_mat_apply(xform, c->w, c->h, &x1, &y1);
        float half_t = c->p1 * 0.5f * gr_sqrtf(gr_fabsf(xform.a * xform.d - xform.b * xform.c));
        float pad = half_t + 1.5f;
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(
            buf,
            gr_minf(x0, x1) - pad, gr_minf(y0, y1) - pad,
            gr_maxf(x0, x1) + pad, gr_maxf(y0, y1) + pad,
            &px0, &py0, &px1, &py1
        );
        float vx = x1 - x0;
        float vy = y1 - y0;
        float vlen2 = vx * vx + vy * vy;
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(slot, wx, wy, inv_sx, inv_sy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float t = (vlen2 > 1e-6f) ? gr_clampf(((wx - x0) * vx + (wy - y0) * vy) / vlen2, 0.0f, 1.0f) : 0.0f;
                float dx = wx - (x0 + vx * t);
                float dy = wy - (y0 + vy * t);
                float d = gr_sqrtf(dx * dx + dy * dy) - half_t;
                float cov = gr_clampf(0.5f - d * px_scale, 0.0f, 1.0f);
                if (cov > 0.0f) {
                    gr_soft_blend_over(buf, px, py, r, g, b, a * cov * ccov);
                }
            }
        }
        return;
    }

    if (c->kind == GR_CMD_GRADIENT) {
        if (!gr_is_finite(c->x) || !gr_is_finite(c->y) || !gr_is_finite(c->w)
            || !gr_is_finite(c->h) || c->w <= 0.0f || c->h <= 0.0f)
        {
            return;
        }
        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x, c->y, c->w, c->h, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        if (px0 >= px1 || py0 >= py1) {
            return;
        }
        GrRadii8 radii;
        GrGradientSpec gs;
        if (!gr_decode_gradient(slot, c, c->w, c->h, &radii, &gs)) {
            return;
        }
        float s_ang = 0.0f, c_ang = 1.0f;
        gr_sin_cos_deg(gs.angle_deg, &s_ang, &c_ang);
        float dx = s_ang;
        float dy = -c_ang;
        float grad_len = gr_fabsf(c->w * dx) + gr_fabsf(c->h * dy);
        float inv_len = (grad_len > 1e-5f) ? (1.0f / grad_len) : 0.0f;
        float dlx_dpx = inv_m.a * inv_sx;
        float dly_dpx = inv_m.b * inv_sx;
        float dlx_dpy = inv_m.c * inv_sy;
        float dly_dpy = inv_m.d * inv_sy;
        float dtx_lin = (dlx_dpx * dx + dly_dpx * dy) * inv_len;
        float dty_lin = (dlx_dpy * dx + dly_dpy * dy) * inv_len;
        float dt_px_lin = gr_sqrtf(dtx_lin * dtx_lin + dty_lin * dty_lin);
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(slot, wx, wy, inv_sx, inv_sy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                lx -= c->x;
                ly -= c->y;
                float d = gr_sd_round_box8_local(lx, ly, c->w, c->h, &radii);
                float cov = gr_clampf(0.5f - d * px_scale, 0.0f, 1.0f);
                if (cov <= 0.0f) { continue; }
                uint8_t px_rgba[4];
                gr_eval_gradient_pixel(
                    &gs, lx, ly, c->w, c->h, dx, dy, inv_len,
                    dlx_dpx, dly_dpx, dlx_dpy, dly_dpy, dt_px_lin,
                    gr_hash_dither(px, py), px_rgba
                );
                gr_soft_blend_over(
                    buf, px, py,
                    (float)px_rgba[0] / 255.0f,
                    (float)px_rgba[1] / 255.0f,
                    (float)px_rgba[2] / 255.0f,
                    ((float)px_rgba[3] / 255.0f) * cov * ccov
                );
            }
        }
        return;
    }

    if (c->kind == GR_CMD_SHADOW || c->kind == GR_CMD_INSET_SHADOW) {
        if (!gr_is_finite(c->x) || !gr_is_finite(c->y) || !gr_is_finite(c->w)
            || !gr_is_finite(c->h) || !gr_is_finite(c->p1) || c->w <= 0.0f || c->h <= 0.0f || a <= 0.001f)
        {
            return;
        }
        int is_inset = (c->kind == GR_CMD_INSET_SHADOW);
        float blur = (c->p1 > 0.0f) ? gr_minf(c->p1, 256.0f) : 0.0f;
        float pad = is_inset ? 0.0f : gr_minf(blur * 1.5f + 2.0f, 128.0f);
        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x - pad, c->y - pad, c->w + 2.0f * pad, c->h + 2.0f * pad, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        if (px0 >= px1 || py0 >= py1) {
            return;
        }
        GrRadii8 radii;
        size_t off = 0u;
        if (!gr_extract_radii8(slot, c, c->w, c->h, &radii, &off)) {
            return;
        }
        int cutout = 0;
        float cut_x = c->x, cut_y = c->y, cut_w = c->w, cut_h = c->h;
        GrRadii8 cut_r = radii;
        if (!is_inset) {
            if (!gr_decode_shadow_cutout(slot, c, off, &radii, &cutout, &cut_x, &cut_y, &cut_w, &cut_h, &cut_r)) {
                return;
            }
        }
        float cut_ox = cut_x - c->x;
        float cut_oy = cut_y - c->y;
        float ox = 0.0f, oy = 0.0f, spread = 0.0f;
        if (is_inset) {
            const uint8_t *sb = NULL;
            size_t sb_len = 0u;
            if (!gr_sideband_slice(slot, c, &sb, &sb_len)) { return; }
            if (sb_len > off) {
                if (sb_len - off < 12u) { return; }
                ox = gr_read_f32_le(sb + off);
                oy = gr_read_f32_le(sb + off + 4u);
                spread = gr_read_f32_le(sb + off + 8u);
                if (!gr_is_finite(ox) || !gr_is_finite(oy) || !gr_is_finite(spread)) { return; }
            }
        }
        float sigma = blur * 0.5f;
        float inv_s2 = (sigma > 0.01f) ? (1.0f / (sigma * 1.41421356f)) : 0.0f;
        float hx = ox + spread, hy = oy + spread;
        float hw_hole = c->w - 2.0f * spread, hh_hole = c->h - 2.0f * spread;
        if (is_inset && (!gr_is_finite(hx) || !gr_is_finite(hy)
            || !gr_is_finite(hw_hole) || !gr_is_finite(hh_hole)))
        {
            return;
        }
        GrRadii8 hr = gr_radii8_zero();
        if (is_inset && hw_hole > 0.0f && hh_hole > 0.0f) {
            GrRadii8 raw_hr;
            for (int k = 0; k < 4; k++) {
                raw_hr.rx[k] = (radii.rx[k] > 0.0f) ? gr_maxf(0.0f, radii.rx[k] - spread) : 0.0f;
                raw_hr.ry[k] = (radii.ry[k] > 0.0f) ? gr_maxf(0.0f, radii.ry[k] - spread) : 0.0f;
            }
            gr_clamp_radii8(hw_hole, hh_hole, &raw_hr, &hr);
        }
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(slot, wx, wy, inv_sx, inv_sy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                lx -= c->x;
                ly -= c->y;
                float cov = 0.0f;
                if (is_inset) {
                    float oc = gr_clampf(0.5f - gr_sd_round_box8_local(lx, ly, c->w, c->h, &radii) * px_scale, 0.0f, 1.0f);
                    if (oc > 0.0f) {
                        if (hw_hole <= 0.0f || hh_hole <= 0.0f) {
                            cov = oc;
                        } else if (blur <= 0.5f) {
                            float hc = gr_clampf(0.5f - gr_sd_round_box8_local(lx - hx, ly - hy, hw_hole, hh_hole, &hr) * px_scale, 0.0f, 1.0f);
                            cov = oc * (1.0f - hc);
                        } else {
                            cov = oc * (1.0f - shadow_rounded8_alpha(lx - hx, ly - hy, hw_hole, hh_hole, &hr, sigma, inv_s2));
                        }
                    }
                } else {
                    cov = (blur <= 0.5f)
                        ? gr_clampf(0.5f - gr_sd_round_box8_local(lx, ly, c->w, c->h, &radii) * px_scale, 0.0f, 1.0f)
                        : shadow_rounded8_alpha(lx, ly, c->w, c->h, &radii, sigma, inv_s2);
                    if (cutout && cov > 0.0f && cut_w > 0.0f && cut_h > 0.0f) {
                        float ic = gr_clampf(0.5f - gr_sd_round_box8_local(lx - cut_ox, ly - cut_oy, cut_w, cut_h, &cut_r) * px_scale, 0.0f, 1.0f);
                        cov *= (1.0f - ic);
                    }
                }
                if (cov > 0.0f) {
                    gr_soft_blend_over(buf, px, py, r, g, b, a * cov * ccov);
                }
            }
        }
        return;
    }

    if (c->kind == GR_CMD_IMAGE || c->kind == GR_CMD_IMAGE_SUBRECT) {
        if (!gr_is_finite(c->x) || !gr_is_finite(c->y) || !gr_is_finite(c->w)
            || !gr_is_finite(c->h) || c->w <= 0.0f || c->h <= 0.0f || a <= 0.001f)
        {
            return;
        }
        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x, c->y, c->w, c->h, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        if (px0 >= px1 || py0 >= py1) {
            return;
        }
        float uv[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
        int is_subrect = (c->kind == GR_CMD_IMAGE_SUBRECT);
        if (is_subrect) {
            const uint8_t *sb = NULL;
            size_t sb_len = 0u;
            if (!gr_sideband_slice(slot, c, &sb, &sb_len) || sb_len < 16u) {
                return;
            }
            for (int k = 0; k < 4; k++) {
                uv[k] = gr_read_f32_le(sb + (size_t)k * 4u);
                if (!gr_is_finite(uv[k])) { return; }
            }
            if (uv[0] < 0.0f || uv[2] > 1.0f || uv[0] >= uv[2]
                || uv[1] < 0.0f || uv[3] > 1.0f || uv[1] >= uv[3])
            {
                return;
            }
        }
        GrTexSource *src = tex_src_find((GrRid)c->resource_id);
        if (!src) {
            return;
        }
        float uw = uv[2] - uv[0];
        float vh = uv[3] - uv[1];
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(slot, wx, wy, inv_sx, inv_sy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                float rx_loc = lx - c->x;
                float ry_loc = ly - c->y;
                float edx = gr_maxf(-rx_loc, rx_loc - c->w);
                float edy = gr_maxf(-ry_loc, ry_loc - c->h);
                float ecov = gr_clampf(0.5f - gr_maxf(edx, edy) * px_scale, 0.0f, 1.0f);
                if (ecov <= 0.0f) {
                    continue;
                }
                float u_loc = gr_clampf(rx_loc / c->w, 0.0f, 1.0f);
                float v_loc = gr_clampf(ry_loc / c->h, 0.0f, 1.0f);
                float su = uv[0] + u_loc * uw;
                float sv = uv[1] + v_loc * vh;
                if (is_subrect) {
                    gr_clamp_subrect_uv(uv, (int)src->w, (int)src->h, &su, &sv);
                }
                uint8_t spx[4];
                sample_rgba_bilinear(src->rgba, (int)src->w, (int)src->h, su, sv, spx);
                gr_soft_blend_over(
                    buf, px, py,
                    ((float)spx[0] / 255.0f) * r,
                    ((float)spx[1] / 255.0f) * g,
                    ((float)spx[2] / 255.0f) * b,
                    ((float)spx[3] / 255.0f) * a * ecov * ccov
                );
            }
        }
    }
}

static void gr_soft_apply_box_blur(GrSoftBuf *buf, float blur_radius_px) {
    if (blur_radius_px <= 0.5f || buf->w <= 1 || buf->h <= 1) {
        return;
    }
    int rad_x = (int)gr_clampf(blur_radius_px * buf->scale_x - 0.5f + 0.5f, 1.0f, 64.0f);
    int rad_y = (int)gr_clampf(blur_radius_px * buf->scale_y - 0.5f + 0.5f, 1.0f, 64.0f);

    size_t nfloats = (size_t)buf->w * (size_t)buf->h * 4u;
    float *tmp = (float *)malloc(nfloats * sizeof(float));
    if (!tmp) {
        return;
    }
    // 3-pass O(W*H) sliding-window separable box blur (quadratic B-spline Gaussian approx).
    int w = buf->w;
    int h = buf->h;
    double inv_kx = 1.0 / (double)(2 * rad_x + 1);
    double inv_ky = 1.0 / (double)(2 * rad_y + 1);
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < h; y++) {
            const float *row = buf->rgba + (size_t)y * (size_t)w * 4u;
            float *drow = tmp + (size_t)y * (size_t)w * 4u;
            double s0 = (double)(rad_x + 1) * (double)row[0];
            double s1 = (double)(rad_x + 1) * (double)row[1];
            double s2 = (double)(rad_x + 1) * (double)row[2];
            double s3 = (double)(rad_x + 1) * (double)row[3];
            for (int k = 1; k <= rad_x; k++) {
                int sx = (k < w) ? k : (w - 1);
                const float *p = row + (size_t)sx * 4u;
                s0 += (double)p[0]; s1 += (double)p[1]; s2 += (double)p[2]; s3 += (double)p[3];
            }
            for (int x = 0; x < w; x++) {
                float *d = drow + (size_t)x * 4u;
                d[0] = (float)(s0 * inv_kx);
                d[1] = (float)(s1 * inv_kx);
                d[2] = (float)(s2 * inv_kx);
                d[3] = (float)(s3 * inv_kx);
                int lx = x - rad_x;
                if (lx < 0) { lx = 0; }
                int rx = x + rad_x + 1;
                if (rx >= w) { rx = w - 1; }
                const float *lp = row + (size_t)lx * 4u;
                const float *rp = row + (size_t)rx * 4u;
                s0 += (double)rp[0] - (double)lp[0];
                s1 += (double)rp[1] - (double)lp[1];
                s2 += (double)rp[2] - (double)lp[2];
                s3 += (double)rp[3] - (double)lp[3];
            }
        }
        for (int x = 0; x < w; x++) {
            const float *c0 = tmp + (size_t)x * 4u;
            double s0 = (double)(rad_y + 1) * (double)c0[0];
            double s1 = (double)(rad_y + 1) * (double)c0[1];
            double s2 = (double)(rad_y + 1) * (double)c0[2];
            double s3 = (double)(rad_y + 1) * (double)c0[3];
            for (int k = 1; k <= rad_y; k++) {
                int sy = (k < h) ? k : (h - 1);
                const float *p = tmp + ((size_t)sy * (size_t)w + (size_t)x) * 4u;
                s0 += (double)p[0]; s1 += (double)p[1]; s2 += (double)p[2]; s3 += (double)p[3];
            }
            for (int y = 0; y < h; y++) {
                float *d = buf->rgba + ((size_t)y * (size_t)w + (size_t)x) * 4u;
                d[0] = (float)(s0 * inv_ky);
                d[1] = (float)(s1 * inv_ky);
                d[2] = (float)(s2 * inv_ky);
                d[3] = (float)(s3 * inv_ky);
                int ly = y - rad_y;
                if (ly < 0) { ly = 0; }
                int ry = y + rad_y + 1;
                if (ry >= h) { ry = h - 1; }
                const float *lp = tmp + ((size_t)ly * (size_t)w + (size_t)x) * 4u;
                const float *rp = tmp + ((size_t)ry * (size_t)w + (size_t)x) * 4u;
                s0 += (double)rp[0] - (double)lp[0];
                s1 += (double)rp[1] - (double)lp[1];
                s2 += (double)rp[2] - (double)lp[2];
                s3 += (double)rp[3] - (double)lp[3];
            }
        }
    }
    free(tmp);
}

static void gr_soft_apply_color_matrix(GrSoftBuf *buf, const float m[20]) {
    size_t npix = (size_t)buf->w * (size_t)buf->h;
    for (size_t i = 0; i < npix; i++) {
        float *p = buf->rgba + i * 4u;
        float a = p[3];
        if (a <= 1e-5f) { continue; }
        float inv_a = 1.0f / a;
        float r = p[0] * inv_a;
        float g = p[1] * inv_a;
        float b = p[2] * inv_a;
        float nr = gr_clampf(m[0] * r + m[1] * g + m[2] * b + m[3] * a + m[4], 0.0f, 1.0f);
        float ng = gr_clampf(m[5] * r + m[6] * g + m[7] * b + m[8] * a + m[9], 0.0f, 1.0f);
        float nb = gr_clampf(m[10] * r + m[11] * g + m[12] * b + m[13] * a + m[14], 0.0f, 1.0f);
        float na = gr_clampf(m[15] * r + m[16] * g + m[17] * b + m[18] * a + m[19], 0.0f, 1.0f);
        p[0] = nr * na;
        p[1] = ng * na;
        p[2] = nb * na;
        p[3] = na;
    }
}

static void gr_soft_apply_box_blur_alpha(
    float *alpha,
    int    w,
    int    h,
    float  scale_x,
    float  scale_y,
    float  blur_radius_px
) {
    if (blur_radius_px <= 0.5f || w <= 1 || h <= 1) {
        return;
    }
    int rad_x = (int)gr_clampf(blur_radius_px * scale_x, 1.0f, 64.0f);
    int rad_y = (int)gr_clampf(blur_radius_px * scale_y, 1.0f, 64.0f);
    size_t npix = (size_t)w * (size_t)h;
    float *tmp = (float *)malloc(npix * sizeof(float));
    if (!tmp) {
        return;
    }
    double inv_kx = 1.0 / (double)(2 * rad_x + 1);
    double inv_ky = 1.0 / (double)(2 * rad_y + 1);
    for (int pass = 0; pass < 3; pass++) {
        for (int y = 0; y < h; y++) {
            const float *row = alpha + (size_t)y * (size_t)w;
            float *drow = tmp + (size_t)y * (size_t)w;
            double s = (double)(rad_x + 1) * (double)row[0];
            for (int k = 1; k <= rad_x; k++) {
                int sx = (k < w) ? k : (w - 1);
                s += (double)row[sx];
            }
            for (int x = 0; x < w; x++) {
                drow[x] = (float)(s * inv_kx);
                int lx = x - rad_x;
                if (lx < 0) { lx = 0; }
                int rx = x + rad_x + 1;
                if (rx >= w) { rx = w - 1; }
                s += (double)row[rx] - (double)row[lx];
            }
        }
        for (int x = 0; x < w; x++) {
            double s = (double)(rad_y + 1) * (double)tmp[x];
            for (int k = 1; k <= rad_y; k++) {
                int sy = (k < h) ? k : (h - 1);
                s += (double)tmp[(size_t)sy * (size_t)w + (size_t)x];
            }
            for (int y = 0; y < h; y++) {
                alpha[(size_t)y * (size_t)w + (size_t)x] = (float)(s * inv_ky);
                int ly = y - rad_y;
                if (ly < 0) { ly = 0; }
                int ry = y + rad_y + 1;
                if (ry >= h) { ry = h - 1; }
                s += (double)tmp[(size_t)ry * (size_t)w + (size_t)x]
                   - (double)tmp[(size_t)ly * (size_t)w + (size_t)x];
            }
        }
    }
    free(tmp);
}

static void gr_soft_apply_drop_shadow(
    GrSoftBuf *buf,
    float      dx,
    float      dy,
    float      blur_px,
    uint32_t   rgba
) {
    float sr, sg, sb, sa;
    unpack_rgba(rgba, &sr, &sg, &sb, &sa);
    if (sa <= 0.001f || buf->w <= 0 || buf->h <= 0) {
        return;
    }
    int w = buf->w;
    int h = buf->h;
    float off_x = gr_clampf(dx, -128.0f, 128.0f) * buf->scale_x;
    float off_y = gr_clampf(dy, -128.0f, 128.0f) * buf->scale_y;
    if (!gr_is_finite(off_x) || !gr_is_finite(off_y)
        || gr_fabsf(off_x) > (float)w + 2.0f || gr_fabsf(off_y) > (float)h + 2.0f)
    {
        return;
    }
    size_t npix = (size_t)w * (size_t)h;
    float *sh_a = (float *)calloc(npix, sizeof(float));
    if (!sh_a) {
        return;
    }
    for (int py = 0; py < h; py++) {
        float sy = (float)py - off_y;
        int y0 = (int)gr_floorf(sy);
        float ty = sy - (float)y0;
        int y1 = y0 + 1;
        for (int px = 0; px < w; px++) {
            float sx = (float)px - off_x;
            int x0 = (int)gr_floorf(sx);
            float tx = sx - (float)x0;
            int x1 = x0 + 1;
            float a00 = (x0 >= 0 && x0 < w && y0 >= 0 && y0 < h) ? buf->rgba[((size_t)y0 * (size_t)w + (size_t)x0) * 4u + 3u] : 0.0f;
            float a10 = (x1 >= 0 && x1 < w && y0 >= 0 && y0 < h) ? buf->rgba[((size_t)y0 * (size_t)w + (size_t)x1) * 4u + 3u] : 0.0f;
            float a01 = (x0 >= 0 && x0 < w && y1 >= 0 && y1 < h) ? buf->rgba[((size_t)y1 * (size_t)w + (size_t)x0) * 4u + 3u] : 0.0f;
            float a11 = (x1 >= 0 && x1 < w && y1 >= 0 && y1 < h) ? buf->rgba[((size_t)y1 * (size_t)w + (size_t)x1) * 4u + 3u] : 0.0f;
            float top = a00 + (a10 - a00) * tx;
            float bot = a01 + (a11 - a01) * tx;
            sh_a[(size_t)py * (size_t)w + (size_t)px] = gr_clampf(top + (bot - top) * ty, 0.0f, 1.0f);
        }
    }
    if (blur_px > 0.5f) {
        gr_soft_apply_box_blur_alpha(sh_a, w, h, buf->scale_x, buf->scale_y, gr_clampf(blur_px, 0.0f, 64.0f));
    }
    // Composite source OVER blurred offset shadow (premultiplied RGBA).
    for (size_t i = 0; i < npix; i++) {
        float a_sh = gr_clampf(sh_a[i], 0.0f, 1.0f) * sa;
        if (a_sh <= 1e-5f) {
            continue;
        }
        float *p = buf->rgba + i * 4u;
        float inv_src_a = 1.0f - gr_clampf(p[3], 0.0f, 1.0f);
        p[0] += sr * a_sh * inv_src_a;
        p[1] += sg * a_sh * inv_src_a;
        p[2] += sb * a_sh * inv_src_a;
        p[3] += a_sh * inv_src_a;
    }
    free(sh_a);
}

static void gr_filter_chain_pad(
    const uint8_t *sb,
    size_t         sb_len,
    float         *pad_l,
    float         *pad_t,
    float         *pad_r,
    float         *pad_b
) {
    *pad_l = *pad_t = *pad_r = *pad_b = 0.0f;
    if (!sb || sb_len < 4u) {
        return;
    }
    int count = (int)sb[0];
    if (count <= 0 || count > 8) {
        return;
    }
    size_t pos = 4u;
    float pl = 0.0f, pt = 0.0f, pr = 0.0f, pb = 0.0f;
    for (int i = 0; i < count; i++) {
        if (sb_len - pos < 16u) {
            break;
        }
        const uint8_t *op = sb + pos;
        uint32_t kind = gr_read_u32_le(op);
        size_t stride = (kind == GR_FILTER_OP_DROP_SHADOW) ? 20u : 16u;
        if (sb_len - pos < stride) {
            break;
        }
        pos += stride;
        float p0 = gr_read_f32_le(op + 4u);
        if (kind == GR_FILTER_OP_BLUR && gr_is_finite(p0) && p0 > 0.5f) {
            float bp = gr_minf(gr_clampf(p0, 0.0f, 64.0f) * 1.5f + 2.0f, 64.0f);
            pl += bp; pt += bp; pr += bp; pb += bp;
        } else if (kind == GR_FILTER_OP_DROP_SHADOW) {
            float p1 = gr_read_f32_le(op + 8u);
            float p2 = gr_read_f32_le(op + 12u);
            if (gr_is_finite(p0) && gr_is_finite(p1) && gr_is_finite(p2) && p2 >= 0.0f) {
                float dx = gr_clampf(p0, -128.0f, 128.0f);
                float dy = gr_clampf(p1, -128.0f, 128.0f);
                float bp = (p2 > 0.5f) ? gr_minf(gr_clampf(p2, 0.0f, 64.0f) * 1.5f + 2.0f, 64.0f) : 2.0f;
                pl += gr_maxf(0.0f, -dx) + bp;
                pr += gr_maxf(0.0f,  dx) + bp;
                pt += gr_maxf(0.0f, -dy) + bp;
                pb += gr_maxf(0.0f,  dy) + bp;
            }
        }
    }
    *pad_l = gr_clampf(pl, 0.0f, 192.0f);
    *pad_t = gr_clampf(pt, 0.0f, 192.0f);
    *pad_r = gr_clampf(pr, 0.0f, 192.0f);
    *pad_b = gr_clampf(pb, 0.0f, 192.0f);
}

static void gr_soft_apply_filter_chain(
    GrSoftBuf     *buf,
    const uint8_t *sb,
    size_t         sb_len
) {
    if (!sb || sb_len < 4u) {
        return;
    }
    int count = (int)sb[0];
    if (count <= 0 || count > 8) {
        return;
    }
    size_t pos = 4u;
    for (int i = 0; i < count; i++) {
        if (sb_len - pos < 16u) {
            break;
        }
        const uint8_t *op = sb + pos;
        uint32_t kind = gr_read_u32_le(op);
        size_t stride = (kind == GR_FILTER_OP_DROP_SHADOW) ? 20u : 16u;
        if (sb_len - pos < stride) {
            break;
        }
        pos += stride;
        float p0 = gr_read_f32_le(op + 4u);
        if (!gr_is_finite(p0)) {
            continue;
        }
        if (kind == GR_FILTER_OP_BLUR) {
            gr_soft_apply_box_blur(buf, gr_clampf(p0, 0.0f, 64.0f));
        } else if (kind == GR_FILTER_OP_GRAYSCALE) {
            // Grayscale(t)
            float t = gr_clampf(p0, 0.0f, 1.0f);
            float u = 1.0f - t;
            float m[20] = {
                u + 0.2126f * t, 0.7152f * t,     0.0722f * t,     0.0f, 0.0f,
                0.2126f * t,     u + 0.7152f * t, 0.0722f * t,     0.0f, 0.0f,
                0.2126f * t,     0.7152f * t,     u + 0.0722f * t, 0.0f, 0.0f,
                0.0f,            0.0f,            0.0f,            1.0f, 0.0f
            };
            gr_soft_apply_color_matrix(buf, m);
        } else if (kind == GR_FILTER_OP_BRIGHTNESS) {
            // Brightness(s)
            float s = gr_clampf(p0, 0.0f, 8.0f);
            float m[20] = {
                s,    0.0f, 0.0f, 0.0f, 0.0f,
                0.0f, s,    0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, s,    0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f, 0.0f
            };
            gr_soft_apply_color_matrix(buf, m);
        } else if (kind == GR_FILTER_OP_CONTRAST) {
            // Contrast(s)
            float s = gr_clampf(p0, 0.0f, 8.0f);
            float off = 0.5f * (1.0f - s);
            float m[20] = {
                s,    0.0f, 0.0f, 0.0f, off,
                0.0f, s,    0.0f, 0.0f, off,
                0.0f, 0.0f, s,    0.0f, off,
                0.0f, 0.0f, 0.0f, 1.0f, 0.0f
            };
            gr_soft_apply_color_matrix(buf, m);
        } else if (kind == GR_FILTER_OP_INVERT) {
            // Invert(t)
            float t = gr_clampf(p0, 0.0f, 1.0f);
            float s = 1.0f - 2.0f * t;
            float m[20] = {
                s,    0.0f, 0.0f, 0.0f, t,
                0.0f, s,    0.0f, 0.0f, t,
                0.0f, 0.0f, s,    0.0f, t,
                0.0f, 0.0f, 0.0f, 1.0f, 0.0f
            };
            gr_soft_apply_color_matrix(buf, m);
        } else if (kind == GR_FILTER_OP_SEPIA) {
            // Sepia(t)
            float t = gr_clampf(p0, 0.0f, 1.0f);
            float u = 1.0f - t;
            float m[20] = {
                u + 0.393f * t, 0.769f * t,     0.189f * t,     0.0f, 0.0f,
                0.349f * t,     u + 0.686f * t, 0.168f * t,     0.0f, 0.0f,
                0.272f * t,     0.534f * t,     u + 0.131f * t, 0.0f, 0.0f,
                0.0f,           0.0f,           0.0f,           1.0f, 0.0f
            };
            gr_soft_apply_color_matrix(buf, m);
        } else if (kind == GR_FILTER_OP_SATURATE) {
            // Saturate(s)
            float s = gr_clampf(p0, 0.0f, 8.0f);
            float u = 1.0f - s;
            float m[20] = {
                0.2126f * u + s, 0.7152f * u,     0.0722f * u,     0.0f, 0.0f,
                0.2126f * u,     0.7152f * u + s, 0.0722f * u,     0.0f, 0.0f,
                0.2126f * u,     0.7152f * u,     0.0722f * u + s, 0.0f, 0.0f,
                0.0f,            0.0f,            0.0f,            1.0f, 0.0f
            };
            gr_soft_apply_color_matrix(buf, m);
        } else if (kind == GR_FILTER_OP_HUE_ROTATE) {
            // HueRotate(deg) per W3C Filter Effects Level 1 feColorMatrix.
            float s = 0.0f, c = 1.0f;
            gr_sin_cos_deg(p0, &s, &c);
            float m[20] = {
                0.213f + c * 0.787f - s * 0.213f, 0.715f - c * 0.715f - s * 0.715f, 0.072f - c * 0.072f + s * 0.928f, 0.0f, 0.0f,
                0.213f - c * 0.213f + s * 0.143f, 0.715f + c * 0.285f + s * 0.140f, 0.072f - c * 0.072f - s * 0.283f, 0.0f, 0.0f,
                0.213f - c * 0.213f - s * 0.787f, 0.715f - c * 0.715f + s * 0.715f, 0.072f + c * 0.928f + s * 0.072f, 0.0f, 0.0f,
                0.0f,                             0.0f,                             0.0f,                             1.0f, 0.0f
            };
            gr_soft_apply_color_matrix(buf, m);
        } else if (kind == GR_FILTER_OP_OPACITY) {
            // Opacity(t)
            float t = gr_clampf(p0, 0.0f, 1.0f);
            size_t npix = (size_t)buf->w * (size_t)buf->h;
            for (size_t pi = 0; pi < npix; pi++) {
                float *p = buf->rgba + pi * 4u;
                p[0] *= t;
                p[1] *= t;
                p[2] *= t;
                p[3] *= t;
            }
        } else if (kind == GR_FILTER_OP_DROP_SHADOW) {
            float p1 = gr_read_f32_le(op + 8u);
            float p2 = gr_read_f32_le(op + 12u);
            uint32_t rgba = gr_read_u32_le(op + 16u);
            if (gr_is_finite(p1) && gr_is_finite(p2) && p2 >= 0.0f) {
                gr_soft_apply_drop_shadow(buf, p0, p1, p2, rgba);
            }
        }
    }
}

static GrRid gr_soft_upload_cached(const GrSoftBuf *buf, uint64_t cache_key) {
    size_t npix = (size_t)buf->w * (size_t)buf->h;
    uint8_t *out = (uint8_t *)malloc(npix * 4u);
    if (!out) {
        return GR_R_INVALID_ID;
    }
    for (size_t i = 0; i < npix; i++) {
        const float *p = buf->rgba + i * 4u;
        float a = gr_clampf(p[3], 0.0f, 1.0f);
        uint8_t *dp = out + i * 4u;
        if (a > 1e-5f) {
            float inv_a = 1.0f / a;
            dp[0] = (uint8_t)gr_clampf(p[0] * inv_a * 255.0f + 0.5f, 0.0f, 255.0f);
            dp[1] = (uint8_t)gr_clampf(p[1] * inv_a * 255.0f + 0.5f, 0.0f, 255.0f);
            dp[2] = (uint8_t)gr_clampf(p[2] * inv_a * 255.0f + 0.5f, 0.0f, 255.0f);
            dp[3] = (uint8_t)gr_clampf(a * 255.0f + 0.5f, 0.0f, 255.0f);
        } else {
            dp[0] = dp[1] = dp[2] = dp[3] = 0u;
        }
    }
    GrRid tex = g_gfx.api.Rtexture_create_from_pixels(out, buf->w, buf->h);
    free(out);
    if (!rid_valid(tex)) {
        return GR_R_INVALID_ID;
    }

    int slot_idx = -1;
    uint64_t oldest = UINT64_MAX;
    for (int i = 0; i < GR_LAYER_CACHE_SLOTS; i++) {
        if (!g_gfx.layer_cache[i].active) {
            slot_idx = i;
            break;
        }
        if (g_gfx.layer_cache[i].last_frame < g_gfx.paint_frame_seq
            && g_gfx.layer_cache[i].last_use < oldest)
        {
            oldest = g_gfx.layer_cache[i].last_use;
            slot_idx = i;
        }
    }
    if (slot_idx >= 0) {
        GrLayerEntry *e = &g_gfx.layer_cache[slot_idx];
        if (e->active && rid_valid(e->tex)) {
            (void)deferred_tex_enqueue(e->tex);
        }
        e->active = 1;
        e->hash = cache_key;
        e->tex = tex;
        e->last_use = ++g_gfx.cache_tick;
        e->last_frame = g_gfx.paint_frame_seq;
    } else if (!deferred_tex_enqueue(tex)) {
        return GR_R_INVALID_ID;
    }
    return tex;
}

static GrRid gr_layer_cache_find(uint64_t cache_key) {
    for (int i = 0; i < GR_LAYER_CACHE_SLOTS; i++) {
        GrLayerEntry *e = &g_gfx.layer_cache[i];
        if (e->active && e->hash == cache_key) {
            e->last_use = ++g_gfx.cache_tick;
            e->last_frame = g_gfx.paint_frame_seq;
            return e->tex;
        }
    }
    return GR_R_INVALID_ID;
}

static uint64_t gr_hash_cmd_range(
    const GrWindowSlot *slot,
    size_t              start_idx,
    size_t              end_idx,
    GrMat2D             base_xform,
    const GrClipEntry  *clips,
    int                 clip_depth
) {
    uint64_t h = 14695981039346656037ULL;
    h = gr_fnv1a_bytes(h, &base_xform, sizeof(base_xform));
    h = gr_fnv1a_i32(h, clip_depth);
    for (int i = 0; i < clip_depth; i++) {
        h = gr_fnv1a_bytes(h, &clips[i], sizeof(clips[i]));
        if (clips[i].path_kind == GR_CLIP_PATH_POLYGON && clips[i].poly_count >= 3u) {
            size_t off = (size_t)clips[i].poly_text_start;
            size_t len = (size_t)clips[i].poly_count * 8u;
            if (slot->text_buf && off <= slot->text_len && len <= slot->text_len - off) {
                h = gr_fnv1a_bytes(h, slot->text_buf + off, len);
            }
        }
    }
    for (size_t i = start_idx; i < end_idx; i++) {
        const GrDisplayCmd *c = &slot->cmds[i];
        h = gr_fnv1a_bytes(h, c, sizeof(*c));
        const uint8_t *sb = NULL;
        size_t sb_len = 0u;
        if (c->text_len > 0u && gr_sideband_slice(slot, c, &sb, &sb_len)) {
            h = gr_fnv1a_bytes(h, sb, sb_len);
        }
        if (c->kind == GR_CMD_IMAGE || c->kind == GR_CMD_IMAGE_SUBRECT) {
            GrTexSource *src = tex_src_find((GrRid)c->resource_id);
            h = gr_fnv1a_u32(h, src ? src->gen : 0u);
        }
    }
    return h;
}

static float gr_slot_dpi_scale(const GrWindowSlot *slot) {
    if (!slot || !gr_is_finite(slot->last_canvas_scale)
        || slot->last_canvas_scale <= 0.0f || slot->last_canvas_scale > 64.0f)
    {
        return 1.0f;
    }
    return slot->last_canvas_scale;
}

static uint64_t gr_hash_layer_viewport(
    uint64_t key,
    float    vx0,
    float    vy0,
    float    vw,
    float    vh,
    float    dpi_scale
) {
    key = gr_fnv1a_i32(key, gr_q_halfpx(vx0));
    key = gr_fnv1a_i32(key, gr_q_halfpx(vy0));
    key = gr_fnv1a_i32(key, gr_q_halfpx(vw));
    key = gr_fnv1a_i32(key, gr_q_halfpx(vh));
    key = gr_fnv1a_i32(key, (int32_t)(dpi_scale * 1024.0f + 0.5f));
    return key;
}

static void gr_calc_layer_dims(
    float  vw,
    float  vh,
    float  dpi_scale,
    int   *out_w,
    int   *out_h
) {
    float sc = 1.0f;
    gr_calc_bounded_dims(
        vw * dpi_scale, vh * dpi_scale,
        GR_LAYER_MAX_DIM, GR_LAYER_MAX_PIXELS, 2,
        out_w, out_h, &sc
    );
    (void)sc;
}

// Rasterizes a rotated single primitive into `layer_cache` over its transformed AABB.
static void draw_rotated_cmd_cached(
    GrRPainter         *painter,
    const GrWindowSlot *slot,
    size_t              cmd_idx,
    GrMat2D             xform,
    const GrClipEntry  *clips,
    int                 clip_depth
) {
    const GrDisplayCmd *c = &slot->cmds[cmd_idx];
    float bx = c->x, by = c->y, bw = c->w, bh = c->h;
    if (c->kind == GR_CMD_CIRCLE) {
        bx = c->x - c->p0;
        by = c->y - c->p0;
        bw = c->p0 * 2.0f;
        bh = c->p0 * 2.0f;
    } else if (c->kind == GR_CMD_SHADOW) {
        float pad = gr_minf(gr_maxf(c->p1, 0.0f) * 1.5f + 2.0f, 128.0f);
        bx -= pad; by -= pad; bw += 2.0f * pad; bh += 2.0f * pad;
    }
    if (!gr_is_finite(bx) || !gr_is_finite(by) || !gr_is_finite(bw) || !gr_is_finite(bh)
        || bw <= 0.0f || bh <= 0.0f)
    {
        return;
    }
    float ax0, ay0, ax1, ay1;
    gr_mat_transform_aabb(xform, bx, by, bw, bh, &ax0, &ay0, &ax1, &ay1);
    float aw = ax1 - ax0 + 2.0f;
    float ah = ay1 - ay0 + 2.0f;
    float ox = ax0 - 1.0f;
    float oy = ay0 - 1.0f;
    if (!gr_is_finite(aw) || !gr_is_finite(ah) || aw <= 0.0f || ah <= 0.0f) {
        return;
    }

    float dpi_scale = gr_slot_dpi_scale(slot);
    uint64_t key = gr_hash_cmd_range(slot, cmd_idx, cmd_idx + 1u, xform, clips, clip_depth);
    key = gr_fnv1a_i32(key, (int32_t)(dpi_scale * 1024.0f + 0.5f));
    key = gr_fnv1a_i32(key, 0x524F5431);
    GrRid cached = gr_layer_cache_find(key);
    if (rid_valid(cached)) {
        g_gfx.api.Rdraw_image(painter, cached, ox, oy, aw, ah, 1.0f, 1.0f, 1.0f, 1.0f);
        return;
    }

    int out_w = 2, out_h = 2;
    gr_calc_layer_dims(aw, ah, dpi_scale, &out_w, &out_h);

    float *fbuf = (float *)calloc((size_t)out_w * (size_t)out_h * 4u, sizeof(float));
    if (!fbuf) {
        return;
    }
    GrSoftBuf sb;
    sb.rgba = fbuf;
    sb.w = out_w;
    sb.h = out_h;
    sb.origin_x = ox;
    sb.origin_y = oy;
    sb.scale_x = (float)out_w / aw;
    sb.scale_y = (float)out_h / ah;

    gr_soft_raster_cmd(&sb, slot, c, xform, clips, clip_depth);
    GrRid tex = gr_soft_upload_cached(&sb, key);
    free(fbuf);
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, ox, oy, aw, ah, 1.0f, 1.0f, 1.0f, 1.0f);
    }
}

// ============================================================================
// W3C Compositing & Blending Level 1 (Separable + Non-Separable HSL Modes)
// ============================================================================

static int gr_decode_blend_mode(float p1, int *out_mode) {
    if (!gr_is_finite(p1) || p1 < -0.01f || p1 > (float)GR_BLEND_LUMINOSITY + 0.01f) {
        return 0;
    }
    int bm = (int)(p1 + 0.5f);
    if (bm < GR_BLEND_NORMAL || bm > GR_BLEND_LUMINOSITY || gr_fabsf(p1 - (float)bm) > 0.01f) {
        return 0;
    }
    *out_mode = bm;
    return 1;
}

static float gr_blend_channel_sep(int mode, float cb, float cs) {
    switch (mode) {
        case GR_BLEND_NORMAL:
            return cs;
        case GR_BLEND_MULTIPLY:
            return cb * cs;
        case GR_BLEND_SCREEN:
            return cb + cs - cb * cs;
        case GR_BLEND_OVERLAY:
            return (cb <= 0.5f) ? (2.0f * cb * cs) : (1.0f - 2.0f * (1.0f - cb) * (1.0f - cs));
        case GR_BLEND_DARKEN:
            return gr_minf(cb, cs);
        case GR_BLEND_LIGHTEN:
            return gr_maxf(cb, cs);
        case GR_BLEND_COLOR_DODGE:
            if (cb <= 0.0f) { return 0.0f; }
            if (cs >= 1.0f - 1e-6f) { return 1.0f; }
            return gr_minf(1.0f, cb / (1.0f - cs));
        case GR_BLEND_COLOR_BURN:
            if (cb >= 1.0f) { return 1.0f; }
            if (cs <= 1e-6f) { return 0.0f; }
            return 1.0f - gr_minf(1.0f, (1.0f - cb) / cs);
        case GR_BLEND_HARD_LIGHT:
            return (cs <= 0.5f) ? (2.0f * cb * cs) : (1.0f - 2.0f * (1.0f - cb) * (1.0f - cs));
        case GR_BLEND_SOFT_LIGHT:
            if (cs <= 0.5f) {
                return cb - (1.0f - 2.0f * cs) * cb * (1.0f - cb);
            } else {
                float d = (cb <= 0.25f)
                    ? (((16.0f * cb - 12.0f) * cb + 4.0f) * cb)
                    : gr_sqrtf(cb);
                return cb + (2.0f * cs - 1.0f) * (d - cb);
            }
        case GR_BLEND_DIFFERENCE:
            return gr_fabsf(cb - cs);
        case GR_BLEND_EXCLUSION:
            return cb + cs - 2.0f * cb * cs;
        default:
            return cs;
    }
}

static float gr_blend_lum(const float c[3]) {
    return 0.3f * c[0] + 0.59f * c[1] + 0.11f * c[2];
}

static float gr_blend_sat(const float c[3]) {
    return gr_maxf(c[0], gr_maxf(c[1], c[2])) - gr_minf(c[0], gr_minf(c[1], c[2]));
}

static void gr_blend_clip_color(float c[3]) {
    float l = gr_blend_lum(c);
    float n = gr_minf(c[0], gr_minf(c[1], c[2]));
    float x = gr_maxf(c[0], gr_maxf(c[1], c[2]));
    if (n < 0.0f) {
        float denom = l - n;
        if (denom > 1e-6f) {
            float k = l / denom;
            for (int i = 0; i < 3; i++) {
                c[i] = l + (c[i] - l) * k;
            }
        }
    }
    if (x > 1.0f) {
        float denom = x - l;
        if (denom > 1e-6f) {
            float k = (1.0f - l) / denom;
            for (int i = 0; i < 3; i++) {
                c[i] = l + (c[i] - l) * k;
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        c[i] = gr_clampf(c[i], 0.0f, 1.0f);
    }
}

static void gr_blend_set_lum(float c[3], float l) {
    float d = l - gr_blend_lum(c);
    c[0] += d;
    c[1] += d;
    c[2] += d;
    gr_blend_clip_color(c);
}

static void gr_blend_set_sat(float c[3], float s) {
    int i_min = 0, i_mid = 1, i_max = 2;
    if (c[i_min] > c[i_mid]) { int t = i_min; i_min = i_mid; i_mid = t; }
    if (c[i_mid] > c[i_max]) { int t = i_mid; i_mid = i_max; i_max = t; }
    if (c[i_min] > c[i_mid]) { int t = i_min; i_min = i_mid; i_mid = t; }
    float span = c[i_max] - c[i_min];
    if (span > 1e-6f) {
        c[i_mid] = ((c[i_mid] - c[i_min]) * s) / span;
        c[i_max] = s;
    } else {
        c[i_mid] = 0.0f;
        c[i_max] = 0.0f;
    }
    c[i_min] = 0.0f;
}

static void gr_blend_rgb_w3c(int mode, const float cb[3], const float cs[3], float out[3]) {
    if (mode < GR_BLEND_HUE) {
        out[0] = gr_clampf(gr_blend_channel_sep(mode, cb[0], cs[0]), 0.0f, 1.0f);
        out[1] = gr_clampf(gr_blend_channel_sep(mode, cb[1], cs[1]), 0.0f, 1.0f);
        out[2] = gr_clampf(gr_blend_channel_sep(mode, cb[2], cs[2]), 0.0f, 1.0f);
        return;
    }
    if (mode == GR_BLEND_HUE) {
        out[0] = cs[0]; out[1] = cs[1]; out[2] = cs[2];
        gr_blend_set_sat(out, gr_blend_sat(cb));
        gr_blend_set_lum(out, gr_blend_lum(cb));
    } else if (mode == GR_BLEND_SATURATION) {
        out[0] = cb[0]; out[1] = cb[1]; out[2] = cb[2];
        gr_blend_set_sat(out, gr_blend_sat(cs));
        gr_blend_set_lum(out, gr_blend_lum(cb));
    } else if (mode == GR_BLEND_COLOR) {
        out[0] = cs[0]; out[1] = cs[1]; out[2] = cs[2];
        gr_blend_set_lum(out, gr_blend_lum(cb));
    } else {
        // GR_BLEND_LUMINOSITY
        out[0] = cb[0]; out[1] = cb[1]; out[2] = cb[2];
        gr_blend_set_lum(out, gr_blend_lum(cs));
    }
}

static void gr_soft_apply_layer_radii_mask(
    GrSoftBuf          *buf,
    const GrDisplayCmd *lc,
    const GrRadii8     *radii,
    GrMat2D             xform
) {
    if (gr_radii8_max(radii) <= 0.25f) {
        return;
    }
    GrMat2D inv_m;
    if (!gr_mat_invert(xform, &inv_m)) {
        return;
    }
    float inv_sx = (buf->scale_x > 0.0f) ? (1.0f / buf->scale_x) : 1.0f;
    float inv_sy = (buf->scale_y > 0.0f) ? (1.0f / buf->scale_y) : 1.0f;
    float px_sc = gr_minf(buf->scale_x, buf->scale_y);
    for (int py = 0; py < buf->h; py++) {
        float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
        for (int px = 0; px < buf->w; px++) {
            float *p = buf->rgba + ((size_t)py * (size_t)buf->w + (size_t)px) * 4u;
            if (p[3] <= 1e-5f) { continue; }
            float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
            float lx = 0.0f, ly = 0.0f;
            gr_mat_apply(inv_m, wx, wy, &lx, &ly);
            float d = gr_sd_round_box8_local(lx - lc->x, ly - lc->y, lc->w, lc->h, radii);
            float cov = gr_clampf(0.5f - d * px_sc, 0.0f, 1.0f);
            p[0] *= cov;
            p[1] *= cov;
            p[2] *= cov;
            p[3] *= cov;
        }
    }
}

static void gr_soft_composite_blend(
    GrSoftBuf       *dst,
    const GrSoftBuf *src,
    int              blend_mode,
    float            opacity
) {
    size_t npix = (size_t)dst->w * (size_t)dst->h;
    for (size_t pi = 0; pi < npix; pi++) {
        const float *sp = src->rgba + pi * 4u;
        float sa_raw = gr_clampf(sp[3], 0.0f, 1.0f);
        float sa = sa_raw * opacity;
        if (sa <= 1e-5f) { continue; }
        float inv_sa = 1.0f / sa_raw;
        float cs[3] = {
            gr_clampf(sp[0] * inv_sa, 0.0f, 1.0f),
            gr_clampf(sp[1] * inv_sa, 0.0f, 1.0f),
            gr_clampf(sp[2] * inv_sa, 0.0f, 1.0f)
        };
        float *dp = dst->rgba + pi * 4u;
        float ab = gr_clampf(dp[3], 0.0f, 1.0f);
        float ceff[3] = { cs[0], cs[1], cs[2] };
        if (ab > 1e-5f) {
            float inv_ab = 1.0f / ab;
            float cb[3] = {
                gr_clampf(dp[0] * inv_ab, 0.0f, 1.0f),
                gr_clampf(dp[1] * inv_ab, 0.0f, 1.0f),
                gr_clampf(dp[2] * inv_ab, 0.0f, 1.0f)
            };
            float bl[3];
            gr_blend_rgb_w3c(blend_mode, cb, cs, bl);
            float inv_ab_w = 1.0f - ab;
            ceff[0] = inv_ab_w * cs[0] + ab * bl[0];
            ceff[1] = inv_ab_w * cs[1] + ab * bl[1];
            ceff[2] = inv_ab_w * cs[2] + ab * bl[2];
        }
        float inv_s = 1.0f - sa;
        dp[0] = ceff[0] * sa + dp[0] * inv_s;
        dp[1] = ceff[1] * sa + dp[1] * inv_s;
        dp[2] = ceff[2] * sa + dp[2] * inv_s;
        dp[3] = sa + ab * inv_s;
    }
}

// Finds matching CMD_POP_CLIP for clip push at `push_idx` (returns slot->cmd_count if unclosed).
static size_t gr_find_matching_pop_clip(const GrWindowSlot *slot, size_t push_idx) {
    int depth = 1;
    for (size_t i = push_idx + 1u; i < slot->cmd_count; i++) {
        uint32_t k = slot->cmds[i].kind;
        if (k == GR_CMD_PUSH_CLIP || k == GR_CMD_PUSH_CLIP_PATH) {
            depth++;
        } else if (k == GR_CMD_POP_CLIP) {
            depth--;
            if (depth == 0) {
                return i;
            }
        }
    }
    return slot->cmd_count;
}

// Finds matching CMD_MASK_CONTENT_SPLIT at nesting depth 0 within [push_idx + 1, pop_idx).
static size_t gr_find_mask_split(const GrWindowSlot *slot, size_t push_idx, size_t pop_idx) {
    int depth = 0;
    for (size_t i = push_idx + 1u; i < pop_idx; i++) {
        uint32_t k = slot->cmds[i].kind;
        if (k == GR_CMD_PUSH_LAYER) {
            depth++;
        } else if (k == GR_CMD_POP_LAYER) {
            if (depth > 0) { depth--; }
        } else if (k == GR_CMD_MASK_CONTENT_SPLIT && depth == 0) {
            return i;
        }
    }
    return pop_idx;
}

// Finds matching CMD_POP_LAYER for push at `push_idx` (returns slot->cmd_count if unclosed).
static size_t gr_find_matching_pop_layer(const GrWindowSlot *slot, size_t push_idx) {
    int depth = 1;
    for (size_t i = push_idx + 1u; i < slot->cmd_count; i++) {
        uint32_t k = slot->cmds[i].kind;
        if (k == GR_CMD_PUSH_LAYER) {
            depth++;
        } else if (k == GR_CMD_POP_LAYER) {
            depth--;
            if (depth == 0) {
                return i;
            }
        }
    }
    return slot->cmd_count;
}

static void gr_soft_raster_layer_range(
    GrSoftBuf          *dst,
    const GrWindowSlot *slot,
    size_t              start_idx,
    size_t              end_idx,
    GrMat2D             init_xform,
    const GrClipEntry  *init_clips,
    int                 init_clip_depth,
    int                 nesting_depth
) {
    if (nesting_depth >= GR_MAX_LAYER_DEPTH) {
        return;
    }
    GrMat2D xstack[GR_MAX_TRANSFORM_DEPTH];
    int xdepth = 0;
    int xover = 0;
    GrMat2D cur_xform = init_xform;

    GrClipEntry cstack[GR_MAX_CLIP_DEPTH];
    int cdepth = (init_clip_depth > GR_MAX_CLIP_DEPTH) ? GR_MAX_CLIP_DEPTH : init_clip_depth;
    int cover = 0;
    for (int i = 0; i < cdepth; i++) {
        cstack[i] = init_clips[i];
    }

    int backdrop_depth = 0;

    for (size_t i = start_idx; i < end_idx; i++) {
        const GrDisplayCmd *c = &slot->cmds[i];
        if (c->kind == GR_CMD_PUSH_TRANSFORM) {
            if (xdepth < GR_MAX_TRANSFORM_DEPTH) {
                xstack[xdepth++] = cur_xform;
                GrMat2D m = { c->x, c->y, c->w, c->h, c->p0, c->p1 };
                if (gr_mat_is_finite(m)) {
                    GrMat2D next = gr_mat_mul(cur_xform, m);
                    if (gr_mat_is_finite(next)) {
                        cur_xform = next;
                    }
                }
            } else {
                xover++;
            }
        } else if (c->kind == GR_CMD_POP_TRANSFORM) {
            if (xover > 0) {
                xover--;
            } else if (xdepth > 0) {
                cur_xform = xstack[--xdepth];
            }
        } else if (c->kind == GR_CMD_PUSH_CLIP) {
            if (cdepth < GR_MAX_CLIP_DEPTH) {
                GrRadii8 cr;
                size_t off = 0u;
                float cw = (c->w > 0.0f) ? c->w : 0.0f;
                float ch = (c->h > 0.0f) ? c->h : 0.0f;
                if (gr_is_finite(c->x) && gr_is_finite(c->y) && gr_is_finite(c->w) && gr_is_finite(c->h)
                    && gr_extract_radii8(slot, c, cw, ch, &cr, &off))
                {
                    float nx, ny, nw, nh;
                    GrRadii8 nr = gr_radii8_zero();
                    int ok_clip = 1;
                    if (gr_mat_is_axis_aligned(cur_xform)) {
                        ok_clip = gr_mat_transform_rect_aa8(cur_xform, c->x, c->y, cw, ch, &cr, &nx, &ny, &nw, &nh, &nr);
                    } else {
                        float ax0, ay0, ax1, ay1;
                        gr_mat_transform_aabb(cur_xform, c->x, c->y, cw, ch, &ax0, &ay0, &ax1, &ay1);
                        nx = ax0; ny = ay0; nw = ax1 - ax0; nh = ay1 - ay0;
                        ok_clip = gr_is_finite(nx) && gr_is_finite(ny) && gr_is_finite(nw) && gr_is_finite(nh);
                    }
                    if (ok_clip) {
                        memset(&cstack[cdepth], 0, sizeof(cstack[cdepth]));
                        cstack[cdepth].x = nx;
                        cstack[cdepth].y = ny;
                        cstack[cdepth].w = nw;
                        cstack[cdepth].h = nh;
                        cstack[cdepth].radii = nr;
                        cstack[cdepth].has_radius = (gr_radii8_max(&nr) > 0.25f) ? 1 : 0;
                        cdepth++;
                    } else {
                        cover++;
                    }
                } else {
                    cover++;
                }
            } else {
                cover++;
            }
        } else if (c->kind == GR_CMD_PUSH_CLIP_PATH) {
            if (cdepth < GR_MAX_CLIP_DEPTH) {
                GrClipEntry pe;
                if (gr_decode_clip_path(slot, c, cur_xform, &pe)) {
                    cstack[cdepth++] = pe;
                } else {
                    // Fail-closed: push a zero-area clip so malformed clip-paths never leak content.
                    memset(&cstack[cdepth], 0, sizeof(cstack[cdepth]));
                    cdepth++;
                }
            } else {
                cover++;
            }
        } else if (c->kind == GR_CMD_MASK_CONTENT_SPLIT) {
            continue;
        } else if (c->kind == GR_CMD_POP_CLIP) {
            if (cover > 0) {
                cover--;
            } else if (cdepth > init_clip_depth) {
                cdepth--;
            }
        } else if (c->kind == GR_CMD_PUSH_LAYER) {
            uint32_t lmode = (c->flags & GR_DL_FLAG_LAYER_MODE_MASK) >> 8;
            if (lmode == GR_LAYER_MODE_BACKDROP) {
                // Backdrop layer does not isolate children; blend its tint if visible and keep rasterizing.
                float tr, tg, tb, ta;
                unpack_rgba(c->rgba, &tr, &tg, &tb, &ta);
                if (ta > 0.001f && gr_is_finite(c->x) && gr_is_finite(c->y)
                    && gr_is_finite(c->w) && gr_is_finite(c->h) && c->w > 0.0f && c->h > 0.0f)
                {
                    GrRadii8 br;
                    size_t boff = 0u;
                    GrMat2D inv_m;
                    if (gr_extract_layer_radii8(slot, c, c->w, c->h, &br, &boff)
                        && gr_mat_invert(cur_xform, &inv_m))
                    {
                        float ax0, ay0, ax1, ay1;
                        gr_mat_transform_aabb(cur_xform, c->x, c->y, c->w, c->h, &ax0, &ay0, &ax1, &ay1);
                        int px0, py0, px1, py1;
                        gr_soft_bbox_pixels(dst, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
                        float inv_sx = (dst->scale_x > 0.0f) ? (1.0f / dst->scale_x) : 1.0f;
                        float inv_sy = (dst->scale_y > 0.0f) ? (1.0f / dst->scale_y) : 1.0f;
                        float px_sc = gr_minf(dst->scale_x, dst->scale_y);
                        for (int py = py0; py < py1; py++) {
                            float wy = dst->origin_y + ((float)py + 0.5f) * inv_sy;
                            for (int px = px0; px < px1; px++) {
                                float wx = dst->origin_x + ((float)px + 0.5f) * inv_sx;
                                float ccov = gr_soft_clip_cov(slot, wx, wy, inv_sx, inv_sy, cstack, cdepth);
                                if (ccov <= 0.0f) { continue; }
                                float lx, ly;
                                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                                float d = gr_sd_round_box8_local(lx - c->x, ly - c->y, c->w, c->h, &br);
                                float cov = gr_clampf(0.5f - d * px_sc, 0.0f, 1.0f);
                                if (cov > 0.0f) {
                                    gr_soft_blend_over(dst, px, py, tr, tg, tb, ta * cov * ccov);
                                }
                            }
                        }
                    }
                }
                backdrop_depth++;
                continue;
            }
            size_t pop_i = gr_find_matching_pop_layer(slot, i);
            float op = gr_is_finite(c->p0) ? gr_clampf(c->p0, 0.0f, 1.0f) : 1.0f;
            size_t sub_end = (pop_i < end_idx) ? pop_i : end_idx;
            if (lmode == GR_LAYER_MODE_ALPHA_MASK) {
                size_t split_i = gr_find_mask_split(slot, i, sub_end);
                GrRadii8 sub_r;
                size_t sub_off = 0u;
                if (op > 0.001f && split_i < sub_end && split_i > i + 1u && sub_end > split_i + 1u
                    && gr_is_finite(c->x) && gr_is_finite(c->y) && gr_is_finite(c->w) && gr_is_finite(c->h)
                    && c->w > 0.0f && c->h > 0.0f
                    && gr_extract_layer_radii8(slot, c, c->w, c->h, &sub_r, &sub_off))
                {
                    size_t nfloats = (size_t)dst->w * (size_t)dst->h * 4u;
                    float *src_rgba = (float *)calloc(nfloats, sizeof(float));
                    float *msk_rgba = (float *)calloc(nfloats, sizeof(float));
                    if (src_rgba && msk_rgba) {
                        GrSoftBuf sbuf = *dst;
                        sbuf.rgba = src_rgba;
                        GrSoftBuf mbuf = *dst;
                        mbuf.rgba = msk_rgba;
                        gr_soft_raster_layer_range(
                            &sbuf, slot, i + 1u, split_i, cur_xform, cstack, cdepth, nesting_depth + 1
                        );
                        gr_soft_raster_layer_range(
                            &mbuf, slot, split_i + 1u, sub_end, cur_xform, cstack, cdepth, nesting_depth + 1
                        );
                        gr_soft_apply_layer_radii_mask(&sbuf, c, &sub_r, cur_xform);
                        size_t npix = (size_t)dst->w * (size_t)dst->h;
                        for (size_t pi = 0; pi < npix; pi++) {
                            float ma = gr_clampf(msk_rgba[pi * 4u + 3u], 0.0f, 1.0f) * op;
                            if (ma <= 1e-5f) { continue; }
                            const float *sp = src_rgba + pi * 4u;
                            float sa = sp[3] * ma;
                            if (sa <= 1e-5f) { continue; }
                            float *dp = dst->rgba + pi * 4u;
                            float inv_a = 1.0f - sa;
                            dp[0] = sp[0] * ma + dp[0] * inv_a;
                            dp[1] = sp[1] * ma + dp[1] * inv_a;
                            dp[2] = sp[2] * ma + dp[2] * inv_a;
                            dp[3] = sa + dp[3] * inv_a;
                        }
                    }
                    free(src_rgba);
                    free(msk_rgba);
                }
            } else if (lmode == GR_LAYER_MODE_BLEND) {
                int bm = GR_BLEND_NORMAL;
                GrRadii8 sub_r;
                size_t sub_off = 0u;
                if (op > 0.001f && sub_end > i + 1u
                    && gr_is_finite(c->x) && gr_is_finite(c->y) && gr_is_finite(c->w) && gr_is_finite(c->h)
                    && c->w > 0.0f && c->h > 0.0f
                    && gr_decode_blend_mode(c->p1, &bm)
                    && gr_extract_layer_radii8(slot, c, c->w, c->h, &sub_r, &sub_off))
                {
                    size_t nfloats = (size_t)dst->w * (size_t)dst->h * 4u;
                    float *sub_rgba = (float *)calloc(nfloats, sizeof(float));
                    if (sub_rgba) {
                        GrSoftBuf sub = *dst;
                        sub.rgba = sub_rgba;
                        gr_soft_raster_layer_range(
                            &sub, slot, i + 1u, sub_end, cur_xform, cstack, cdepth, nesting_depth + 1
                        );
                        gr_soft_apply_layer_radii_mask(&sub, c, &sub_r, cur_xform);
                        gr_soft_composite_blend(dst, &sub, bm, op);
                        free(sub_rgba);
                    }
                }
            } else if (op > 0.001f && pop_i > i + 1u) {
                size_t nfloats = (size_t)dst->w * (size_t)dst->h * 4u;
                float *sub_rgba = (float *)calloc(nfloats, sizeof(float));
                if (sub_rgba) {
                    GrSoftBuf sub = *dst;
                    sub.rgba = sub_rgba;
                    gr_soft_raster_layer_range(
                        &sub, slot, i + 1u, sub_end, cur_xform, cstack, cdepth, nesting_depth + 1
                    );
                    if (lmode == GR_LAYER_MODE_BLUR && gr_is_finite(c->p1) && c->p1 > 0.5f) {
                        gr_soft_apply_box_blur(&sub, gr_minf(c->p1, 64.0f));
                    } else if (lmode == GR_LAYER_MODE_COLOR_MATRIX || lmode == GR_LAYER_MODE_FILTER_CHAIN) {
                        GrRadii8 sub_r;
                        size_t sub_off = 0u;
                        const uint8_t *ss = NULL;
                        size_t slen = 0u;
                        if (gr_extract_layer_radii8(slot, c, c->w, c->h, &sub_r, &sub_off)
                            && gr_sideband_slice(slot, c, &ss, &slen))
                        {
                            if (lmode == GR_LAYER_MODE_COLOR_MATRIX && slen >= sub_off + 80u) {
                                float mat[20];
                                int ok = 1;
                                for (int k = 0; k < 20; k++) {
                                    mat[k] = gr_read_f32_le(ss + sub_off + (size_t)k * 4u);
                                    if (!gr_is_finite(mat[k])) { ok = 0; break; }
                                }
                                if (ok) { gr_soft_apply_color_matrix(&sub, mat); }
                            } else if (lmode == GR_LAYER_MODE_FILTER_CHAIN && slen > sub_off) {
                                gr_soft_apply_filter_chain(&sub, ss + sub_off, slen - sub_off);
                            }
                        }
                    }
                    size_t npix = (size_t)dst->w * (size_t)dst->h;
                    for (size_t pi = 0; pi < npix; pi++) {
                        float *sp = sub_rgba + pi * 4u;
                        float sa = sp[3] * op;
                        if (sa <= 1e-5f) { continue; }
                        float *dp = dst->rgba + pi * 4u;
                        float inv_a = 1.0f - sa;
                        dp[0] = sp[0] * op + dp[0] * inv_a;
                        dp[1] = sp[1] * op + dp[1] * inv_a;
                        dp[2] = sp[2] * op + dp[2] * inv_a;
                        dp[3] = sa + dp[3] * inv_a;
                    }
                    free(sub_rgba);
                }
            }
            i = sub_end;
        } else if (c->kind == GR_CMD_POP_LAYER) {
            if (backdrop_depth > 0) {
                backdrop_depth--;
                continue;
            }
            break;
        } else {
            gr_soft_raster_cmd(dst, slot, c, cur_xform, cstack, cdepth);
        }
    }
}

static int execute_backdrop_layer(
    GrRPainter         *painter,
    const GrWindowSlot *slot,
    size_t              push_idx,
    const GrDisplayCmd *lc,
    const GrRadii8     *radii,
    size_t              r_off,
    GrMat2D             xform,
    const GrClipEntry  *clips,
    int                 clip_depth
) {
    float opacity = gr_clampf(lc->p0, 0.0f, 1.0f);
    if (opacity <= 0.001f) {
        return 1;
    }
    GrMat2D inv_m;
    if (!gr_mat_invert(xform, &inv_m)) {
        return 0;
    }
    float ax0, ay0, ax1, ay1;
    gr_mat_transform_aabb(xform, lc->x, lc->y, lc->w, lc->h, &ax0, &ay0, &ax1, &ay1);
    float vx0 = ax0, vy0 = ay0, vx1 = ax1, vy1 = ay1;
    if (slot->last_canvas_w > 0.0f && slot->last_canvas_h > 0.0f) {
        vx0 = gr_maxf(vx0, 0.0f);
        vy0 = gr_maxf(vy0, 0.0f);
        vx1 = gr_minf(vx1, slot->last_canvas_w);
        vy1 = gr_minf(vy1, slot->last_canvas_h);
    }
    float vw = vx1 - vx0;
    float vh = vy1 - vy0;
    if (!gr_is_finite(vx0) || !gr_is_finite(vy0) || !gr_is_finite(vw) || !gr_is_finite(vh)
        || vw <= 0.0f || vh <= 0.0f)
    {
        return (ax1 > ax0 && ay1 > ay0) ? 1 : 0;
    }

    const uint8_t *sb = NULL;
    size_t sb_len = 0u;
    const uint8_t *fc_ptr = NULL;
    size_t fc_len = 0u;
    if (gr_sideband_slice(slot, lc, &sb, &sb_len) && sb_len > r_off) {
        fc_ptr = sb + r_off;
        fc_len = sb_len - r_off;
    }
    float direct_blur = (lc->p1 > 0.5f) ? gr_minf(lc->p1, 64.0f) : 0.0f;

    float dpi_scale = gr_slot_dpi_scale(slot);
    uint64_t key = gr_hash_cmd_range(slot, 0u, push_idx, xform, clips, clip_depth);
    key = gr_fnv1a_u32(key, slot->clear_rgba);
    key = gr_hash_layer_viewport(key, vx0, vy0, vw, vh, dpi_scale);
    key = gr_fnv1a_bytes(key, lc, sizeof(*lc));
    if (sb && sb_len > 0u) {
        key = gr_fnv1a_bytes(key, sb, sb_len);
    }
    key = gr_fnv1a_i32(key, 0x424B4451);

    GrRid tex = gr_layer_cache_find(key);
    if (!rid_valid(tex)) {
        int crop_w = 2, crop_h = 2;
        gr_calc_layer_dims(vw, vh, dpi_scale, &crop_w, &crop_h);
        float scale_x = (float)crop_w / vw;
        float scale_y = (float)crop_h / vh;
        if (!gr_is_finite(scale_x) || !gr_is_finite(scale_y) || scale_x <= 0.0f || scale_y <= 0.0f) {
            return 0;
        }

        size_t crop_npix = (size_t)crop_w * (size_t)crop_h;
        float *fbuf = (float *)malloc(crop_npix * 4u * sizeof(float));
        if (!fbuf) {
            return 0;
        }
        float cr, cg, cb, ca;
        unpack_rgba(slot->clear_rgba, &cr, &cg, &cb, &ca);
        float pcr = cr * ca, pcg = cg * ca, pcb = cb * ca;
        for (size_t pi = 0; pi < crop_npix; pi++) {
            float *p = fbuf + pi * 4u;
            p[0] = pcr; p[1] = pcg; p[2] = pcb; p[3] = ca;
        }

        // Rasterize strictly inside the backdrop crop rectangle so edge-clamped
        // box blur never pulls external dark/clear pixels inward (zero edge halo).
        GrSoftBuf sbuf;
        sbuf.rgba = fbuf;
        sbuf.w = crop_w;
        sbuf.h = crop_h;
        sbuf.origin_x = vx0;
        sbuf.origin_y = vy0;
        sbuf.scale_x = scale_x;
        sbuf.scale_y = scale_y;

        if (push_idx > 0u) {
            gr_soft_raster_layer_range(
                &sbuf, slot, 0u, push_idx, gr_mat_identity(), NULL, 0, 0
            );
        }
        if (direct_blur > 0.5f) {
            gr_soft_apply_box_blur(&sbuf, direct_blur);
        }
        if (fc_ptr && fc_len > 0u) {
            gr_soft_apply_filter_chain(&sbuf, fc_ptr, fc_len);
        }

        float tr, tg, tb, ta;
        unpack_rgba(lc->rgba, &tr, &tg, &tb, &ta);
        float inv_ta = 1.0f - ta;
        float ptr = tr * ta, ptg = tg * ta, ptb = tb * ta;
        float inv_sx = 1.0f / scale_x;
        float inv_sy = 1.0f / scale_y;
        float px_scale = gr_minf(scale_x, scale_y);

        for (int cy = 0; cy < crop_h; cy++) {
            float wy = sbuf.origin_y + ((float)cy + 0.5f) * inv_sy;
            for (int cx = 0; cx < crop_w; cx++) {
                float wx = sbuf.origin_x + ((float)cx + 0.5f) * inv_sx;
                float *dp = fbuf + ((size_t)cy * (size_t)crop_w + (size_t)cx) * 4u;
                float ccov = gr_soft_clip_cov(slot, wx, wy, inv_sx, inv_sy, clips, clip_depth);
                if (ccov <= 0.0f) {
                    dp[0] = dp[1] = dp[2] = dp[3] = 0.0f;
                    continue;
                }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                float d = gr_sd_round_box8_local(lx - lc->x, ly - lc->y, lc->w, lc->h, radii);
                float mcov = gr_clampf(0.5f - d * px_scale, 0.0f, 1.0f) * ccov;
                if (mcov <= 0.0f) {
                    dp[0] = dp[1] = dp[2] = dp[3] = 0.0f;
                    continue;
                }
                dp[0] = (ptr + dp[0] * inv_ta) * mcov;
                dp[1] = (ptg + dp[1] * inv_ta) * mcov;
                dp[2] = (ptb + dp[2] * inv_ta) * mcov;
                dp[3] = (ta  + dp[3] * inv_ta) * mcov;
            }
        }
        tex = gr_soft_upload_cached(&sbuf, key);
        free(fbuf);
    }

    if (!rid_valid(tex)) {
        return 0;
    }
    g_gfx.api.Rdraw_image(painter, tex, vx0, vy0, vw, vh, 1.0f, 1.0f, 1.0f, opacity);
    return 1;
}

static int gr_intersect_visible_bounds(
    const GrWindowSlot *slot,
    const GrClipEntry  *clips,
    int                 clip_depth,
    float               ax0,
    float               ay0,
    float               ax1,
    float               ay1,
    float              *out_x,
    float              *out_y,
    float              *out_w,
    float              *out_h
) {
    float vx0 = ax0, vy0 = ay0, vx1 = ax1, vy1 = ay1;
    for (int i = 0; i < clip_depth; i++) {
        vx0 = gr_maxf(vx0, clips[i].x);
        vy0 = gr_maxf(vy0, clips[i].y);
        vx1 = gr_minf(vx1, clips[i].x + clips[i].w);
        vy1 = gr_minf(vy1, clips[i].y + clips[i].h);
    }
    if (slot->last_canvas_w > 0.0f && slot->last_canvas_h > 0.0f) {
        vx0 = gr_maxf(vx0, 0.0f);
        vy0 = gr_maxf(vy0, 0.0f);
        vx1 = gr_minf(vx1, slot->last_canvas_w);
        vy1 = gr_minf(vy1, slot->last_canvas_h);
    }
    float vw = vx1 - vx0;
    float vh = vy1 - vy0;
    if (!gr_is_finite(vx0) || !gr_is_finite(vy0) || !gr_is_finite(vw) || !gr_is_finite(vh)
        || vw <= 0.0f || vh <= 0.0f)
    {
        return 0;
    }
    *out_x = vx0;
    *out_y = vy0;
    *out_w = vw;
    *out_h = vh;
    return 1;
}

static void execute_blend_layer(
    GrRPainter         *painter,
    const GrWindowSlot *slot,
    size_t              push_idx,
    size_t              pop_idx,
    const GrDisplayCmd *lc,
    const GrRadii8     *radii,
    GrMat2D             xform,
    const GrClipEntry  *clips,
    int                 clip_depth
) {
    float opacity = gr_clampf(lc->p0, 0.0f, 1.0f);
    int blend_mode = GR_BLEND_NORMAL;
    if (opacity <= 0.001f || pop_idx <= push_idx + 1u || !gr_decode_blend_mode(lc->p1, &blend_mode)) {
        return;
    }
    float ax0, ay0, ax1, ay1;
    gr_mat_transform_aabb(xform, lc->x, lc->y, lc->w, lc->h, &ax0, &ay0, &ax1, &ay1);
    float vx0 = 0.0f, vy0 = 0.0f, vw = 0.0f, vh = 0.0f;
    if (!gr_intersect_visible_bounds(slot, clips, clip_depth, ax0, ay0, ax1, ay1, &vx0, &vy0, &vw, &vh)) {
        return;
    }

    float dpi_scale = gr_slot_dpi_scale(slot);
    uint64_t key = gr_hash_cmd_range(slot, 0u, pop_idx, xform, clips, clip_depth);
    key = gr_fnv1a_u32(key, slot->clear_rgba);
    key = gr_hash_layer_viewport(key, vx0, vy0, vw, vh, dpi_scale);
    key = gr_fnv1a_i32(key, 0x424C4E44);

    GrRid tex = gr_layer_cache_find(key);
    if (!rid_valid(tex)) {
        int out_w = 2, out_h = 2;
        gr_calc_layer_dims(vw, vh, dpi_scale, &out_w, &out_h);
        size_t npix = (size_t)out_w * (size_t)out_h;
        float *bg_rgba = (float *)malloc(npix * 4u * sizeof(float));
        float *src_rgba = (float *)calloc(npix * 4u, sizeof(float));
        if (bg_rgba && src_rgba) {
            float cr, cg, cb, ca;
            unpack_rgba(slot->clear_rgba, &cr, &cg, &cb, &ca);
            float pcr = cr * ca, pcg = cg * ca, pcb = cb * ca;
            for (size_t pi = 0; pi < npix; pi++) {
                float *p = bg_rgba + pi * 4u;
                p[0] = pcr; p[1] = pcg; p[2] = pcb; p[3] = ca;
            }
            GrSoftBuf bbuf;
            bbuf.rgba = bg_rgba;
            bbuf.w = out_w;
            bbuf.h = out_h;
            bbuf.origin_x = vx0;
            bbuf.origin_y = vy0;
            bbuf.scale_x = (float)out_w / vw;
            bbuf.scale_y = (float)out_h / vh;

            GrSoftBuf sbuf = bbuf;
            sbuf.rgba = src_rgba;

            if (push_idx > 0u) {
                gr_soft_raster_layer_range(
                    &bbuf, slot, 0u, push_idx, gr_mat_identity(), NULL, 0, 0
                );
            }
            gr_soft_raster_layer_range(
                &sbuf, slot, push_idx + 1u, pop_idx, xform, clips, clip_depth, 0
            );
            gr_soft_apply_layer_radii_mask(&sbuf, lc, radii, xform);

            // Rewrite src_rgba in-place as premultiplied (C_eff * sa, sa) so hardware
            // SRC_OVER over the framebuffer produces the exact W3C §5.1 blend result
            // without touching pixels outside the source coverage.
            for (size_t pi = 0; pi < npix; pi++) {
                float *sp = src_rgba + pi * 4u;
                float sa_raw = gr_clampf(sp[3], 0.0f, 1.0f);
                float sa = sa_raw * opacity;
                if (sa <= 1e-5f) {
                    sp[0] = sp[1] = sp[2] = sp[3] = 0.0f;
                    continue;
                }
                float inv_sa = 1.0f / sa_raw;
                float cs[3] = {
                    gr_clampf(sp[0] * inv_sa, 0.0f, 1.0f),
                    gr_clampf(sp[1] * inv_sa, 0.0f, 1.0f),
                    gr_clampf(sp[2] * inv_sa, 0.0f, 1.0f)
                };
                const float *bp = bg_rgba + pi * 4u;
                float ab = gr_clampf(bp[3], 0.0f, 1.0f);
                float ceff[3] = { cs[0], cs[1], cs[2] };
                if (ab > 1e-5f) {
                    float inv_ab = 1.0f / ab;
                    float cb_v[3] = {
                        gr_clampf(bp[0] * inv_ab, 0.0f, 1.0f),
                        gr_clampf(bp[1] * inv_ab, 0.0f, 1.0f),
                        gr_clampf(bp[2] * inv_ab, 0.0f, 1.0f)
                    };
                    float bl[3];
                    gr_blend_rgb_w3c(blend_mode, cb_v, cs, bl);
                    float inv_ab_w = 1.0f - ab;
                    ceff[0] = inv_ab_w * cs[0] + ab * bl[0];
                    ceff[1] = inv_ab_w * cs[1] + ab * bl[1];
                    ceff[2] = inv_ab_w * cs[2] + ab * bl[2];
                }
                sp[0] = ceff[0] * sa;
                sp[1] = ceff[1] * sa;
                sp[2] = ceff[2] * sa;
                sp[3] = sa;
            }
            tex = gr_soft_upload_cached(&sbuf, key);
        }
        free(bg_rgba);
        free(src_rgba);
    }

    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, vx0, vy0, vw, vh, 1.0f, 1.0f, 1.0f, 1.0f);
    }
}

static void execute_alpha_mask_layer(
    GrRPainter         *painter,
    const GrWindowSlot *slot,
    size_t              push_idx,
    size_t              pop_idx,
    const GrDisplayCmd *lc,
    const GrRadii8     *radii,
    GrMat2D             xform,
    const GrClipEntry  *clips,
    int                 clip_depth
) {
    float opacity = gr_clampf(lc->p0, 0.0f, 1.0f);
    size_t split_idx = gr_find_mask_split(slot, push_idx, pop_idx);
    if (opacity <= 0.001f || split_idx >= pop_idx || split_idx <= push_idx + 1u || pop_idx <= split_idx + 1u) {
        return;
    }
    float ax0, ay0, ax1, ay1;
    gr_mat_transform_aabb(xform, lc->x, lc->y, lc->w, lc->h, &ax0, &ay0, &ax1, &ay1);
    float vx0 = 0.0f, vy0 = 0.0f, vw = 0.0f, vh = 0.0f;
    if (!gr_intersect_visible_bounds(slot, clips, clip_depth, ax0, ay0, ax1, ay1, &vx0, &vy0, &vw, &vh)) {
        return;
    }

    float dpi_scale = gr_slot_dpi_scale(slot);
    uint64_t key = gr_hash_cmd_range(slot, push_idx, pop_idx, xform, clips, clip_depth);
    key = gr_hash_layer_viewport(key, vx0, vy0, vw, vh, dpi_scale);
    key = gr_fnv1a_i32(key, 0x414D534B);

    GrRid tex = gr_layer_cache_find(key);
    if (!rid_valid(tex)) {
        int out_w = 2, out_h = 2;
        gr_calc_layer_dims(vw, vh, dpi_scale, &out_w, &out_h);
        size_t npix = (size_t)out_w * (size_t)out_h;
        float *src_rgba = (float *)calloc(npix * 4u, sizeof(float));
        float *msk_rgba = (float *)calloc(npix * 4u, sizeof(float));
        if (src_rgba && msk_rgba) {
            GrSoftBuf sbuf;
            sbuf.rgba = src_rgba;
            sbuf.w = out_w;
            sbuf.h = out_h;
            sbuf.origin_x = vx0;
            sbuf.origin_y = vy0;
            sbuf.scale_x = (float)out_w / vw;
            sbuf.scale_y = (float)out_h / vh;

            GrSoftBuf mbuf = sbuf;
            mbuf.rgba = msk_rgba;

            gr_soft_raster_layer_range(
                &sbuf, slot, push_idx + 1u, split_idx, xform, clips, clip_depth, 0
            );
            gr_soft_raster_layer_range(
                &mbuf, slot, split_idx + 1u, pop_idx, xform, clips, clip_depth, 0
            );
            gr_soft_apply_layer_radii_mask(&sbuf, lc, radii, xform);

            for (size_t pi = 0; pi < npix; pi++) {
                float ma = gr_clampf(msk_rgba[pi * 4u + 3u], 0.0f, 1.0f);
                float *sp = src_rgba + pi * 4u;
                sp[0] *= ma;
                sp[1] *= ma;
                sp[2] *= ma;
                sp[3] *= ma;
            }
            tex = gr_soft_upload_cached(&sbuf, key);
        }
        free(src_rgba);
        free(msk_rgba);
    }

    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, vx0, vy0, vw, vh, 1.0f, 1.0f, 1.0f, opacity);
    }
}

static size_t execute_clip_path_block(
    GrRPainter         *painter,
    const GrWindowSlot *slot,
    size_t              push_idx,
    GrMat2D             xform,
    const GrClipEntry  *clips,
    int                 clip_depth
) {
    size_t pop_idx = gr_find_matching_pop_clip(slot, push_idx);
    size_t ret_idx = (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    if (pop_idx <= push_idx + 1u || clip_depth >= GR_MAX_CLIP_DEPTH) {
        return ret_idx;
    }
    GrClipEntry entry;
    if (!gr_decode_clip_path(slot, &slot->cmds[push_idx], xform, &entry)) {
        return ret_idx;
    }
    if (entry.w <= 0.0f || entry.h <= 0.0f) {
        return ret_idx;
    }
    float vx0 = 0.0f, vy0 = 0.0f, vw = 0.0f, vh = 0.0f;
    if (!gr_intersect_visible_bounds(
        slot, clips, clip_depth,
        entry.x - 1.0f, entry.y - 1.0f,
        entry.x + entry.w + 1.0f, entry.y + entry.h + 1.0f,
        &vx0, &vy0, &vw, &vh
    )) {
        return ret_idx;
    }

    GrClipEntry sub_clips[GR_MAX_CLIP_DEPTH];
    for (int k = 0; k < clip_depth; k++) {
        sub_clips[k] = clips[k];
    }
    sub_clips[clip_depth] = entry;
    int sub_clip_depth = clip_depth + 1;

    float dpi_scale = gr_slot_dpi_scale(slot);
    uint64_t key = gr_hash_cmd_range(slot, push_idx, pop_idx, xform, sub_clips, sub_clip_depth);
    key = gr_hash_layer_viewport(key, vx0, vy0, vw, vh, dpi_scale);
    key = gr_fnv1a_i32(key, 0x434C5050);

    GrRid tex = gr_layer_cache_find(key);
    if (!rid_valid(tex)) {
        int out_w = 2, out_h = 2;
        gr_calc_layer_dims(vw, vh, dpi_scale, &out_w, &out_h);
        float *fbuf = (float *)calloc((size_t)out_w * (size_t)out_h * 4u, sizeof(float));
        if (fbuf) {
            GrSoftBuf sb;
            sb.rgba = fbuf;
            sb.w = out_w;
            sb.h = out_h;
            sb.origin_x = vx0;
            sb.origin_y = vy0;
            sb.scale_x = (float)out_w / vw;
            sb.scale_y = (float)out_h / vh;

            gr_soft_raster_layer_range(
                &sb, slot, push_idx + 1u, pop_idx, xform, sub_clips, sub_clip_depth, 0
            );
            tex = gr_soft_upload_cached(&sb, key);
            free(fbuf);
        }
    }

    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, vx0, vy0, vw, vh, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    return ret_idx;
}

static size_t execute_layer_block(
    GrRPainter         *painter,
    const GrWindowSlot *slot,
    size_t              push_idx,
    GrMat2D             xform,
    const GrClipEntry  *clips,
    int                 clip_depth
) {
    const GrDisplayCmd *lc = &slot->cmds[push_idx];
    size_t pop_idx = gr_find_matching_pop_layer(slot, push_idx);
    uint32_t lmode = (lc->flags & GR_DL_FLAG_LAYER_MODE_MASK) >> 8;

    if (!gr_is_finite(lc->x) || !gr_is_finite(lc->y) || !gr_is_finite(lc->w) || !gr_is_finite(lc->h)
        || !gr_is_finite(lc->p0) || !gr_is_finite(lc->p1) || lc->w <= 0.0f || lc->h <= 0.0f)
    {
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    GrRadii8 radii;
    size_t r_off = 0u;
    if (!gr_extract_layer_radii8(slot, lc, lc->w, lc->h, &radii, &r_off)) {
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    if (lmode == GR_LAYER_MODE_BACKDROP) {
        if (!execute_backdrop_layer(painter, slot, push_idx, lc, &radii, r_off, xform, clips, clip_depth)) {
            float r, g, b, a;
            unpack_rgba(lc->rgba, &r, &g, &b, &a);
            float nx, ny, nw, nh;
            GrRadii8 nr;
            if (gr_mat_is_axis_aligned(xform)) {
                if (gr_mat_transform_rect_aa8(xform, lc->x, lc->y, lc->w, lc->h, &radii, &nx, &ny, &nw, &nh, &nr)) {
                    draw_glass8_raw(painter, nx, ny, nw, nh, &nr, r, g, b, a);
                }
            } else {
                float ax0, ay0, ax1, ay1;
                gr_mat_transform_aabb(xform, lc->x, lc->y, lc->w, lc->h, &ax0, &ay0, &ax1, &ay1);
                if (gr_is_finite(ax0) && gr_is_finite(ay0) && gr_is_finite(ax1) && gr_is_finite(ay1)
                    && gr_is_finite(ax1 - ax0) && gr_is_finite(ay1 - ay0))
                {
                    g_gfx.api.Rdraw_glass(painter, ax0, ay0, ax1 - ax0, ay1 - ay0, 0.0f, r, g, b, a);
                }
            }
        }
        return push_idx; // Let children draw normally over the backdrop until POP_LAYER.
    }

    if (lmode == GR_LAYER_MODE_BLEND) {
        execute_blend_layer(painter, slot, push_idx, pop_idx, lc, &radii, xform, clips, clip_depth);
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    if (lmode == GR_LAYER_MODE_ALPHA_MASK) {
        execute_alpha_mask_layer(painter, slot, push_idx, pop_idx, lc, &radii, xform, clips, clip_depth);
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    float opacity = gr_clampf(lc->p0, 0.0f, 1.0f);
    if (opacity <= 0.001f || pop_idx <= push_idx + 1u) {
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    if (lmode == GR_LAYER_MODE_OPACITY && opacity >= 0.999f) {
        int has_blend = 0;
        for (size_t j = push_idx + 1u; j < pop_idx; j++) {
            if (slot->cmds[j].kind == GR_CMD_PUSH_LAYER) {
                uint32_t sub_mode = (slot->cmds[j].flags & GR_DL_FLAG_LAYER_MODE_MASK) >> 8;
                if (sub_mode == GR_LAYER_MODE_BLEND) {
                    has_blend = 1;
                    break;
                }
            }
        }
        if (!has_blend) {
            return push_idx; // Execute child commands directly on painter without offscreen buffer.
        }
    }

    float pad_l = 0.0f, pad_t = 0.0f, pad_r = 0.0f, pad_b = 0.0f;
    if (lmode == GR_LAYER_MODE_BLUR && lc->p1 > 0.5f) {
        float bp = gr_minf(lc->p1 * 1.5f + 2.0f, 64.0f);
        pad_l = pad_t = pad_r = pad_b = bp;
    } else if (lmode == GR_LAYER_MODE_FILTER_CHAIN) {
        const uint8_t *fs = NULL;
        size_t flen = 0u;
        if (gr_sideband_slice(slot, lc, &fs, &flen) && flen > r_off) {
            gr_filter_chain_pad(fs + r_off, flen - r_off, &pad_l, &pad_t, &pad_r, &pad_b);
        }
    }
    float ax0, ay0, ax1, ay1;
    gr_mat_transform_aabb(
        xform,
        lc->x - pad_l, lc->y - pad_t,
        lc->w + pad_l + pad_r, lc->h + pad_t + pad_b,
        &ax0, &ay0, &ax1, &ay1
    );
    float vx0 = 0.0f, vy0 = 0.0f, vw = 0.0f, vh = 0.0f;
    if (!gr_intersect_visible_bounds(slot, clips, clip_depth, ax0, ay0, ax1, ay1, &vx0, &vy0, &vw, &vh)) {
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    float dpi_scale = gr_slot_dpi_scale(slot);
    uint64_t key = gr_hash_cmd_range(slot, push_idx, pop_idx, xform, clips, clip_depth);
    key = gr_hash_layer_viewport(key, vx0, vy0, vw, vh, dpi_scale);
    key = gr_fnv1a_i32(key, 0x4C415952);
    GrRid tex = gr_layer_cache_find(key);
    if (!rid_valid(tex)) {
        int out_w = 2, out_h = 2;
        gr_calc_layer_dims(vw, vh, dpi_scale, &out_w, &out_h);

        float *fbuf = (float *)calloc((size_t)out_w * (size_t)out_h * 4u, sizeof(float));
        if (fbuf) {
            GrSoftBuf sb;
            sb.rgba = fbuf;
            sb.w = out_w;
            sb.h = out_h;
            sb.origin_x = vx0;
            sb.origin_y = vy0;
            sb.scale_x = (float)out_w / vw;
            sb.scale_y = (float)out_h / vh;

            gr_soft_raster_layer_range(&sb, slot, push_idx + 1u, pop_idx, xform, clips, clip_depth, 0);
            if (lmode == GR_LAYER_MODE_BLUR && lc->p1 > 0.5f) {
                gr_soft_apply_box_blur(&sb, gr_minf(lc->p1, 64.0f));
            } else if (lmode == GR_LAYER_MODE_COLOR_MATRIX) {
                const uint8_t *ms = NULL;
                size_t mlen = 0u;
                if (gr_sideband_slice(slot, lc, &ms, &mlen) && mlen >= r_off + 80u) {
                    float mat[20];
                    int ok = 1;
                    for (int k = 0; k < 20; k++) {
                        mat[k] = gr_read_f32_le(ms + r_off + (size_t)k * 4u);
                        if (!gr_is_finite(mat[k])) { ok = 0; break; }
                    }
                    if (ok) {
                        gr_soft_apply_color_matrix(&sb, mat);
                    }
                }
            } else if (lmode == GR_LAYER_MODE_FILTER_CHAIN) {
                const uint8_t *fs = NULL;
                size_t flen = 0u;
                if (gr_sideband_slice(slot, lc, &fs, &flen) && flen > r_off) {
                    gr_soft_apply_filter_chain(&sb, fs + r_off, flen - r_off);
                }
            }
            tex = gr_soft_upload_cached(&sb, key);
            free(fbuf);
        }
    }

    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, vx0, vy0, vw, vh, 1.0f, 1.0f, 1.0f, opacity);
    }

    // Replay any raw CMD_TEXT inside the layer at effective opacity, preserving nested transforms/clips/layers.
    char text_stack[1024];
    GrMat2D tx_stack[GR_MAX_TRANSFORM_DEPTH];
    int tx_depth = 0;
    int tx_over = 0;
    GrMat2D tx_cur = xform;
    int tc_depth = 0;
    int tc_over = 0;
    float op_stack[GR_MAX_LAYER_DEPTH];
    int op_depth = 0;
    int op_over = 0;
    float cur_op = opacity;
    for (size_t i = push_idx + 1u; i < pop_idx; i++) {
        const GrDisplayCmd *tc = &slot->cmds[i];
        if (tc->kind == GR_CMD_PUSH_LAYER) {
            if (op_depth < GR_MAX_LAYER_DEPTH) {
                op_stack[op_depth++] = cur_op;
                uint32_t sub_mode = (tc->flags & GR_DL_FLAG_LAYER_MODE_MASK) >> 8;
                if (sub_mode != GR_LAYER_MODE_BACKDROP) {
                    float sub_op = gr_is_finite(tc->p0) ? gr_clampf(tc->p0, 0.0f, 1.0f) : 1.0f;
                    cur_op *= sub_op;
                }
            } else {
                op_over++;
            }
            continue;
        }
        if (tc->kind == GR_CMD_POP_LAYER) {
            if (op_over > 0) { op_over--; }
            else if (op_depth > 0) { cur_op = op_stack[--op_depth]; }
            continue;
        }
        if (tc->kind == GR_CMD_PUSH_TRANSFORM) {
            if (tx_depth < GR_MAX_TRANSFORM_DEPTH) {
                tx_stack[tx_depth++] = tx_cur;
                GrMat2D m = { tc->x, tc->y, tc->w, tc->h, tc->p0, tc->p1 };
                if (gr_mat_is_finite(m)) {
                    GrMat2D next = gr_mat_mul(tx_cur, m);
                    if (gr_mat_is_finite(next)) { tx_cur = next; }
                }
            } else {
                tx_over++;
            }
            continue;
        }
        if (tc->kind == GR_CMD_POP_TRANSFORM) {
            if (tx_over > 0) { tx_over--; }
            else if (tx_depth > 0) { tx_cur = tx_stack[--tx_depth]; }
            continue;
        }
        if (tc->kind == GR_CMD_PUSH_CLIP || tc->kind == GR_CMD_PUSH_CLIP_PATH) {
            if (tc_depth < GR_MAX_CLIP_DEPTH
                && gr_is_finite(tc->x) && gr_is_finite(tc->y)
                && gr_is_finite(tc->w) && gr_is_finite(tc->h))
            {
                float cax0, cay0, cax1, cay1;
                float cw = (tc->w > 0.0f) ? tc->w : 0.0f;
                float ch = (tc->h > 0.0f) ? tc->h : 0.0f;
                gr_mat_transform_aabb(tx_cur, tc->x, tc->y, cw, ch, &cax0, &cay0, &cax1, &cay1);
                if (gr_is_finite(cax0) && gr_is_finite(cay0) && gr_is_finite(cax1) && gr_is_finite(cay1)
                    && gr_is_finite(cax1 - cax0) && gr_is_finite(cay1 - cay0))
                {
                    g_gfx.api.Rdraw_push_clip_rect(painter, cax0, cay0, cax1 - cax0, cay1 - cay0);
                    tc_depth++;
                } else {
                    tc_over++;
                }
            } else {
                tc_over++;
            }
            continue;
        }
        if (tc->kind == GR_CMD_POP_CLIP) {
            if (tc_over > 0) { tc_over--; }
            else if (tc_depth > 0) {
                g_gfx.api.Rdraw_pop_clip_rect(painter);
                tc_depth--;
            }
            continue;
        }
        if (tc->kind != GR_CMD_TEXT || tc->text_len == 0u || cur_op <= 0.001f) {
            continue;
        }
        size_t ts = (size_t)tc->text_start;
        size_t tl = (size_t)tc->text_len;
        if (!slot->text_buf || ts > slot->text_len || tl > slot->text_len - ts) {
            continue;
        }
        if (!gr_is_finite(tc->x) || !gr_is_finite(tc->y) || !gr_is_finite(tc->p1)) {
            continue;
        }
        float tr, tg, tb, ta;
        unpack_rgba(tc->rgba, &tr, &tg, &tb, &ta);
        float tx, ty;
        gr_mat_apply(tx_cur, tc->x, tc->y, &tx, &ty);
        float tscale = gr_sqrtf(gr_fabsf(tx_cur.a * tx_cur.d - tx_cur.b * tx_cur.c));
        float tsz = tc->p1 * (tscale > 0.01f ? tscale : 1.0f);
        if (!gr_is_finite(tx) || !gr_is_finite(ty) || !gr_is_finite(tsz)) {
            continue;
        }
        int heap_used = 0;
        char *str = alloc_cstr_from_slice(
            slot->text_buf + ts, (int64_t)tl, text_stack, sizeof(text_stack), &heap_used
        );
        GrRid font = (tc->resource_id == 0u) ? GR_R_INVALID_ID : (GrRid)tc->resource_id;
        g_gfx.api.Rdraw_text(painter, font, tsz, tx, ty, str, tr, tg, tb, ta * cur_op);
        if (heap_used) {
            free(str);
        }
    }
    while (tc_depth > 0) {
        g_gfx.api.Rdraw_pop_clip_rect(painter);
        tc_depth--;
    }
    return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
}

#endif /* GOOSE_RAVEN_COMPOSITOR_H */
