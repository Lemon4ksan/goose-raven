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

static void gr_clamp_radii4(float w, float h, const float in_r[4], float out_r[4]) {
    if (!gr_is_finite(w) || !gr_is_finite(h) || w <= 0.0f || h <= 0.0f) {
        out_r[0] = out_r[1] = out_r[2] = out_r[3] = 0.0f;
        return;
    }
    float r0 = (gr_is_finite(in_r[0]) && in_r[0] > 0.0f) ? in_r[0] : 0.0f;
    float r1 = (gr_is_finite(in_r[1]) && in_r[1] > 0.0f) ? in_r[1] : 0.0f;
    float r2 = (gr_is_finite(in_r[2]) && in_r[2] > 0.0f) ? in_r[2] : 0.0f;
    float r3 = (gr_is_finite(in_r[3]) && in_r[3] > 0.0f) ? in_r[3] : 0.0f;
    float f = 1.0f;
    if (r0 + r1 > w) { f = gr_minf(f, w / (r0 + r1)); }
    if (r3 + r2 > w) { f = gr_minf(f, w / (r3 + r2)); }
    if (r0 + r3 > h) { f = gr_minf(f, h / (r0 + r3)); }
    if (r1 + r2 > h) { f = gr_minf(f, h / (r1 + r2)); }
    if (f < 1.0f) {
        r0 *= f;
        r1 *= f;
        r2 *= f;
        r3 *= f;
    }
    out_r[0] = r0;
    out_r[1] = r1;
    out_r[2] = r2;
    out_r[3] = r3;
}

static int gr_radii4_is_uniform(const float r[4]) {
    return gr_fabsf(r[0] - r[1]) <= 0.01f
        && gr_fabsf(r[0] - r[2]) <= 0.01f
        && gr_fabsf(r[0] - r[3]) <= 0.01f;
}

static float gr_radii4_max(const float r[4]) {
    float a = gr_maxf(r[0], r[1]);
    float b = gr_maxf(r[2], r[3]);
    return gr_maxf(a, b);
}

static int gr_extract_radii4(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    float               w,
    float               h,
    float               out_r[4],
    size_t             *out_off
) {
    *out_off = 0u;
    if ((c->flags & GR_DL_FLAG_RADII4) != 0u) {
        const uint8_t *sb = NULL;
        size_t sb_len = 0u;
        if (!gr_sideband_slice(slot, c, &sb, &sb_len) || sb_len < 16u) {
            return 0;
        }
        float raw[4];
        for (int i = 0; i < 4; i++) {
            raw[i] = gr_read_f32_le(sb + (size_t)i * 4u);
            if (!gr_is_finite(raw[i])) {
                return 0;
            }
        }
        gr_clamp_radii4(w, h, raw, out_r);
        *out_off = 16u;
        return 1;
    }
    if (!gr_is_finite(c->p0)) {
        return 0;
    }
    float u = (c->p0 > 0.0f) ? c->p0 : 0.0f;
    float raw[4] = { u, u, u, u };
    gr_clamp_radii4(w, h, raw, out_r);
    return 1;
}

static int gr_extract_layer_radii4(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    float               w,
    float               h,
    float               out_r[4],
    size_t             *out_off
) {
    if ((c->flags & GR_DL_FLAG_RADII4) != 0u) {
        return gr_extract_radii4(slot, c, w, h, out_r, out_off);
    }
    out_r[0] = out_r[1] = out_r[2] = out_r[3] = 0.0f;
    *out_off = 0u;
    return 1;
}

// Exact signed distance to a CSS 4-corner rounded box in local [0..w] x [0..h] coords.
// Supports any CSS §5.5 clamped radii, including r[i] > min(w, h) * 0.5.
static float gr_sd_round_box4_local(float lx, float ly, float w, float h, const float r[4]) {
    if (r[0] > 0.0f && lx < r[0] && ly < r[0]) {
        float dx = r[0] - lx;
        float dy = r[0] - ly;
        return gr_sqrtf(dx * dx + dy * dy) - r[0];
    }
    if (r[1] > 0.0f && lx > w - r[1] && ly < r[1]) {
        float dx = lx - (w - r[1]);
        float dy = r[1] - ly;
        return gr_sqrtf(dx * dx + dy * dy) - r[1];
    }
    if (r[2] > 0.0f && lx > w - r[2] && ly > h - r[2]) {
        float dx = lx - (w - r[2]);
        float dy = ly - (h - r[2]);
        return gr_sqrtf(dx * dx + dy * dy) - r[2];
    }
    if (r[3] > 0.0f && lx < r[3] && ly > h - r[3]) {
        float dx = r[3] - lx;
        float dy = ly - (h - r[3]);
        return gr_sqrtf(dx * dx + dy * dy) - r[3];
    }
    float dx = gr_maxf(-lx, lx - w);
    float dy = gr_maxf(-ly, ly - h);
    if (dx > 0.0f && dy > 0.0f) {
        return gr_sqrtf(dx * dx + dy * dy);
    }
    return gr_maxf(dx, dy);
}

// ============================================================================
// 2D Affine Transform Stack (`GrMat2D`)
// ============================================================================

typedef struct {
    float a;
    float b;
    float c;
    float d;
    float tx;
    float ty;
} GrMat2D;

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

static int gr_mat_transform_rect_aa(
    GrMat2D     m,
    float       x,
    float       y,
    float       w,
    float       h,
    const float in_r[4],
    float      *ox,
    float      *oy,
    float      *ow,
    float      *oh,
    float       out_r[4]
) {
    float cw = (w > 0.0f) ? w : 0.0f;
    float ch = (h > 0.0f) ? h : 0.0f;
    float x0 = m.a * x + m.tx;
    float x1 = m.a * (x + cw) + m.tx;
    float y0 = m.d * y + m.ty;
    float y1 = m.d * (y + ch) + m.ty;
    if (!gr_is_finite(x0) || !gr_is_finite(x1) || !gr_is_finite(y0) || !gr_is_finite(y1)) {
        *ox = *oy = *ow = *oh = 0.0f;
        out_r[0] = out_r[1] = out_r[2] = out_r[3] = 0.0f;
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
        out_r[0] = out_r[1] = out_r[2] = out_r[3] = 0.0f;
        return 0;
    }
    float s = gr_minf(gr_fabsf(m.a), gr_fabsf(m.d));
    float tr[4] = { in_r[0] * s, in_r[1] * s, in_r[2] * s, in_r[3] * s };
    if (flip_x) {
        float t0 = tr[0]; tr[0] = tr[1]; tr[1] = t0;
        float t3 = tr[3]; tr[3] = tr[2]; tr[2] = t3;
    }
    if (flip_y) {
        float t0 = tr[0]; tr[0] = tr[3]; tr[3] = t0;
        float t1 = tr[1]; tr[1] = tr[2]; tr[2] = t1;
    }
    gr_clamp_radii4(*ow, *oh, tr, out_r);
    return 1;
}

// ============================================================================
// Vulkan SPIR-V GPU rounded-image / UV-subrect shader helper
// ============================================================================

static GrRid ensure_vulkan_image_uv_shader(void) {
    if (!g_gfx.use_vulkan_shaders) {
        return GR_R_INVALID_ID;
    }
    if (rid_valid(g_gfx.shader_image_uv)) {
        return g_gfx.shader_image_uv;
    }
    if (g_gfx.shader_image_uv_tried) {
        return GR_R_INVALID_ID;
    }
    g_gfx.shader_image_uv_tried = 1;
    GrRid sh = g_gfx.api.Rshader_create(g_gr_spv_image_uv, sizeof(g_gr_spv_image_uv), 0u);
    if (rid_valid(sh) && g_gfx.api.Rshader_is_valid(sh)) {
        g_gfx.shader_image_uv = sh;
        return sh;
    }
    if (rid_valid(sh)) {
        g_gfx.api.Rshader_destroy(sh);
    }
    return GR_R_INVALID_ID;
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
        float cr_max = gr_radii4_max(clips[i].radii);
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
    if (rclip_cnt == 1 && !gr_radii4_is_uniform(clips[rclip_idx].radii)) {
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
    look.radius = cl->radii[0];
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
// 4-Corner Rounded Rect, Outline & Glass (exact zero-seam 4-quadrant GPU split
// + CPU SDF fallback when any corner radius exceeds min(w, h) * 0.5)
// ============================================================================

static GrRid resolve_sdf_shape_tex(
    float       w,
    float       h,
    const float r[4],
    float       outline_thick
) {
    if (!gr_is_finite(w) || !gr_is_finite(h) || w <= 0.0f || h <= 0.0f) {
        return GR_R_INVALID_ID;
    }
    uint64_t key = 14695981039346656037ULL;
    key = gr_fnv1a_i32(key, 0x53485031);
    key = gr_fnv1a_i32(key, gr_q_halfpx(w));
    key = gr_fnv1a_i32(key, gr_q_halfpx(h));
    for (int i = 0; i < 4; i++) {
        key = gr_fnv1a_i32(key, gr_q_halfpx(r[i]));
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

    float max_dim = gr_maxf(w, h);
    float scale = (max_dim > (float)GR_GRAD_MAX_DIM) ? ((float)GR_GRAD_MAX_DIM / max_dim) : 1.0f;
    int out_w = (int)gr_clampf(w * scale + 0.5f, 4.0f, (float)GR_GRAD_MAX_DIM);
    int out_h = (int)gr_clampf(h * scale + 0.5f, 4.0f, (float)GR_GRAD_MAX_DIM);

    size_t dst_bytes = (size_t)out_w * (size_t)out_h * 4u;
    uint8_t *dst = (uint8_t *)malloc(dst_bytes);
    if (!dst) {
        return GR_R_INVALID_ID;
    }
    float inv_ow = 1.0f / (float)out_w;
    float inv_oh = 1.0f / (float)out_h;
    float ir[4] = {
        gr_maxf(0.0f, r[0] - outline_thick),
        gr_maxf(0.0f, r[1] - outline_thick),
        gr_maxf(0.0f, r[2] - outline_thick),
        gr_maxf(0.0f, r[3] - outline_thick)
    };
    float iw = w - 2.0f * outline_thick;
    float ih = h - 2.0f * outline_thick;

    for (int py = 0; py < out_h; py++) {
        float ly = ((float)py + 0.5f) * inv_oh * h;
        uint8_t *row = dst + (size_t)py * (size_t)out_w * 4u;
        for (int px = 0; px < out_w; px++) {
            float lx = ((float)px + 0.5f) * inv_ow * w;
            float d_out = gr_sd_round_box4_local(lx, ly, w, h, r);
            float cov = gr_clampf(0.5f - d_out * scale, 0.0f, 1.0f);
            if (outline_thick > 0.0f && iw > 0.0f && ih > 0.0f) {
                float d_in = gr_sd_round_box4_local(lx - outline_thick, ly - outline_thick, iw, ih, ir);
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

static void draw_rect4_raw(
    GrRPainter *painter,
    float       x,
    float       y,
    float       w,
    float       h,
    const float radii[4],
    float       r,
    float       g,
    float       b,
    float       a
) {
    if (w <= 0.0f || h <= 0.0f || a <= 0.001f) {
        return;
    }
    if (gr_radii4_is_uniform(radii)) {
        g_gfx.api.Rdraw_rect(painter, x, y, w, h, radii[0], r, g, b, a);
        return;
    }
    float half_min = gr_minf(w, h) * 0.5f;
    if (gr_radii4_max(radii) <= half_min + 0.01f) {
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float qx[4] = { x, x + hw, x + hw, x };
        float qy[4] = { y, y, y + hh, y + hh };
        float qw[4] = { hw, w - hw, w - hw, hw };
        float qh[4] = { hh, hh, h - hh, h - hh };
        for (int q = 0; q < 4; q++) {
            g_gfx.api.Rdraw_push_clip_rect(painter, qx[q], qy[q], qw[q], qh[q]);
            g_gfx.api.Rdraw_rect(painter, x, y, w, h, radii[q], r, g, b, a);
            g_gfx.api.Rdraw_pop_clip_rect(painter);
        }
        return;
    }
    GrRid tex = resolve_sdf_shape_tex(w, h, radii, 0.0f);
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, x, y, w, h, r, g, b, a);
        return;
    }
    g_gfx.api.Rdraw_rect(painter, x, y, w, h, gr_radii4_max(radii), r, g, b, a);
}

static void draw_rect_outline4_raw(
    GrRPainter *painter,
    float       x,
    float       y,
    float       w,
    float       h,
    const float radii[4],
    float       thick,
    float       r,
    float       g,
    float       b,
    float       a
) {
    if (w <= 0.0f || h <= 0.0f || thick <= 0.0f || a <= 0.001f) {
        return;
    }
    if (gr_radii4_is_uniform(radii)) {
        g_gfx.api.Rdraw_rect_outline(painter, x, y, w, h, radii[0], thick, r, g, b, a);
        return;
    }
    float half_min = gr_minf(w, h) * 0.5f;
    if (gr_radii4_max(radii) <= half_min + 0.01f) {
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float qx[4] = { x, x + hw, x + hw, x };
        float qy[4] = { y, y, y + hh, y + hh };
        float qw[4] = { hw, w - hw, w - hw, hw };
        float qh[4] = { hh, hh, h - hh, h - hh };
        for (int q = 0; q < 4; q++) {
            g_gfx.api.Rdraw_push_clip_rect(painter, qx[q], qy[q], qw[q], qh[q]);
            g_gfx.api.Rdraw_rect_outline(painter, x, y, w, h, radii[q], thick, r, g, b, a);
            g_gfx.api.Rdraw_pop_clip_rect(painter);
        }
        return;
    }
    GrRid tex = resolve_sdf_shape_tex(w, h, radii, thick);
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, x, y, w, h, r, g, b, a);
        return;
    }
    g_gfx.api.Rdraw_rect_outline(painter, x, y, w, h, gr_radii4_max(radii), thick, r, g, b, a);
}

static void draw_glass4_raw(
    GrRPainter *painter,
    float       x,
    float       y,
    float       w,
    float       h,
    const float radii[4],
    float       r,
    float       g,
    float       b,
    float       a
) {
    if (w <= 0.0f || h <= 0.0f) {
        return;
    }
    if (gr_radii4_is_uniform(radii)) {
        g_gfx.api.Rdraw_glass(painter, x, y, w, h, radii[0], r, g, b, a);
        return;
    }
    float half_min = gr_minf(w, h) * 0.5f;
    if (gr_radii4_max(radii) <= half_min + 0.01f) {
        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float qx[4] = { x, x + hw, x + hw, x };
        float qy[4] = { y, y, y + hh, y + hh };
        float qw[4] = { hw, w - hw, w - hw, hw };
        float qh[4] = { hh, hh, h - hh, h - hh };
        for (int q = 0; q < 4; q++) {
            g_gfx.api.Rdraw_push_clip_rect(painter, qx[q], qy[q], qw[q], qh[q]);
            g_gfx.api.Rdraw_glass(painter, x, y, w, h, radii[q], r, g, b, a);
            g_gfx.api.Rdraw_pop_clip_rect(painter);
        }
        return;
    }
    g_gfx.api.Rdraw_glass(painter, x, y, w, h, gr_radii4_max(radii), r, g, b, a);
}

static void draw_rect4_with_rounded_clips(
    GrRPainter        *painter,
    float              x,
    float              y,
    float              w,
    float              h,
    const float        radii[4],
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
        draw_rect4_raw(painter, x, y, w, h, radii, r, g, b, a);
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
    float cr_max = gr_radii4_max(cl->radii);
    if ((ix0 >= cl->x + cr_max && ix1 <= cl->x + cl->w - cr_max)
        || (iy0 >= cl->y + cr_max && iy1 <= cl->y + cl->h - cr_max))
    {
        draw_rect4_raw(painter, x, y, w, h, radii, r, g, b, a);
        return;
    }
    if (gr_radii4_max(radii) < 0.25f) {
        g_gfx.api.Rdraw_push_clip_rect(painter, ix0, iy0, iw, ih);
        draw_rect4_raw(painter, cl->x, cl->y, cl->w, cl->h, cl->radii, r, g, b, a);
        g_gfx.api.Rdraw_pop_clip_rect(painter);
        return;
    }
    int flush_l = (ix0 <= cl->x + 0.5f);
    int flush_r = (ix1 >= cl->x + cl->w - 0.5f);
    int flush_t = (iy0 <= cl->y + 0.5f);
    int flush_b = (iy1 >= cl->y + cl->h - 0.5f);
    if (flush_l && flush_r && flush_t && flush_b) {
        float eff[4];
        for (int k = 0; k < 4; k++) {
            eff[k] = gr_maxf(radii[k], cl->radii[k]);
        }
        draw_rect4_raw(painter, ix0, iy0, iw, ih, eff, r, g, b, a);
        return;
    }
    draw_rect4_raw(painter, x, y, w, h, radii, r, g, b, a);
}

// ============================================================================
// Extended 4-Corner Rounded Clip + Subrect Image Resolver (CPU fallback)
// ============================================================================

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

    float rel[GR_MAX_AFFECT_CLIPS][8];
    int32_t q_clips[GR_MAX_AFFECT_CLIPS][8];
    int affect_count = 0;

    for (int i = 0; i < clip_depth; i++) {
        if (!clips[i].has_radius) {
            continue;
        }
        float cr_max = gr_radii4_max(clips[i].radii);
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
            rel[affect_count][0] = rx;
            rel[affect_count][1] = ry;
            rel[affect_count][2] = rw;
            rel[affect_count][3] = rh;
            rel[affect_count][4] = clips[i].radii[0];
            rel[affect_count][5] = clips[i].radii[1];
            rel[affect_count][6] = clips[i].radii[2];
            rel[affect_count][7] = clips[i].radii[3];
            for (int j = 0; j < 8; j++) {
                q_clips[affect_count][j] = gr_q_halfpx(rel[affect_count][j]);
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
                float sd = gr_sd_round_box4_local(
                    lx - rel[k][0], ly - rel[k][1], rel[k][2], rel[k][3], &rel[k][4]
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
                sample_rgba_bilinear(src->rgba, (int)src->w, (int)src->h, su, sv, rgba_px);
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

static float shadow_rounded4_alpha(
    float       lx,
    float       ly,
    float       w,
    float       h,
    const float r[4],
    float       sigma,
    float       inv_s2
) {
    if (gr_radii4_max(r) < 0.5f) {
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
        if (r[0] > 0.0f && ym < r[0]) {
            float cy = r[0] - ym;
            float q = r[0] * r[0] - cy * cy;
            row_x0 = r[0] - ((q > 0.0f) ? gr_sqrtf(q) : 0.0f);
        } else if (r[3] > 0.0f && ym > h - r[3]) {
            float cy = ym - (h - r[3]);
            float q = r[3] * r[3] - cy * cy;
            row_x0 = r[3] - ((q > 0.0f) ? gr_sqrtf(q) : 0.0f);
        }
        if (r[1] > 0.0f && ym < r[1]) {
            float cy = r[1] - ym;
            float q = r[1] * r[1] - cy * cy;
            row_x1 = (w - r[1]) + ((q > 0.0f) ? gr_sqrtf(q) : 0.0f);
        } else if (r[2] > 0.0f && ym > h - r[2]) {
            float cy = ym - (h - r[2]);
            float q = r[2] * r[2] - cy * cy;
            row_x1 = (w - r[2]) + ((q > 0.0f) ? gr_sqrtf(q) : 0.0f);
        }
        float wy = 0.5f * (gr_erf_approx((yb - ly) * inv_s2) - gr_erf_approx((ya - ly) * inv_s2));
        if (wy > 0.0f && row_x1 > row_x0) {
            sum += wy * shadow_erf_interval_1d(lx, row_x0, row_x1, inv_s2);
        }
    }
    return gr_clampf(sum, 0.0f, 1.0f);
}

static GrRid resolve_shadow4_tex(
    float       w,
    float       h,
    const float r[4],
    float       blur,
    int32_t     pad_px,
    int         is_inset,
    int         cutout,
    float       ox,
    float       oy,
    float       spread
) {
    float pad = is_inset ? 0.0f : (float)pad_px;
    float tot_w = w + 2.0f * pad;
    float tot_h = h + 2.0f * pad;
    if (!(tot_w > 0.0f && tot_w < 1e30f) || !(tot_h > 0.0f && tot_h < 1e30f)) {
        return GR_R_INVALID_ID;
    }

    int32_t qw = gr_q_halfpx(w);
    int32_t qh = gr_q_halfpx(h);
    int32_t qr[4] = { gr_q_halfpx(r[0]), gr_q_halfpx(r[1]), gr_q_halfpx(r[2]), gr_q_halfpx(r[3]) };
    int32_t qb = gr_q_halfpx(blur);
    int32_t qox = gr_q_halfpx(ox);
    int32_t qoy = gr_q_halfpx(oy);
    int32_t qsp = gr_q_halfpx(spread);

    for (int i = 0; i < GR_SHADOW_CACHE_SLOTS; i++) {
        GrShadowEntry *e = &g_gfx.shadow_cache[i];
        if (e->active
            && e->q_w == qw && e->q_h == qh
            && memcmp(e->q_r, qr, sizeof(qr)) == 0
            && e->q_blur == qb && e->pad_px == pad_px
            && e->is_inset == is_inset && e->cutout == cutout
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

    float max_dim = gr_maxf(tot_w, tot_h);
    float scale = (max_dim > (float)GR_SHADOW_MAX_DIM) ? ((float)GR_SHADOW_MAX_DIM / max_dim) : 1.0f;
    int out_w = (int)gr_clampf(tot_w * scale + 0.5f, 8.0f, (float)GR_SHADOW_MAX_DIM);
    int out_h = (int)gr_clampf(tot_h * scale + 0.5f, 8.0f, (float)GR_SHADOW_MAX_DIM);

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

    float hr[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    if (is_inset && hw_hole > 0.0f && hh_hole > 0.0f) {
        float raw_hr[4];
        for (int k = 0; k < 4; k++) {
            raw_hr[k] = (r[k] > 0.0f) ? gr_maxf(0.0f, r[k] - spread) : 0.0f;
        }
        gr_clamp_radii4(hw_hole, hh_hole, raw_hr, hr);
    }

    for (int py = 0; py < out_h; py++) {
        float ly = ((float)py + 0.5f) * inv_oh * tot_h - pad;
        uint8_t *row = dst + (size_t)py * (size_t)out_w * 4u;
        for (int px = 0; px < out_w; px++) {
            float lx = ((float)px + 0.5f) * inv_ow * tot_w - pad;
            float cov = 0.0f;
            if (is_inset) {
                float d_outer = gr_sd_round_box4_local(lx, ly, w, h, r);
                float outer_cov = gr_clampf(0.5f - d_outer * scale, 0.0f, 1.0f);
                if (outer_cov > 0.0f) {
                    if (hw_hole <= 0.0f || hh_hole <= 0.0f) {
                        cov = outer_cov;
                    } else if (blur <= 0.5f) {
                        float d_hole = gr_sd_round_box4_local(lx - hx, ly - hy, hw_hole, hh_hole, hr);
                        float hole_cov = gr_clampf(0.5f - d_hole * scale, 0.0f, 1.0f);
                        cov = outer_cov * (1.0f - hole_cov);
                    } else {
                        float hole_a = shadow_rounded4_alpha(
                            lx - hx, ly - hy, hw_hole, hh_hole, hr, sigma, inv_s2
                        );
                        cov = outer_cov * (1.0f - hole_a);
                    }
                }
            } else {
                cov = (blur <= 0.5f)
                    ? gr_clampf(0.5f - gr_sd_round_box4_local(lx, ly, w, h, r) * scale, 0.0f, 1.0f)
                    : shadow_rounded4_alpha(lx, ly, w, h, r, sigma, inv_s2);
                if (cutout && cov > 0.0f) {
                    float d_in = gr_sd_round_box4_local(lx, ly, w, h, r);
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
        memcpy(e->q_r, qr, sizeof(qr));
        e->q_blur = qb;
        e->pad_px = pad_px;
        e->is_inset = is_inset;
        e->cutout = cutout;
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

static void draw_outer_shadow4(
    GrRPainter        *painter,
    float              x,
    float              y,
    float              w,
    float              h,
    const float        radii[4],
    float              blur,
    int                cutout,
    float              r,
    float              g,
    float              b,
    float              a
) {
    if (!gr_is_finite(x) || !gr_is_finite(y) || !gr_is_finite(w) || !gr_is_finite(h)
        || !gr_is_finite(blur) || w <= 0.0f || h <= 0.0f || a <= 0.001f)
    {
        return;
    }
    float b_clamped = (blur > 0.0f) ? gr_minf(blur, 256.0f) : 0.0f;
    if (b_clamped <= 0.5f && !cutout) {
        draw_rect4_raw(painter, x, y, w, h, radii, r, g, b, a);
        return;
    }
    int32_t pad_px = (b_clamped <= 0.5f) ? 2 : (int32_t)(b_clamped * 1.5f + 0.999f);
    if (pad_px < 2) { pad_px = 2; }
    if (pad_px > 128) { pad_px = 128; }
    float pad = (float)pad_px;

    GrRid tex = resolve_shadow4_tex(w, h, radii, b_clamped, pad_px, 0, cutout, 0.0f, 0.0f, 0.0f);
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(
            painter, tex, x - pad, y - pad, w + 2.0f * pad, h + 2.0f * pad, r, g, b, a
        );
        return;
    }
    g_gfx.api.Rdraw_shadow(painter, x, y, w, h, gr_radii4_max(radii), b_clamped, r, g, b, a);
}

static void draw_inset_shadow4(
    GrRPainter        *painter,
    float              x,
    float              y,
    float              w,
    float              h,
    const float        radii[4],
    float              ox,
    float              oy,
    float              blur,
    float              spread,
    float              r,
    float              g,
    float              b,
    float              a
) {
    if (!gr_is_finite(x) || !gr_is_finite(y) || !gr_is_finite(w) || !gr_is_finite(h)
        || !gr_is_finite(ox) || !gr_is_finite(oy) || !gr_is_finite(blur)
        || !gr_is_finite(spread) || w <= 0.0f || h <= 0.0f || a <= 0.001f)
    {
        return;
    }
    float b_clamped = (blur > 0.0f) ? gr_minf(blur, 256.0f) : 0.0f;
    GrRid tex = resolve_shadow4_tex(w, h, radii, b_clamped, 0, 1, 0, ox, oy, spread);
    if (rid_valid(tex)) {
        g_gfx.api.Rdraw_image(painter, tex, x, y, w, h, r, g, b, a);
    }
}

// ============================================================================
// Pixel-Space CSS Linear / Radial Gradient Decoder & Cached Rasterizer
// ============================================================================

typedef struct {
    int      is_radial;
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

static int gr_decode_gradient(
    const GrWindowSlot *slot,
    const GrDisplayCmd *c,
    float               w,
    float               h,
    float               out_radii[4],
    GrGradientSpec     *out
) {
    if (!gr_is_finite(c->p1)) {
        return 0;
    }
    size_t off = 0u;
    if (!gr_extract_radii4(slot, c, w, h, out_radii, &off)) {
        return 0;
    }
    const uint8_t *sb = NULL;
    size_t sb_len = 0u;
    if (!gr_sideband_slice(slot, c, &sb, &sb_len)) {
        return 0;
    }

    memset(out, 0, sizeof(*out));
    out->is_radial = ((c->flags & GR_DL_FLAG_GRAD_RADIAL) != 0u) ? 1 : 0;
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
        out->stop_pos[i] = pos;
        out->stop_rgba[i] = col;
    }
    return 1;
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
    float                 dither,
    uint8_t               out[4]
) {
    float t = 0.0f;
    if (g->is_radial) {
        float u = (w > 0.0f) ? (lx / w) : 0.5f;
        float v = (h > 0.0f) ? (ly / h) : 0.5f;
        float du = (u - g->cx) / g->rx;
        float dv = (v - g->cy) / g->ry;
        t = gr_sqrtf(du * du + dv * dv);
    } else {
        float px = lx - w * 0.5f;
        float py = ly - h * 0.5f;
        t = (px * dx + py * dy) * inv_len + 0.5f;
    }

    int n = g->stop_count;
    float p0 = g->stop_pos[0];
    float p_last = g->stop_pos[n - 1];
    if (!gr_is_finite(t)) {
        t = p0;
    }
    float period = p_last - p0;
    if (g->repeating && gr_is_finite(period) && period > 1e-5f) {
        float rel = (t - p0) / period;
        if (gr_is_finite(rel)) {
            t = p0 + (rel - gr_floorf(rel)) * period;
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
        float pa0 = a0;
        float pa1 = a1;
        ca = pa0 + (pa1 - pa0) * f;
        if (ca > 1e-5f) {
            float inv_a = 1.0f / ca;
            cr = (r0 * pa0 + (r1 * pa1 - r0 * pa0) * f) * inv_a;
            cg = (g0 * pa0 + (g1 * pa1 - g0 * pa0) * f) * inv_a;
            cb = (b0 * pa0 + (b1 * pa1 - b0 * pa0) * f) * inv_a;
        }
    }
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
    const float           radii[4],
    const GrGradientSpec *g,
    const GrClipEntry    *clips,
    int                   clip_depth
) {
    if (!gr_is_finite(w) || !gr_is_finite(h) || w <= 0.0f || h <= 0.0f) {
        return GR_R_INVALID_ID;
    }
    uint64_t key = 14695981039346656037ULL;
    key = gr_fnv1a_i32(key, 0x47524144);
    key = gr_fnv1a_i32(key, gr_q_halfpx(w));
    key = gr_fnv1a_i32(key, gr_q_halfpx(h));
    for (int i = 0; i < 4; i++) {
        key = gr_fnv1a_i32(key, gr_q_halfpx(radii[i]));
    }
    key = gr_fnv1a_i32(key, g->is_radial);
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

    float rel_clips[GR_MAX_AFFECT_CLIPS][8];
    int affect_clips = 0;
    for (int i = 0; i < clip_depth && affect_clips < GR_MAX_AFFECT_CLIPS; i++) {
        if (!clips[i].has_radius) { continue; }
        float cr_max = gr_radii4_max(clips[i].radii);
        float rx = clips[i].x - x;
        float ry = clips[i].y - y;
        if ((rx + cr_max <= 0.0f && rx + clips[i].w - cr_max >= w)
            || (ry + cr_max <= 0.0f && ry + clips[i].h - cr_max >= h))
        {
            continue;
        }
        rel_clips[affect_clips][0] = rx;
        rel_clips[affect_clips][1] = ry;
        rel_clips[affect_clips][2] = clips[i].w;
        rel_clips[affect_clips][3] = clips[i].h;
        rel_clips[affect_clips][4] = clips[i].radii[0];
        rel_clips[affect_clips][5] = clips[i].radii[1];
        rel_clips[affect_clips][6] = clips[i].radii[2];
        rel_clips[affect_clips][7] = clips[i].radii[3];
        for (int j = 0; j < 8; j++) {
            key = gr_fnv1a_i32(key, gr_q_halfpx(rel_clips[affect_clips][j]));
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

    float max_dim = gr_maxf(w, h);
    float scale = (max_dim > (float)GR_GRAD_MAX_DIM) ? ((float)GR_GRAD_MAX_DIM / max_dim) : 1.0f;
    int out_w = (int)gr_clampf(w * scale + 0.5f, 4.0f, (float)GR_GRAD_MAX_DIM);
    int out_h = (int)gr_clampf(h * scale + 0.5f, 4.0f, (float)GR_GRAD_MAX_DIM);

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
    int has_r = (gr_radii4_max(radii) > 0.25f);

    for (int py = 0; py < out_h; py++) {
        float ly = ((float)py + 0.5f) * inv_oh * h;
        uint8_t *row = dst + (size_t)py * (size_t)out_w * 4u;
        for (int px = 0; px < out_w; px++) {
            float lx = ((float)px + 0.5f) * inv_ow * w;
            uint8_t px_rgba[4];
            float dither = gr_hash_dither(px, py);
            gr_eval_gradient_pixel(g, lx, ly, w, h, dx, dy, inv_len, dither, px_rgba);

            float cov = 1.0f;
            if (has_r) {
                float d = gr_sd_round_box4_local(lx, ly, w, h, radii);
                cov = gr_clampf(0.5f - d * scale, 0.0f, 1.0f);
            }
            for (int k = 0; k < affect_clips && cov > 0.0f; k++) {
                float d = gr_sd_round_box4_local(
                    lx - rel_clips[k][0], ly - rel_clips[k][1],
                    rel_clips[k][2], rel_clips[k][3], &rel_clips[k][4]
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

static float gr_soft_clip_cov(float wx, float wy, const GrClipEntry *clips, int depth) {
    float cov = 1.0f;
    for (int i = 0; i < depth; i++) {
        const GrClipEntry *cl = &clips[i];
        if (!cl->has_radius) {
            if (wx < cl->x || wy < cl->y || wx >= cl->x + cl->w || wy >= cl->y + cl->h) {
                return 0.0f;
            }
        } else {
            float d = gr_sd_round_box4_local(wx - cl->x, wy - cl->y, cl->w, cl->h, cl->radii);
            float c = gr_clampf(0.5f - d, 0.0f, 1.0f);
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
        float radii[4];
        size_t off = 0u;
        if (!gr_extract_radii4(slot, c, c->w, c->h, radii, &off)) {
            return;
        }
        float thick = (c->kind == GR_CMD_RECT_OUTLINE) ? c->p1 : 0.0f;
        if (c->kind == GR_CMD_RECT_OUTLINE && (!gr_is_finite(thick) || thick <= 0.0f)) {
            return;
        }
        float ir[4] = {
            gr_maxf(0.0f, radii[0] - thick),
            gr_maxf(0.0f, radii[1] - thick),
            gr_maxf(0.0f, radii[2] - thick),
            gr_maxf(0.0f, radii[3] - thick)
        };
        float iw = c->w - 2.0f * thick;
        float ih = c->h - 2.0f * thick;

        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x, c->y, c->w, c->h, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(wx, wy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                lx -= c->x;
                ly -= c->y;
                float d = gr_sd_round_box4_local(lx, ly, c->w, c->h, radii);
                float cov = gr_clampf(0.5f - d * px_scale, 0.0f, 1.0f);
                if (c->kind == GR_CMD_RECT_OUTLINE && iw > 0.0f && ih > 0.0f && cov > 0.0f) {
                    float d_in = gr_sd_round_box4_local(lx - thick, ly - thick, iw, ih, ir);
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
                float ccov = gr_soft_clip_cov(wx, wy, clips, clip_depth);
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
                float ccov = gr_soft_clip_cov(wx, wy, clips, clip_depth);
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
        float radii[4];
        GrGradientSpec gs;
        if (!gr_decode_gradient(slot, c, c->w, c->h, radii, &gs)) {
            return;
        }
        float s_ang = 0.0f, c_ang = 1.0f;
        gr_sin_cos_deg(gs.angle_deg, &s_ang, &c_ang);
        float dx = s_ang;
        float dy = -c_ang;
        float grad_len = gr_fabsf(c->w * dx) + gr_fabsf(c->h * dy);
        float inv_len = (grad_len > 1e-5f) ? (1.0f / grad_len) : 0.0f;
        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x, c->y, c->w, c->h, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(wx, wy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                lx -= c->x;
                ly -= c->y;
                float d = gr_sd_round_box4_local(lx, ly, c->w, c->h, radii);
                float cov = gr_clampf(0.5f - d * px_scale, 0.0f, 1.0f);
                if (cov <= 0.0f) { continue; }
                uint8_t px_rgba[4];
                gr_eval_gradient_pixel(&gs, lx, ly, c->w, c->h, dx, dy, inv_len, gr_hash_dither(px, py), px_rgba);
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
        float radii[4];
        size_t off = 0u;
        if (!gr_extract_radii4(slot, c, c->w, c->h, radii, &off)) {
            return;
        }
        int is_inset = (c->kind == GR_CMD_INSET_SHADOW);
        int cutout = (!is_inset && (c->flags & GR_DL_FLAG_SHADOW_CUTOUT) != 0u);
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
        float blur = (c->p1 > 0.0f) ? gr_minf(c->p1, 256.0f) : 0.0f;
        float pad = is_inset ? 0.0f : gr_minf(blur * 1.5f + 2.0f, 128.0f);
        float sigma = blur * 0.5f;
        float inv_s2 = (sigma > 0.01f) ? (1.0f / (sigma * 1.41421356f)) : 0.0f;
        float hx = ox + spread, hy = oy + spread;
        float hw_hole = c->w - 2.0f * spread, hh_hole = c->h - 2.0f * spread;
        if (is_inset && (!gr_is_finite(hx) || !gr_is_finite(hy)
            || !gr_is_finite(hw_hole) || !gr_is_finite(hh_hole)))
        {
            return;
        }
        float hr[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if (is_inset && hw_hole > 0.0f && hh_hole > 0.0f) {
            float raw_hr[4];
            for (int k = 0; k < 4; k++) {
                raw_hr[k] = (radii[k] > 0.0f) ? gr_maxf(0.0f, radii[k] - spread) : 0.0f;
            }
            gr_clamp_radii4(hw_hole, hh_hole, raw_hr, hr);
        }
        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x - pad, c->y - pad, c->w + 2.0f * pad, c->h + 2.0f * pad, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(wx, wy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                lx -= c->x;
                ly -= c->y;
                float cov = 0.0f;
                if (is_inset) {
                    float oc = gr_clampf(0.5f - gr_sd_round_box4_local(lx, ly, c->w, c->h, radii) * px_scale, 0.0f, 1.0f);
                    if (oc > 0.0f) {
                        if (hw_hole <= 0.0f || hh_hole <= 0.0f) {
                            cov = oc;
                        } else if (blur <= 0.5f) {
                            float hc = gr_clampf(0.5f - gr_sd_round_box4_local(lx - hx, ly - hy, hw_hole, hh_hole, hr) * px_scale, 0.0f, 1.0f);
                            cov = oc * (1.0f - hc);
                        } else {
                            cov = oc * (1.0f - shadow_rounded4_alpha(lx - hx, ly - hy, hw_hole, hh_hole, hr, sigma, inv_s2));
                        }
                    }
                } else {
                    cov = (blur <= 0.5f)
                        ? gr_clampf(0.5f - gr_sd_round_box4_local(lx, ly, c->w, c->h, radii) * px_scale, 0.0f, 1.0f)
                        : shadow_rounded4_alpha(lx, ly, c->w, c->h, radii, sigma, inv_s2);
                    if (cutout && cov > 0.0f) {
                        float ic = gr_clampf(0.5f - gr_sd_round_box4_local(lx, ly, c->w, c->h, radii) * px_scale, 0.0f, 1.0f);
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
        float uv[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
        if (c->kind == GR_CMD_IMAGE_SUBRECT) {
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
        float ax0, ay0, ax1, ay1;
        gr_mat_transform_aabb(xform, c->x, c->y, c->w, c->h, &ax0, &ay0, &ax1, &ay1);
        int px0, py0, px1, py1;
        gr_soft_bbox_pixels(buf, ax0, ay0, ax1, ay1, &px0, &py0, &px1, &py1);
        float uw = uv[2] - uv[0];
        float vh = uv[3] - uv[1];
        for (int py = py0; py < py1; py++) {
            float wy = buf->origin_y + ((float)py + 0.5f) * inv_sy;
            for (int px = px0; px < px1; px++) {
                float wx = buf->origin_x + ((float)px + 0.5f) * inv_sx;
                float ccov = gr_soft_clip_cov(wx, wy, clips, clip_depth);
                if (ccov <= 0.0f) { continue; }
                float lx, ly;
                gr_mat_apply(inv_m, wx, wy, &lx, &ly);
                float u_loc = (lx - c->x) / c->w;
                float v_loc = (ly - c->y) / c->h;
                if (u_loc < 0.0f || u_loc > 1.0f || v_loc < 0.0f || v_loc > 1.0f) {
                    continue;
                }
                uint8_t spx[4];
                sample_rgba_bilinear(src->rgba, (int)src->w, (int)src->h, uv[0] + u_loc * uw, uv[1] + v_loc * vh, spx);
                gr_soft_blend_over(
                    buf, px, py,
                    ((float)spx[0] / 255.0f) * r,
                    ((float)spx[1] / 255.0f) * g,
                    ((float)spx[2] / 255.0f) * b,
                    ((float)spx[3] / 255.0f) * a * ccov
                );
            }
        }
    }
}

static void gr_soft_apply_box_blur(GrSoftBuf *buf, float blur_radius_px) {
    if (blur_radius_px <= 0.5f || buf->w <= 1 || buf->h <= 1) {
        return;
    }
    int rad_x = (int)gr_clampf(blur_radius_px * 0.5f * buf->scale_x + 0.5f, 1.0f, 24.0f);
    int rad_y = (int)gr_clampf(blur_radius_px * 0.5f * buf->scale_y + 0.5f, 1.0f, 24.0f);

    size_t nfloats = (size_t)buf->w * (size_t)buf->h * 4u;
    float *tmp = (float *)malloc(nfloats * sizeof(float));
    if (!tmp) {
        return;
    }
    // 2-pass separable box blur (approximates Gaussian cleanly in O(W*H*R) bounded).
    for (int pass = 0; pass < 2; pass++) {
        float inv_kx = 1.0f / (float)(2 * rad_x + 1);
        for (int y = 0; y < buf->h; y++) {
            for (int x = 0; x < buf->w; x++) {
                float s0 = 0.0f, s1 = 0.0f, s2 = 0.0f, s3 = 0.0f;
                for (int k = -rad_x; k <= rad_x; k++) {
                    int sx = x + k;
                    if (sx < 0) { sx = 0; }
                    if (sx >= buf->w) { sx = buf->w - 1; }
                    const float *p = buf->rgba + ((size_t)y * (size_t)buf->w + (size_t)sx) * 4u;
                    s0 += p[0]; s1 += p[1]; s2 += p[2]; s3 += p[3];
                }
                float *d = tmp + ((size_t)y * (size_t)buf->w + (size_t)x) * 4u;
                d[0] = s0 * inv_kx; d[1] = s1 * inv_kx; d[2] = s2 * inv_kx; d[3] = s3 * inv_kx;
            }
        }
        float inv_ky = 1.0f / (float)(2 * rad_y + 1);
        for (int y = 0; y < buf->h; y++) {
            for (int x = 0; x < buf->w; x++) {
                float s0 = 0.0f, s1 = 0.0f, s2 = 0.0f, s3 = 0.0f;
                for (int k = -rad_y; k <= rad_y; k++) {
                    int sy = y + k;
                    if (sy < 0) { sy = 0; }
                    if (sy >= buf->h) { sy = buf->h - 1; }
                    const float *p = tmp + ((size_t)sy * (size_t)buf->w + (size_t)x) * 4u;
                    s0 += p[0]; s1 += p[1]; s2 += p[2]; s3 += p[3];
                }
                float *d = buf->rgba + ((size_t)y * (size_t)buf->w + (size_t)x) * 4u;
                d[0] = s0 * inv_ky; d[1] = s1 * inv_ky; d[2] = s2 * inv_ky; d[3] = s3 * inv_ky;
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

static void gr_soft_apply_filter_chain(
    GrSoftBuf     *buf,
    const uint8_t *sb,
    size_t         sb_len
) {
    if (!sb || sb_len < 4u) {
        return;
    }
    int count = (int)sb[0];
    if (count <= 0 || count > 8 || sb_len - 4u < (size_t)count * 16u) {
        return;
    }
    for (int i = 0; i < count; i++) {
        const uint8_t *op = sb + 4u + (size_t)i * 16u;
        uint32_t kind = gr_read_u32_le(op);
        float p0 = gr_read_f32_le(op + 4u);
        if (!gr_is_finite(p0)) {
            continue;
        }
        if (kind == 1u) {
            gr_soft_apply_box_blur(buf, gr_clampf(p0, 0.0f, 64.0f));
        } else if (kind == 2u) {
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
        } else if (kind == 3u) {
            // Brightness(s)
            float s = gr_clampf(p0, 0.0f, 8.0f);
            float m[20] = {
                s,    0.0f, 0.0f, 0.0f, 0.0f,
                0.0f, s,    0.0f, 0.0f, 0.0f,
                0.0f, 0.0f, s,    0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f, 0.0f
            };
            gr_soft_apply_color_matrix(buf, m);
        } else if (kind == 4u) {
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
        } else if (kind == 5u) {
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
        } else if (kind == 6u) {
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
        } else if (kind == 7u) {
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

    uint64_t key = gr_hash_cmd_range(slot, cmd_idx, cmd_idx + 1u, xform, clips, clip_depth);
    key = gr_fnv1a_i32(key, 0x524F5431);
    GrRid cached = gr_layer_cache_find(key);
    if (rid_valid(cached)) {
        g_gfx.api.Rdraw_image(painter, cached, ox, oy, aw, ah, 1.0f, 1.0f, 1.0f, 1.0f);
        return;
    }

    float max_dim = gr_maxf(aw, ah);
    float sc = (max_dim > (float)GR_LAYER_MAX_DIM) ? ((float)GR_LAYER_MAX_DIM / max_dim) : 1.0f;
    int out_w = (int)(aw * sc + 0.5f);
    int out_h = (int)(ah * sc + 0.5f);
    if (out_w < 2) { out_w = 2; }
    if (out_h < 2) { out_h = 2; }
    if (out_w > GR_LAYER_MAX_DIM) { out_w = GR_LAYER_MAX_DIM; }
    if (out_h > GR_LAYER_MAX_DIM) { out_h = GR_LAYER_MAX_DIM; }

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
                float cr[4];
                size_t off = 0u;
                float cw = (c->w > 0.0f) ? c->w : 0.0f;
                float ch = (c->h > 0.0f) ? c->h : 0.0f;
                if (gr_is_finite(c->x) && gr_is_finite(c->y) && gr_is_finite(c->w) && gr_is_finite(c->h)
                    && gr_extract_radii4(slot, c, cw, ch, cr, &off))
                {
                    float nx, ny, nw, nh, nr[4];
                    int ok_clip = 1;
                    if (gr_mat_is_axis_aligned(cur_xform)) {
                        ok_clip = gr_mat_transform_rect_aa(cur_xform, c->x, c->y, cw, ch, cr, &nx, &ny, &nw, &nh, nr);
                    } else {
                        float ax0, ay0, ax1, ay1;
                        gr_mat_transform_aabb(cur_xform, c->x, c->y, cw, ch, &ax0, &ay0, &ax1, &ay1);
                        nx = ax0; ny = ay0; nw = ax1 - ax0; nh = ay1 - ay0;
                        nr[0] = nr[1] = nr[2] = nr[3] = 0.0f;
                        ok_clip = gr_is_finite(nx) && gr_is_finite(ny) && gr_is_finite(nw) && gr_is_finite(nh);
                    }
                    if (ok_clip) {
                        cstack[cdepth].x = nx;
                        cstack[cdepth].y = ny;
                        cstack[cdepth].w = nw;
                        cstack[cdepth].h = nh;
                        memcpy(cstack[cdepth].radii, nr, sizeof(nr));
                        cstack[cdepth].has_radius = (gr_radii4_max(nr) > 0.25f) ? 1 : 0;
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
        } else if (c->kind == GR_CMD_POP_CLIP) {
            if (cover > 0) {
                cover--;
            } else if (cdepth > init_clip_depth) {
                cdepth--;
            }
        } else if (c->kind == GR_CMD_PUSH_LAYER) {
            size_t pop_i = gr_find_matching_pop_layer(slot, i);
            float op = gr_is_finite(c->p0) ? gr_clampf(c->p0, 0.0f, 1.0f) : 1.0f;
            uint32_t lmode = (c->flags & GR_DL_FLAG_LAYER_MODE_MASK) >> 8;
            if (op > 0.001f && pop_i > i + 1u) {
                size_t nfloats = (size_t)dst->w * (size_t)dst->h * 4u;
                float *sub_rgba = (float *)calloc(nfloats, sizeof(float));
                if (sub_rgba) {
                    GrSoftBuf sub = *dst;
                    sub.rgba = sub_rgba;
                    gr_soft_raster_layer_range(
                        &sub, slot, i + 1u, pop_i, cur_xform, cstack, cdepth, nesting_depth + 1
                    );
                    if (lmode == GR_LAYER_MODE_BLUR && gr_is_finite(c->p1) && c->p1 > 0.5f) {
                        gr_soft_apply_box_blur(&sub, gr_minf(c->p1, 64.0f));
                    } else if (lmode == GR_LAYER_MODE_COLOR_MATRIX || lmode == GR_LAYER_MODE_FILTER_CHAIN) {
                        float sub_r[4];
                        size_t sub_off = 0u;
                        const uint8_t *ss = NULL;
                        size_t slen = 0u;
                        if (gr_extract_layer_radii4(slot, c, c->w, c->h, sub_r, &sub_off)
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
            i = (pop_i < end_idx) ? pop_i : end_idx;
        } else if (c->kind == GR_CMD_POP_LAYER) {
            break;
        } else {
            gr_soft_raster_cmd(dst, slot, c, cur_xform, cstack, cdepth);
        }
    }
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

    float radii[4];
    size_t r_off = 0u;
    if (!gr_extract_layer_radii4(slot, lc, lc->w, lc->h, radii, &r_off)) {
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    if (lmode == GR_LAYER_MODE_BACKDROP) {
        float r, g, b, a;
        unpack_rgba(lc->rgba, &r, &g, &b, &a);
        float nx, ny, nw, nh, nr[4];
        if (gr_mat_is_axis_aligned(xform)) {
            if (gr_mat_transform_rect_aa(xform, lc->x, lc->y, lc->w, lc->h, radii, &nx, &ny, &nw, &nh, nr)) {
                draw_glass4_raw(painter, nx, ny, nw, nh, nr, r, g, b, a);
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
        return push_idx; // Let children draw normally over the backdrop glass until POP_LAYER.
    }

    float opacity = gr_clampf(lc->p0, 0.0f, 1.0f);
    if (opacity <= 0.001f || pop_idx <= push_idx + 1u) {
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    float blur_pad = (lmode == GR_LAYER_MODE_BLUR && lc->p1 > 0.5f)
        ? gr_minf(lc->p1 * 1.5f + 2.0f, 64.0f)
        : 0.0f;
    float ax0, ay0, ax1, ay1;
    gr_mat_transform_aabb(
        xform,
        lc->x - blur_pad, lc->y - blur_pad,
        lc->w + 2.0f * blur_pad, lc->h + 2.0f * blur_pad,
        &ax0, &ay0, &ax1, &ay1
    );
    float lw = ax1 - ax0;
    float lh = ay1 - ay0;
    if (!gr_is_finite(lw) || !gr_is_finite(lh) || lw <= 0.0f || lh <= 0.0f) {
        return (pop_idx < slot->cmd_count) ? pop_idx : slot->cmd_count;
    }

    uint64_t key = gr_hash_cmd_range(slot, push_idx, pop_idx, xform, clips, clip_depth);
    key = gr_fnv1a_i32(key, 0x4C415952);
    GrRid tex = gr_layer_cache_find(key);
    if (!rid_valid(tex)) {
        float max_dim = gr_maxf(lw, lh);
        float sc = (max_dim > (float)GR_LAYER_MAX_DIM) ? ((float)GR_LAYER_MAX_DIM / max_dim) : 1.0f;
        int out_w = (int)(lw * sc + 0.5f);
        int out_h = (int)(lh * sc + 0.5f);
        if (out_w < 2) { out_w = 2; }
        if (out_h < 2) { out_h = 2; }
        if (out_w > GR_LAYER_MAX_DIM) { out_w = GR_LAYER_MAX_DIM; }
        if (out_h > GR_LAYER_MAX_DIM) { out_h = GR_LAYER_MAX_DIM; }

        float *fbuf = (float *)calloc((size_t)out_w * (size_t)out_h * 4u, sizeof(float));
        if (fbuf) {
            GrSoftBuf sb;
            sb.rgba = fbuf;
            sb.w = out_w;
            sb.h = out_h;
            sb.origin_x = ax0;
            sb.origin_y = ay0;
            sb.scale_x = (float)out_w / lw;
            sb.scale_y = (float)out_h / lh;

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
        g_gfx.api.Rdraw_image(painter, tex, ax0, ay0, lw, lh, 1.0f, 1.0f, 1.0f, opacity);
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
        if (tc->kind == GR_CMD_PUSH_CLIP) {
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
