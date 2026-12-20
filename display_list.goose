// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Standalone pure-Goose 2D DisplayList, TextMetrics, RavenLimits, and error
// types for goose-raven. `DisplayCmd` uses an exact 48-byte zero-padding
// C-ABI layout verified by `_Static_assert` in `shim/raven_bridge.c`.
//
// === DisplayCmd 48-byte layout ===
// Byte offset  Field         Type
// 0..4         kind          u32 (CMD_RECT..CMD_MASK_CONTENT_SPLIT)
// 4..8         flags         u32 (bit 2 aliased by cmd kind; see below)
// 8..24        x, y, w, h    f32[4]
// 24..32       p0, p1        f32[2]
// 32..36       rgba          u32
// 36..40       resource_id   u32
// 40..48       text_start/len u32[2] -> slice into DisplayList.text_buf
// ===
namespace raven;

import std;
import binary;

const CMD_RECT:               u32 = 1;
const CMD_RECT_OUTLINE:       u32 = 2;
const CMD_SHADOW:             u32 = 3;
const CMD_LINE:               u32 = 4;
const CMD_CIRCLE:             u32 = 5;
const CMD_TEXT:               u32 = 6;
const CMD_IMAGE:              u32 = 7;
const CMD_GLASS:              u32 = 8;
const CMD_PUSH_CLIP:          u32 = 9;
const CMD_POP_CLIP:           u32 = 10;
const CMD_PUSH_TRANSFORM:     u32 = 11;
const CMD_POP_TRANSFORM:      u32 = 12;
const CMD_PUSH_LAYER:         u32 = 13;
const CMD_POP_LAYER:          u32 = 14;
const CMD_GRADIENT:           u32 = 15;
const CMD_INSET_SHADOW:       u32 = 16;
const CMD_IMAGE_SUBRECT:      u32 = 17;
const CMD_PUSH_CLIP_PATH:     u32 = 18;
const CMD_MASK_CONTENT_SPLIT: u32 = 19;

// Invariant(display_cmd_flag_bit2): bit 2 (value 4) is shared between
// DL_FLAG_GRAD_RADIAL (CMD_GRADIENT) and DL_FLAG_SHADOW_CUTOUT (CMD_SHADOW);
// shim/raven_compositor.h decodes each only inside its matching opcode path.
// Cost: reading flags without checking DisplayCmd.kind misclassifies radial
// gradients as shadow cutouts or cutouts as radial gradients.
const DL_FLAG_FIXED:            u32 = 1;
const DL_FLAG_RADII4:           u32 = 2;
const DL_FLAG_GRAD_RADIAL:      u32 = 4;
const DL_FLAG_GRAD_REPEATING:   u32 = 8;
const DL_FLAG_GRAD_RADIAL_GEOM: u32 = 16;
const DL_FLAG_SHADOW_CUTOUT:    u32 = 4;
const DL_FLAG_RADII8:           u32 = 32;
const DL_FLAG_GRAD_CONIC:       u32 = 64;
const DL_FLAG_LAYER_MODE_MASK:  u32 = 0xFF00;

const LAYER_MODE_OPACITY:      u32 = 0;
const LAYER_MODE_BLUR:         u32 = 1;
const LAYER_MODE_COLOR_MATRIX: u32 = 2;
const LAYER_MODE_BACKDROP:     u32 = 3;
const LAYER_MODE_FILTER_CHAIN: u32 = 4;
const LAYER_MODE_BLEND:        u32 = 5;
const LAYER_MODE_ALPHA_MASK:   u32 = 6;

const CLIP_PATH_INSET:        u32 = 1;
const CLIP_PATH_CIRCLE:       u32 = 2;
const CLIP_PATH_ELLIPSE:      u32 = 3;
const CLIP_PATH_POLYGON:      u32 = 4;
const CLIP_FILL_NONZERO:      u32 = 0;
const CLIP_FILL_EVENODD:      u32 = 1;
const MAX_CLIP_POLYGON_VERTS: i64 = 32;

const BLEND_NORMAL:      u32 = 0;
const BLEND_MULTIPLY:    u32 = 1;
const BLEND_SCREEN:      u32 = 2;
const BLEND_OVERLAY:     u32 = 3;
const BLEND_DARKEN:      u32 = 4;
const BLEND_LIGHTEN:     u32 = 5;
const BLEND_COLOR_DODGE: u32 = 6;
const BLEND_COLOR_BURN:  u32 = 7;
const BLEND_HARD_LIGHT:  u32 = 8;
const BLEND_SOFT_LIGHT:  u32 = 9;
const BLEND_DIFFERENCE:  u32 = 10;
const BLEND_EXCLUSION:   u32 = 11;
const BLEND_HUE:         u32 = 12;
const BLEND_SATURATION:  u32 = 13;
const BLEND_COLOR:       u32 = 14;
const BLEND_LUMINOSITY:  u32 = 15;

const FILTER_OP_BLUR:        u32 = 1;
const FILTER_OP_GRAYSCALE:   u32 = 2;
const FILTER_OP_BRIGHTNESS:  u32 = 3;
const FILTER_OP_CONTRAST:    u32 = 4;
const FILTER_OP_INVERT:      u32 = 5;
const FILTER_OP_SEPIA:       u32 = 6;
const FILTER_OP_SATURATE:    u32 = 7;
const FILTER_OP_HUE_ROTATE:  u32 = 8;
const FILTER_OP_OPACITY:     u32 = 9;
const FILTER_OP_DROP_SHADOW: u32 = 10;
const MAX_FILTER_OPS:        i64 = 8;

const MAX_DISPLAY_CLIP_DEPTH:      u32 = 64;
const MAX_DISPLAY_TRANSFORM_DEPTH: u32 = 32;
const MAX_DISPLAY_LAYER_DEPTH:     u32 = 16;
const MAX_GRADIENT_STOPS:          i64 = 32;
const MAX_RGBA_BYTES:              i64 = 67108864;

enum GfxError {
    Ok,
    LibraryNotFound,
    SymbolMissing,
    AlreadyInitialized,
    NotInitialized,
    InitFailed,
    WindowFailed,
    LimitExceeded,
    InvalidArg,
    CaptureFailed,
}

struct RavenLimits {
    max_display_cmds:       u32 = 131072,
    max_display_text_bytes: u32 = 8388608,
    max_clip_depth:         u32 = MAX_DISPLAY_CLIP_DEPTH,
    max_transform_depth:    u32 = MAX_DISPLAY_TRANSFORM_DEPTH,
    max_layer_depth:        u32 = MAX_DISPLAY_LAYER_DEPTH,
}

struct CornerRadii {
    tl: f32 = 0.0,
    tr: f32 = 0.0,
    br: f32 = 0.0,
    bl: f32 = 0.0,
}

struct EllipticalRadii {
    tl_x: f32 = 0.0,
    tl_y: f32 = 0.0,
    tr_x: f32 = 0.0,
    tr_y: f32 = 0.0,
    br_x: f32 = 0.0,
    br_y: f32 = 0.0,
    bl_x: f32 = 0.0,
    bl_y: f32 = 0.0,
}

struct FilterOp {
    kind: u32 = 0,
    p0:   f32 = 0.0,
    p1:   f32 = 0.0,
    p2:   f32 = 0.0,
    rgba: u32 = 0,
}

struct GradientStop {
    pos:  f32 = 0.0,
    rgba: u32 = 0,
}

enum GradientKind {
    Linear,
    Radial,
    RepeatingLinear,
    RepeatingRadial,
    Conic,
    RepeatingConic,
}

struct Point2D {
    x: f32 = 0.0,
    y: f32 = 0.0,
}

struct RadialGradientGeom {
    cx:       f32  = 0.5,
    cy:       f32  = 0.5,
    rx:       f32  = 0.70710678,
    ry:       f32  = 0.70710678,
    explicit: bool = false,
}

struct Transform2D {
    a:  f32 = 1.0,
    b:  f32 = 0.0,
    c:  f32 = 0.0,
    d:  f32 = 1.0,
    tx: f32 = 0.0,
    ty: f32 = 0.0,
}

struct UvRect {
    u0: f32 = 0.0,
    v0: f32 = 0.0,
    u1: f32 = 1.0,
    v1: f32 = 1.0,
}

enum ShadowCutout {
    None,
    Interior,
}

// Exact 48-byte zero-padding C-ABI struct matching `GrDisplayCmd` in
// `shim/raven_bridge.c` (12 x 4-byte fields).
struct DisplayCmd {
    kind:        u32 = 0,
    flags:       u32 = 0,
    x:           f32 = 0.0,
    y:           f32 = 0.0,
    w:           f32 = 0.0,
    h:           f32 = 0.0,
    p0:          f32 = 0.0,
    p1:          f32 = 0.0,
    rgba:        u32 = 0,
    resource_id: u32 = 0,
    text_start:  u32 = 0,
    text_len:    u32 = 0,
}

root struct DisplayList {
    limits:          RavenLimits     = RavenLimits { .. },
    clip_depth:      u32             = 0,
    transform_depth: u32             = 0,
    layer_depth:     u32             = 0,
    cmds:            DisplayCmd[>..] = [],
    text_buf:        u8[>..]         = [],
}

struct TextMetrics {
    width_px:  f32  = 0.0,
    height_px: f32  = 0.0,
    ok:        bool = false,
}

fn gfx_error_from_code(code: i32) -> GfxError {
    if code == 0 { return GfxError.Ok; }
    if code == 1 { return GfxError.LibraryNotFound; }
    if code == 2 { return GfxError.SymbolMissing; }
    if code == 3 { return GfxError.AlreadyInitialized; }
    if code == 4 { return GfxError.NotInitialized; }
    if code == 5 { return GfxError.InitFailed; }
    if code == 6 { return GfxError.WindowFailed; }
    if code == 7 { return GfxError.LimitExceeded; }
    if code == 8 { return GfxError.InvalidArg; }
    return GfxError.CaptureFailed;
}

fn gfx_error_name(err: GfxError) -> const u8[:] {
    match err {
        Ok => { return "Ok"; },
        LibraryNotFound => { return "LibraryNotFound"; },
        SymbolMissing => { return "SymbolMissing"; },
        AlreadyInitialized => { return "AlreadyInitialized"; },
        NotInitialized => { return "NotInitialized"; },
        InitFailed => { return "InitFailed"; },
        WindowFailed => { return "WindowFailed"; },
        LimitExceeded => { return "LimitExceeded"; },
        InvalidArg => { return "InvalidArg"; },
        CaptureFailed => { return "CaptureFailed"; },
    }
}

fn rgba_buffer_valid(rgba: const u8[:], width: i32, height: i32) -> bool {
    guard width > 0 && height > 0 else { return false; }
    let pixels: i64 = (width as i64) * height;
    guard pixels <= MAX_RGBA_BYTES / 4 else { return false; }
    return rgba.len >= pixels * 4;
}

fn init_display_list(dl: DisplayList&, limits: RavenLimits = RavenLimits { .. }) {
    dl.limits = limits;
    dl.clip_depth = 0;
    dl.transform_depth = 0;
    dl.layer_depth = 0;
    if dl.cmds.len > 0 { dl.cmds.clear(); }
    if dl.text_buf.len > 0 { dl.text_buf.clear(); }
}

fn dl_clear(dl: DisplayList&) {
    dl.clip_depth = 0;
    dl.transform_depth = 0;
    dl.layer_depth = 0;
    if dl.cmds.len > 0 { dl.cmds.clear(); }
    if dl.text_buf.len > 0 { dl.text_buf.clear(); }
}

fn dl_is_finite_f32(v: f32) -> bool {
    return (binary::bits_of_f32(v) & 0x7F800000) != 0x7F800000;
}

fn dl_min_f32(a: f32, b: f32) -> f32 {
    return if a < b { a } else { b };
}

fn dl_max_f32(a: f32, b: f32) -> f32 {
    return if a > b { a } else { b };
}

fn dl_fabs_f32(v: f32) -> f32 {
    return if v < 0.0 { -v } else { v };
}

// Defense(corner_radii_clamp): rejects non-finite or non-positive box sizes and
// scales overlapping corner sums down per CSS Backgrounds & Borders Level 3.
// Cost: NaN or oversized radii leak into SDF shaders and flip corner math.
fn dl_clamp_radii(r: CornerRadii, w: f32, h: f32) -> CornerRadii, f32 {
    guard dl_is_finite_f32(w) && dl_is_finite_f32(h) && w > 0.0 && h > 0.0 else {
        return CornerRadii { .. }, 0.0;
    }
    var tl = if dl_is_finite_f32(r.tl) && r.tl > 0.0 { r.tl } else { 0.0 };
    var tr = if dl_is_finite_f32(r.tr) && r.tr > 0.0 { r.tr } else { 0.0 };
    var br = if dl_is_finite_f32(r.br) && r.br > 0.0 { r.br } else { 0.0 };
    var bl = if dl_is_finite_f32(r.bl) && r.bl > 0.0 { r.bl } else { 0.0 };

    // CSS Backgrounds & Borders Level 3 §5.5 overlapping corner reduction.
    var f: f32 = 1.0;
    if tl + tr > w { f = dl_min_f32(f, w / (tl + tr)); }
    if bl + br > w { f = dl_min_f32(f, w / (bl + br)); }
    if tl + bl > h { f = dl_min_f32(f, h / (tl + bl)); }
    if tr + br > h { f = dl_min_f32(f, h / (tr + br)); }
    if f < 1.0 {
        tl *= f;
        tr *= f;
        br *= f;
        bl *= f;
    }
    let mr = dl_max_f32(dl_max_f32(tl, tr), dl_max_f32(br, bl));
    return CornerRadii { tl: tl, tr: tr, br: br, bl: bl }, mr;
}

fn dl_radii_is_uniform(r: CornerRadii) -> bool {
    return dl_fabs_f32(r.tl - r.tr) <= 0.01
        && dl_fabs_f32(r.tl - r.br) <= 0.01
        && dl_fabs_f32(r.tl - r.bl) <= 0.01;
}

// Defense(sideband_overflow): checks max_display_cmds and guards text_buf growth
// via subtraction (len <= max_text - extra_bytes) before appending sideband.
// Cost: integer overflow or unbounded growth bypasses RavenLimits memory caps.
fn dl_reserve_sideband(dl: const DisplayList&, extra_bytes: i64) -> GfxError {
    let max_cmds: i64 = dl.limits.max_display_cmds;
    let max_text: i64 = dl.limits.max_display_text_bytes;
    guard dl.cmds.len < max_cmds else { return GfxError.LimitExceeded; }
    guard extra_bytes >= 0 && extra_bytes <= max_text && dl.text_buf.len <= max_text - extra_bytes
    else {
        return GfxError.LimitExceeded;
    }
    return GfxError.Ok;
}

fn dl_append_radii4(buf: u8[>..]&, r: CornerRadii) {
    binary::write_f32le(buf, r.tl);
    binary::write_f32le(buf, r.tr);
    binary::write_f32le(buf, r.br);
    binary::write_f32le(buf, r.bl);
}

fn dl_radii8_from_radii4(r: CornerRadii) -> EllipticalRadii {
    return EllipticalRadii {
        tl_x: r.tl, tl_y: r.tl, tr_x: r.tr, tr_y: r.tr,
        br_x: r.br, br_y: r.br, bl_x: r.bl, bl_y: r.bl,
    };
}

fn dl_radii8_to_radii4(r: EllipticalRadii) -> CornerRadii {
    return CornerRadii { tl: r.tl_x, tr: r.tr_x, br: r.br_x, bl: r.bl_x };
}

fn dl_radii8_is_circular(r: EllipticalRadii) -> bool {
    return dl_fabs_f32(r.tl_x - r.tl_y) <= 0.01
        && dl_fabs_f32(r.tr_x - r.tr_y) <= 0.01
        && dl_fabs_f32(r.br_x - r.br_y) <= 0.01
        && dl_fabs_f32(r.bl_x - r.bl_y) <= 0.01;
}

fn dl_clamp_corner_pair(rx_in: f32, ry_in: f32) -> f32, f32 {
    let rx = if dl_is_finite_f32(rx_in) && rx_in > 0.0 { rx_in } else { 0.0 };
    let ry = if dl_is_finite_f32(ry_in) && ry_in > 0.0 { ry_in } else { 0.0 };
    if rx <= 0.0 || ry <= 0.0 { return 0.0, 0.0; }
    return rx, ry;
}

fn dl_clamp_radii8(r: EllipticalRadii, w: f32, h: f32) -> EllipticalRadii, f32 {
    guard dl_is_finite_f32(w) && dl_is_finite_f32(h) && w > 0.0 && h > 0.0 else {
        return EllipticalRadii { .. }, 0.0;
    }
    var tl_x, tl_y = dl_clamp_corner_pair(r.tl_x, r.tl_y);
    var tr_x, tr_y = dl_clamp_corner_pair(r.tr_x, r.tr_y);
    var br_x, br_y = dl_clamp_corner_pair(r.br_x, r.br_y);
    var bl_x, bl_y = dl_clamp_corner_pair(r.bl_x, r.bl_y);
    var f: f32 = 1.0;
    if tl_x + tr_x > w { f = dl_min_f32(f, w / (tl_x + tr_x)); }
    if bl_x + br_x > w { f = dl_min_f32(f, w / (bl_x + br_x)); }
    if tl_y + bl_y > h { f = dl_min_f32(f, h / (tl_y + bl_y)); }
    if tr_y + br_y > h { f = dl_min_f32(f, h / (tr_y + br_y)); }
    if f < 1.0 {
        tl_x *= f; tl_y *= f; tr_x *= f; tr_y *= f;
        br_x *= f; br_y *= f; bl_x *= f; bl_y *= f;
    }
    let m0 = dl_max_f32(dl_max_f32(tl_x, tl_y), dl_max_f32(tr_x, tr_y));
    let m1 = dl_max_f32(dl_max_f32(br_x, br_y), dl_max_f32(bl_x, bl_y));
    let out = EllipticalRadii {
        tl_x: tl_x, tl_y: tl_y, tr_x: tr_x, tr_y: tr_y,
        br_x: br_x, br_y: br_y, bl_x: bl_x, bl_y: bl_y,
    };
    return out, dl_max_f32(m0, m1);
}

fn dl_append_radii8(buf: u8[>..]&, r: EllipticalRadii) {
    binary::write_f32le(buf, r.tl_x);
    binary::write_f32le(buf, r.tl_y);
    binary::write_f32le(buf, r.tr_x);
    binary::write_f32le(buf, r.tr_y);
    binary::write_f32le(buf, r.br_x);
    binary::write_f32le(buf, r.br_y);
    binary::write_f32le(buf, r.bl_x);
    binary::write_f32le(buf, r.bl_y);
}

fn dl_filter_ops_valid(ops: const FilterOp[:]) -> bool {
    guard ops.len >= 0 && ops.len <= MAX_FILTER_OPS else { return false; }
    for i in 0..ops.len {
        let op = ops[i];
        guard op.kind >= FILTER_OP_BLUR && op.kind <= FILTER_OP_DROP_SHADOW
            && dl_is_finite_f32(op.p0) && dl_is_finite_f32(op.p1) && dl_is_finite_f32(op.p2)
        else {
            return false;
        }
        if op.kind == FILTER_OP_DROP_SHADOW && op.p2 < 0.0 {
            return false;
        }
    }
    return true;
}

fn dl_filter_ops_sideband_bytes(ops: const FilterOp[:]) -> i64 {
    if ops.len == 0 { return 0; }
    var total: i64 = 4;
    for i in 0..ops.len {
        total += if ops[i].kind == FILTER_OP_DROP_SHADOW { 20 } else { 16 };
    }
    return total;
}

fn dl_append_filter_ops(buf: u8[>..]&, ops: const FilterOp[:]) {
    buf.push(ops.len as! u8);
    buf.push(0);
    buf.push(0);
    buf.push(0);
    for i in 0..ops.len {
        let op = ops[i];
        binary::write_u32le(buf, op.kind);
        binary::write_f32le(buf, op.p0);
        binary::write_f32le(buf, op.p1);
        binary::write_f32le(buf, op.p2);
        if op.kind == FILTER_OP_DROP_SHADOW {
            binary::write_u32le(buf, op.rgba);
        }
    }
}

fn dl_layer_radii_meta(r: EllipticalRadii, w: f32, h: f32) -> EllipticalRadii, u32, i64 {
    let cr, mr = dl_clamp_radii8(r, w, h);
    if mr <= 0.0 { return cr, 0, 0; }
    if dl_radii8_is_circular(cr) { return cr, DL_FLAG_RADII4, 16; }
    return cr, DL_FLAG_RADII8, 32;
}

fn dl_append_layer_radii(buf: u8[>..]&, cr: EllipticalRadii, rflag: u32) {
    if rflag == DL_FLAG_RADII4 {
        dl_append_radii4(buf, dl_radii8_to_radii4(cr));
    } else if rflag == DL_FLAG_RADII8 {
        dl_append_radii8(buf, cr);
    }
}

fn dl_scale_rgba_alpha(rgba: u32, opacity: f32) -> u32 {
    if opacity >= 0.999 { return rgba; }
    if opacity <= 0.001 { return rgba & 0xFFFFFF00; }
    var a = (rgba & 0xFF) * opacity + 0.5;
    if a < 0.0 { a = 0.0; }
    if a > 255.0 { a = 255.0; }
    return (rgba & 0xFFFFFF00) | (a as! u32);
}

fn dl_push_cmd(dl: DisplayList&, cmd: DisplayCmd) -> GfxError {
    let max_cmds: i64 = dl.limits.max_display_cmds;
    guard dl.cmds.len < max_cmds else { return GfxError.LimitExceeded; }
    dl.cmds.push(cmd);
    return GfxError.Ok;
}

fn dl_push_rect(
    dl:     DisplayList&,
    x:      f32,
    y:      f32,
    w:      f32,
    h:      f32,
    radius: f32,
    rgba:   u32,
) -> GfxError {
    return dl_push_cmd(dl, DisplayCmd {
        kind: CMD_RECT,
        x:    x,
        y:    y,
        w:    w,
        h:    h,
        p0:   radius,
        rgba: rgba,
    });
}

fn dl_push_rect_outline(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    radius:    f32,
    thickness: f32,
    rgba:      u32,
) -> GfxError {
    return dl_push_cmd(dl, DisplayCmd {
        kind: CMD_RECT_OUTLINE,
        x:    x,
        y:    y,
        w:    w,
        h:    h,
        p0:   radius,
        p1:   thickness,
        rgba: rgba,
    });
}

fn dl_push_shadow(
    dl:     DisplayList&,
    x:      f32,
    y:      f32,
    w:      f32,
    h:      f32,
    radius: f32,
    blur:   f32,
    rgba:   u32,
) -> GfxError {
    return dl_push_cmd(dl, DisplayCmd {
        kind: CMD_SHADOW,
        x:    x,
        y:    y,
        w:    w,
        h:    h,
        p0:   radius,
        p1:   blur,
        rgba: rgba,
    });
}

fn dl_push_line(
    dl:        DisplayList&,
    x0:        f32,
    y0:        f32,
    x1:        f32,
    y1:        f32,
    thickness: f32,
    rgba:      u32,
) -> GfxError {
    return dl_push_cmd(dl, DisplayCmd {
        kind: CMD_LINE,
        x:    x0,
        y:    y0,
        w:    x1,
        h:    y1,
        p1:   thickness,
        rgba: rgba,
    });
}

fn dl_push_circle(
    dl:     DisplayList&,
    cx:     f32,
    cy:     f32,
    radius: f32,
    rgba:   u32,
) -> GfxError {
    return dl_push_cmd(dl, DisplayCmd {
        kind: CMD_CIRCLE,
        x:    cx,
        y:    cy,
        p0:   radius,
        rgba: rgba,
    });
}

fn dl_push_text(
    dl:      DisplayList&,
    font_id: u32,
    size_px: f32,
    x:       f32,
    y:       f32,
    text:    const u8[:],
    rgba:    u32,
) -> GfxError {
    let max_cmds: i64 = dl.limits.max_display_cmds;
    let max_text: i64 = dl.limits.max_display_text_bytes;
    guard dl.cmds.len < max_cmds else { return GfxError.LimitExceeded; }
    guard text.len <= max_text && dl.text_buf.len <= max_text - text.len else {
        return GfxError.LimitExceeded;
    }
    let start = dl.text_buf.len as! u32;
    if text.len > 0 { dl.text_buf.append(text); }
    dl.cmds.push(DisplayCmd {
        kind:        CMD_TEXT,
        x:           x,
        y:           y,
        p1:          size_px,
        rgba:        rgba,
        resource_id: font_id,
        text_start:  start,
        text_len:    text.len as! u32,
    });
    return GfxError.Ok;
}

fn dl_push_image(
    dl:        DisplayList&,
    tex_id:    u32,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    tint_rgba: u32 = 0xFFFFFFFF,
) -> GfxError {
    return dl_push_cmd(dl, DisplayCmd {
        kind:        CMD_IMAGE,
        x:           x,
        y:           y,
        w:           w,
        h:           h,
        rgba:        tint_rgba,
        resource_id: tex_id,
    });
}

fn dl_push_glass(
    dl:     DisplayList&,
    x:      f32,
    y:      f32,
    w:      f32,
    h:      f32,
    radius: f32,
    rgba:   u32,
) -> GfxError {
    return dl_push_cmd(dl, DisplayCmd {
        kind: CMD_GLASS,
        x:    x,
        y:    y,
        w:    w,
        h:    h,
        p0:   radius,
        rgba: rgba,
    });
}

fn dl_push_clip(
    dl:     DisplayList&,
    x:      f32,
    y:      f32,
    w:      f32,
    h:      f32,
    radius: f32 = 0.0,
) -> GfxError {
    let cap_depth = if dl.limits.max_clip_depth < MAX_DISPLAY_CLIP_DEPTH {
        dl.limits.max_clip_depth
    } else {
        MAX_DISPLAY_CLIP_DEPTH
    };
    guard dl.clip_depth < cap_depth else {
        return GfxError.LimitExceeded;
    }
    var r = if radius > 0.0 { radius } else { 0.0 };
    let min_dim = if w < h { w } else { h };
    let max_r = if min_dim > 0.0 { min_dim * 0.5 } else { 0.0 };
    if r > max_r { r = max_r; }
    let err = dl_push_cmd(dl, DisplayCmd {
        kind: CMD_PUSH_CLIP,
        x:    x,
        y:    y,
        w:    w,
        h:    h,
        p0:   r,
    });
    guard err == GfxError.Ok else { return err; }
    dl.clip_depth += 1;
    return GfxError.Ok;
}

fn dl_pop_clip(dl: DisplayList&) -> GfxError {
    if dl.clip_depth == 0 { return GfxError.Ok; }
    let err = dl_push_cmd(dl, DisplayCmd { kind: CMD_POP_CLIP });
    guard err == GfxError.Ok else { return err; }
    dl.clip_depth -= 1;
    return GfxError.Ok;
}

fn dl_balance_clips(dl: DisplayList&) -> GfxError {
    while dl.clip_depth > 0 {
        let err = dl_pop_clip(dl);
        guard err == GfxError.Ok else { return err; }
    }
    return GfxError.Ok;
}

fn dl_push_rect_radii(
    dl:    DisplayList&,
    x:     f32,
    y:     f32,
    w:     f32,
    h:     f32,
    radii: CornerRadii,
    rgba:  u32,
) -> GfxError {
    let cr, mr = dl_clamp_radii(radii, w, h);
    if dl_radii_is_uniform(cr) {
        return dl_push_rect(dl, x, y, w, h, cr.tl, rgba);
    }
    let rerr = dl_reserve_sideband(dl, 16);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii4(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_RECT,
        flags:      DL_FLAG_RADII4,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        rgba:       rgba,
        text_start: start,
        text_len:   16,
    });
    return GfxError.Ok;
}

fn dl_push_rect_outline_radii(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    radii:     CornerRadii,
    thickness: f32,
    rgba:      u32,
) -> GfxError {
    let cr, mr = dl_clamp_radii(radii, w, h);
    if dl_radii_is_uniform(cr) {
        return dl_push_rect_outline(dl, x, y, w, h, cr.tl, thickness, rgba);
    }
    let rerr = dl_reserve_sideband(dl, 16);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii4(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_RECT_OUTLINE,
        flags:      DL_FLAG_RADII4,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        p1:         thickness,
        rgba:       rgba,
        text_start: start,
        text_len:   16,
    });
    return GfxError.Ok;
}

fn dl_push_shadow_ex(
    dl:     DisplayList&,
    x:      f32,
    y:      f32,
    w:      f32,
    h:      f32,
    radii:  CornerRadii,
    blur:   f32,
    rgba:   u32,
    cutout: ShadowCutout = ShadowCutout.None,
) -> GfxError {
    let cr, mr = dl_clamp_radii(radii, w, h);
    let cut_flag: u32 = match cutout {
        None => 0,
        Interior => DL_FLAG_SHADOW_CUTOUT,
    };
    if dl_radii_is_uniform(cr) {
        return dl_push_cmd(dl, DisplayCmd {
            kind:  CMD_SHADOW,
            flags: cut_flag,
            x:     x,
            y:     y,
            w:     w,
            h:     h,
            p0:    cr.tl,
            p1:    blur,
            rgba:  rgba,
        });
    }
    let rerr = dl_reserve_sideband(dl, 16);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii4(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_SHADOW,
        flags:      cut_flag | DL_FLAG_RADII4,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        p1:         blur,
        rgba:       rgba,
        text_start: start,
        text_len:   16,
    });
    return GfxError.Ok;
}

fn dl_push_glass_radii(
    dl:    DisplayList&,
    x:     f32,
    y:     f32,
    w:     f32,
    h:     f32,
    radii: CornerRadii,
    rgba:  u32,
) -> GfxError {
    let cr, mr = dl_clamp_radii(radii, w, h);
    if dl_radii_is_uniform(cr) {
        return dl_push_glass(dl, x, y, w, h, cr.tl, rgba);
    }
    let rerr = dl_reserve_sideband(dl, 16);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii4(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_GLASS,
        flags:      DL_FLAG_RADII4,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        rgba:       rgba,
        text_start: start,
        text_len:   16,
    });
    return GfxError.Ok;
}

fn dl_push_rounded_clip(
    dl:    DisplayList&,
    x:     f32,
    y:     f32,
    w:     f32,
    h:     f32,
    radii: CornerRadii,
) -> GfxError {
    let cr, mr = dl_clamp_radii(radii, w, h);
    if dl_radii_is_uniform(cr) {
        return dl_push_clip(dl, x, y, w, h, cr.tl);
    }
    let cap_depth = if dl.limits.max_clip_depth < MAX_DISPLAY_CLIP_DEPTH {
        dl.limits.max_clip_depth
    } else {
        MAX_DISPLAY_CLIP_DEPTH
    };
    guard dl.clip_depth < cap_depth else {
        return GfxError.LimitExceeded;
    }
    let rerr = dl_reserve_sideband(dl, 16);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii4(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_CLIP,
        flags:      DL_FLAG_RADII4,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        text_start: start,
        text_len:   16,
    });
    dl.clip_depth += 1;
    return GfxError.Ok;
}

fn dl_gradient_flags(kind: GradientKind) -> u32 {
    match kind {
        Linear => { return 0; },
        Radial => { return DL_FLAG_GRAD_RADIAL; },
        RepeatingLinear => { return DL_FLAG_GRAD_REPEATING; },
        RepeatingRadial => { return DL_FLAG_GRAD_RADIAL | DL_FLAG_GRAD_REPEATING; },
        Conic => { return DL_FLAG_GRAD_CONIC; },
        RepeatingConic => { return DL_FLAG_GRAD_CONIC | DL_FLAG_GRAD_REPEATING; },
    }
}

fn dl_gradient_stops_valid(stops: const GradientStop[:]) -> bool {
    guard stops.len >= 2 && stops.len <= MAX_GRADIENT_STOPS else { return false; }
    for i in 0..stops.len {
        guard dl_is_finite_f32(stops[i].pos) else { return false; }
    }
    return true;
}

fn dl_append_gradient_stops(buf: u8[>..]&, stops: const GradientStop[:]) {
    buf.push(stops.len as! u8);
    buf.push(0);
    buf.push(0);
    buf.push(0);
    for i in 0..stops.len {
        binary::write_f32le(buf, stops[i].pos);
        binary::write_u32le(buf, stops[i].rgba);
    }
}

fn dl_push_gradient(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    kind:      GradientKind,
    angle_deg: f32,
    radii:     CornerRadii,
    stops:     const GradientStop[:],
    opacity:   f32                = 1.0,
    radial:    RadialGradientGeom = RadialGradientGeom { .. },
) -> GfxError {
    guard dl_gradient_stops_valid(stops) else { return GfxError.InvalidArg; }
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(angle_deg) && dl_is_finite_f32(opacity)
    else {
        return GfxError.InvalidArg;
    }
    let cr, mr = dl_clamp_radii(radii, w, h);
    let uniform = dl_radii_is_uniform(cr);
    var gflags = dl_gradient_flags(kind);
    let use_rgeom = (gflags & (DL_FLAG_GRAD_RADIAL | DL_FLAG_GRAD_CONIC)) != 0 && radial.explicit;
    if use_rgeom {
        guard dl_is_finite_f32(radial.cx) && dl_is_finite_f32(radial.cy)
            && dl_is_finite_f32(radial.rx) && dl_is_finite_f32(radial.ry)
            && radial.rx > 0.0 && radial.ry > 0.0
        else {
            return GfxError.InvalidArg;
        }
        gflags |= DL_FLAG_GRAD_RADIAL_GEOM;
    }
    if !uniform { gflags |= DL_FLAG_RADII4; }

    let fast_2stop = stops.len == 2
        && dl_fabs_f32(stops[0].pos) <= 0.0001
        && dl_fabs_f32(stops[1].pos - 1.0) <= 0.0001;
    let extra: i64 = (if !uniform { 16 } else { 0 })
        + (if use_rgeom { 16 } else { 0 })
        + (if fast_2stop { 0 } else { 4 + stops.len * 8 });
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }

    let start = if extra > 0 { dl.text_buf.len as! u32 } else { 0 };
    if !uniform { dl_append_radii4(dl.text_buf, cr); }
    if use_rgeom {
        binary::write_f32le(dl.text_buf, radial.cx);
        binary::write_f32le(dl.text_buf, radial.cy);
        binary::write_f32le(dl.text_buf, radial.rx);
        binary::write_f32le(dl.text_buf, radial.ry);
    }
    var cmd_rgba: u32 = dl_scale_rgba_alpha(0xFFFFFFFF, opacity);
    var cmd_res:  u32 = 0;
    if fast_2stop {
        cmd_rgba = dl_scale_rgba_alpha(stops[0].rgba, opacity);
        cmd_res = dl_scale_rgba_alpha(stops[1].rgba, opacity);
    } else {
        dl_append_gradient_stops(dl.text_buf, stops);
    }
    dl.cmds.push(DisplayCmd {
        kind:        CMD_GRADIENT,
        flags:       gflags,
        x:           x,
        y:           y,
        w:           w,
        h:           h,
        p0:          if uniform { cr.tl } else { mr },
        p1:          angle_deg,
        rgba:        cmd_rgba,
        resource_id: cmd_res,
        text_start:  start,
        text_len:    extra as! u32,
    });
    return GfxError.Ok;
}

fn dl_push_inset_shadow(
    dl:     DisplayList&,
    x:      f32,
    y:      f32,
    w:      f32,
    h:      f32,
    radii:  CornerRadii,
    ox:     f32,
    oy:     f32,
    blur:   f32,
    spread: f32,
    rgba:   u32,
) -> GfxError {
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(ox) && dl_is_finite_f32(oy) && dl_is_finite_f32(blur)
        && dl_is_finite_f32(spread)
    else {
        return GfxError.InvalidArg;
    }
    let cr, mr = dl_clamp_radii(radii, w, h);
    let uniform = dl_radii_is_uniform(cr);
    let need_geom = ox != 0.0 || oy != 0.0 || spread != 0.0;
    let extra: i64 = (if !uniform { 16 } else { 0 }) + (if need_geom { 12 } else { 0 });
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }

    let start = if extra > 0 { dl.text_buf.len as! u32 } else { 0 };
    if !uniform { dl_append_radii4(dl.text_buf, cr); }
    if need_geom {
        binary::write_f32le(dl.text_buf, ox);
        binary::write_f32le(dl.text_buf, oy);
        binary::write_f32le(dl.text_buf, spread);
    }
    dl.cmds.push(DisplayCmd {
        kind:       CMD_INSET_SHADOW,
        flags:      if !uniform { DL_FLAG_RADII4 } else { 0 },
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         if uniform { cr.tl } else { mr },
        p1:         if blur > 0.0 { blur } else { 0.0 },
        rgba:       rgba,
        text_start: start,
        text_len:   extra as! u32,
    });
    return GfxError.Ok;
}

fn dl_push_transform(dl: DisplayList&, m: Transform2D) -> GfxError {
    guard dl_is_finite_f32(m.a) && dl_is_finite_f32(m.b) && dl_is_finite_f32(m.c)
        && dl_is_finite_f32(m.d) && dl_is_finite_f32(m.tx) && dl_is_finite_f32(m.ty)
    else {
        return GfxError.InvalidArg;
    }
    let cap_depth = if dl.limits.max_transform_depth < MAX_DISPLAY_TRANSFORM_DEPTH {
        dl.limits.max_transform_depth
    } else {
        MAX_DISPLAY_TRANSFORM_DEPTH
    };
    guard dl.transform_depth < cap_depth else { return GfxError.LimitExceeded; }
    let err = dl_push_cmd(dl, DisplayCmd {
        kind: CMD_PUSH_TRANSFORM,
        x:    m.a,
        y:    m.b,
        w:    m.c,
        h:    m.d,
        p0:   m.tx,
        p1:   m.ty,
    });
    guard err == GfxError.Ok else { return err; }
    dl.transform_depth += 1;
    return GfxError.Ok;
}

fn dl_pop_transform(dl: DisplayList&) -> GfxError {
    if dl.transform_depth == 0 { return GfxError.Ok; }
    let err = dl_push_cmd(dl, DisplayCmd { kind: CMD_POP_TRANSFORM });
    guard err == GfxError.Ok else { return err; }
    dl.transform_depth -= 1;
    return GfxError.Ok;
}

fn dl_balance_transforms(dl: DisplayList&) -> GfxError {
    while dl.transform_depth > 0 {
        let err = dl_pop_transform(dl);
        guard err == GfxError.Ok else { return err; }
    }
    return GfxError.Ok;
}

fn dl_push_layer(
    dl:      DisplayList&,
    x:       f32,
    y:       f32,
    w:       f32,
    h:       f32,
    opacity: f32         = 1.0,
    mode:    u32         = LAYER_MODE_OPACITY,
    param:   f32         = 0.0,
    rgba:    u32         = 0xFFFFFFFF,
    radii:   CornerRadii = CornerRadii { .. },
) -> GfxError {
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(opacity) && dl_is_finite_f32(param)
    else {
        return GfxError.InvalidArg;
    }
    let cap_depth = if dl.limits.max_layer_depth < MAX_DISPLAY_LAYER_DEPTH {
        dl.limits.max_layer_depth
    } else {
        MAX_DISPLAY_LAYER_DEPTH
    };
    guard dl.layer_depth < cap_depth else { return GfxError.LimitExceeded; }
    let cr, mr = dl_clamp_radii(radii, w, h);
    let has_r = mr > 0.0;
    let extra: i64 = if has_r { 16 } else { 0 };
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }

    let start = if has_r { dl.text_buf.len as! u32 } else { 0 };
    if has_r { dl_append_radii4(dl.text_buf, cr); }
    var op = opacity;
    if op < 0.0 { op = 0.0; }
    if op > 1.0 { op = 1.0; }
    let lflags: u32 = ((mode & 0xFF) << 8) | (if has_r { DL_FLAG_RADII4 } else { 0 });
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_LAYER,
        flags:      lflags,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         op,
        p1:         param,
        rgba:       rgba,
        text_start: start,
        text_len:   extra as! u32,
    });
    dl.layer_depth += 1;
    return GfxError.Ok;
}

fn dl_pop_layer(dl: DisplayList&) -> GfxError {
    if dl.layer_depth == 0 { return GfxError.Ok; }
    let err = dl_push_cmd(dl, DisplayCmd { kind: CMD_POP_LAYER });
    guard err == GfxError.Ok else { return err; }
    dl.layer_depth -= 1;
    return GfxError.Ok;
}

fn dl_balance_layers(dl: DisplayList&) -> GfxError {
    while dl.layer_depth > 0 {
        let err = dl_pop_layer(dl);
        guard err == GfxError.Ok else { return err; }
    }
    return GfxError.Ok;
}

fn dl_push_image_subrect(
    dl:        DisplayList&,
    tex_id:    u32,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    uv:        UvRect,
    tint_rgba: u32 = 0xFFFFFFFF,
) -> GfxError {
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(uv.u0) && dl_is_finite_f32(uv.v0)
        && dl_is_finite_f32(uv.u1) && dl_is_finite_f32(uv.v1)
        && uv.u0 >= 0.0 && uv.u1 <= 1.0 && uv.u0 < uv.u1
        && uv.v0 >= 0.0 && uv.v1 <= 1.0 && uv.v0 < uv.v1
    else {
        return GfxError.InvalidArg;
    }
    let rerr = dl_reserve_sideband(dl, 16);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    binary::write_f32le(dl.text_buf, uv.u0);
    binary::write_f32le(dl.text_buf, uv.v0);
    binary::write_f32le(dl.text_buf, uv.u1);
    binary::write_f32le(dl.text_buf, uv.v1);
    dl.cmds.push(DisplayCmd {
        kind:        CMD_IMAGE_SUBRECT,
        x:           x,
        y:           y,
        w:           w,
        h:           h,
        rgba:        tint_rgba,
        resource_id: tex_id,
        text_start:  start,
        text_len:    16,
    });
    return GfxError.Ok;
}

fn dl_push_rect_radii8(
    dl:    DisplayList&,
    x:     f32,
    y:     f32,
    w:     f32,
    h:     f32,
    radii: EllipticalRadii,
    rgba:  u32,
) -> GfxError {
    let cr, mr = dl_clamp_radii8(radii, w, h);
    if dl_radii8_is_circular(cr) {
        return dl_push_rect_radii(dl, x, y, w, h, dl_radii8_to_radii4(cr), rgba);
    }
    let rerr = dl_reserve_sideband(dl, 32);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii8(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_RECT,
        flags:      DL_FLAG_RADII8,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        rgba:       rgba,
        text_start: start,
        text_len:   32,
    });
    return GfxError.Ok;
}

fn dl_push_rect_outline_radii8(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    radii:     EllipticalRadii,
    thickness: f32,
    rgba:      u32,
) -> GfxError {
    let cr, mr = dl_clamp_radii8(radii, w, h);
    if dl_radii8_is_circular(cr) {
        return dl_push_rect_outline_radii(dl, x, y, w, h, dl_radii8_to_radii4(cr), thickness, rgba);
    }
    let rerr = dl_reserve_sideband(dl, 32);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii8(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_RECT_OUTLINE,
        flags:      DL_FLAG_RADII8,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        p1:         thickness,
        rgba:       rgba,
        text_start: start,
        text_len:   32,
    });
    return GfxError.Ok;
}

fn dl_push_shadow_radii8(
    dl:     DisplayList&,
    x:      f32,
    y:      f32,
    w:      f32,
    h:      f32,
    radii:  EllipticalRadii,
    blur:   f32,
    rgba:   u32,
    cutout: ShadowCutout = ShadowCutout.None,
) -> GfxError {
    let cr, mr = dl_clamp_radii8(radii, w, h);
    if dl_radii8_is_circular(cr) {
        return dl_push_shadow_ex(dl, x, y, w, h, dl_radii8_to_radii4(cr), blur, rgba, cutout);
    }
    let cut_flag: u32 = match cutout {
        None => 0,
        Interior => DL_FLAG_SHADOW_CUTOUT,
    };
    let rerr = dl_reserve_sideband(dl, 32);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii8(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_SHADOW,
        flags:      cut_flag | DL_FLAG_RADII8,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        p1:         blur,
        rgba:       rgba,
        text_start: start,
        text_len:   32,
    });
    return GfxError.Ok;
}

fn dl_push_shadow_cutout(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    radii:     EllipticalRadii,
    blur:      f32,
    rgba:      u32,
    cut_x:     f32,
    cut_y:     f32,
    cut_w:     f32,
    cut_h:     f32,
    cut_radii: EllipticalRadii = EllipticalRadii { .. },
) -> GfxError {
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(blur) && dl_is_finite_f32(cut_x) && dl_is_finite_f32(cut_y)
        && dl_is_finite_f32(cut_w) && dl_is_finite_f32(cut_h) && cut_w >= 0.0 && cut_h >= 0.0
    else {
        return GfxError.InvalidArg;
    }
    let cr, mr = dl_clamp_radii8(radii, w, h);
    let ccr, _ = dl_clamp_radii8(cut_radii, cut_w, cut_h);
    let circ = dl_radii8_is_circular(cr);
    let r4 = dl_radii8_to_radii4(cr);
    let uni = circ && dl_radii_is_uniform(r4);
    let rflag:  u32 = if uni { 0 } else if circ { DL_FLAG_RADII4 } else { DL_FLAG_RADII8 };
    let rbytes: i64 = if uni { 0 } else if circ { 16 } else { 32 };
    let extra = rbytes + 48;
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_layer_radii(dl.text_buf, cr, rflag);
    binary::write_f32le(dl.text_buf, cut_x);
    binary::write_f32le(dl.text_buf, cut_y);
    binary::write_f32le(dl.text_buf, cut_w);
    binary::write_f32le(dl.text_buf, cut_h);
    dl_append_radii8(dl.text_buf, ccr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_SHADOW,
        flags:      DL_FLAG_SHADOW_CUTOUT | rflag,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         if uni { r4.tl } else { mr },
        p1:         if blur > 0.0 { blur } else { 0.0 },
        rgba:       rgba,
        text_start: start,
        text_len:   extra as! u32,
    });
    return GfxError.Ok;
}

fn dl_push_inset_shadow_radii8(
    dl:     DisplayList&,
    x:      f32,
    y:      f32,
    w:      f32,
    h:      f32,
    radii:  EllipticalRadii,
    ox:     f32,
    oy:     f32,
    blur:   f32,
    spread: f32,
    rgba:   u32,
) -> GfxError {
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(ox) && dl_is_finite_f32(oy) && dl_is_finite_f32(blur)
        && dl_is_finite_f32(spread)
    else {
        return GfxError.InvalidArg;
    }
    let cr, mr = dl_clamp_radii8(radii, w, h);
    if dl_radii8_is_circular(cr) {
        return dl_push_inset_shadow(dl, x, y, w, h, dl_radii8_to_radii4(cr), ox, oy, blur, spread, rgba);
    }
    let need_geom = ox != 0.0 || oy != 0.0 || spread != 0.0;
    let extra: i64 = 32 + (if need_geom { 12 } else { 0 });
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii8(dl.text_buf, cr);
    if need_geom {
        binary::write_f32le(dl.text_buf, ox);
        binary::write_f32le(dl.text_buf, oy);
        binary::write_f32le(dl.text_buf, spread);
    }
    dl.cmds.push(DisplayCmd {
        kind:       CMD_INSET_SHADOW,
        flags:      DL_FLAG_RADII8,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        p1:         if blur > 0.0 { blur } else { 0.0 },
        rgba:       rgba,
        text_start: start,
        text_len:   extra as! u32,
    });
    return GfxError.Ok;
}

fn dl_push_gradient_radii8(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    kind:      GradientKind,
    angle_deg: f32,
    radii:     EllipticalRadii,
    stops:     const GradientStop[:],
    opacity:   f32                = 1.0,
    radial:    RadialGradientGeom = RadialGradientGeom { .. },
) -> GfxError {
    guard dl_gradient_stops_valid(stops) else { return GfxError.InvalidArg; }
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(angle_deg) && dl_is_finite_f32(opacity)
    else {
        return GfxError.InvalidArg;
    }
    let cr, mr = dl_clamp_radii8(radii, w, h);
    if dl_radii8_is_circular(cr) {
        return dl_push_gradient(
            dl, x, y, w, h, kind, angle_deg, dl_radii8_to_radii4(cr), stops, opacity, radial,
        );
    }
    var gflags = dl_gradient_flags(kind) | DL_FLAG_RADII8;
    let use_rgeom = (gflags & (DL_FLAG_GRAD_RADIAL | DL_FLAG_GRAD_CONIC)) != 0 && radial.explicit;
    if use_rgeom {
        guard dl_is_finite_f32(radial.cx) && dl_is_finite_f32(radial.cy)
            && dl_is_finite_f32(radial.rx) && dl_is_finite_f32(radial.ry)
            && radial.rx > 0.0 && radial.ry > 0.0
        else {
            return GfxError.InvalidArg;
        }
        gflags |= DL_FLAG_GRAD_RADIAL_GEOM;
    }
    let fast_2stop = stops.len == 2
        && dl_fabs_f32(stops[0].pos) <= 0.0001
        && dl_fabs_f32(stops[1].pos - 1.0) <= 0.0001;
    let extra: i64 = 32
        + (if use_rgeom { 16 } else { 0 })
        + (if fast_2stop { 0 } else { 4 + stops.len * 8 });
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii8(dl.text_buf, cr);
    if use_rgeom {
        binary::write_f32le(dl.text_buf, radial.cx);
        binary::write_f32le(dl.text_buf, radial.cy);
        binary::write_f32le(dl.text_buf, radial.rx);
        binary::write_f32le(dl.text_buf, radial.ry);
    }
    var cmd_rgba: u32 = dl_scale_rgba_alpha(0xFFFFFFFF, opacity);
    var cmd_res:  u32 = 0;
    if fast_2stop {
        cmd_rgba = dl_scale_rgba_alpha(stops[0].rgba, opacity);
        cmd_res = dl_scale_rgba_alpha(stops[1].rgba, opacity);
    } else {
        dl_append_gradient_stops(dl.text_buf, stops);
    }
    dl.cmds.push(DisplayCmd {
        kind:        CMD_GRADIENT,
        flags:       gflags,
        x:           x,
        y:           y,
        w:           w,
        h:           h,
        p0:          mr,
        p1:          angle_deg,
        rgba:        cmd_rgba,
        resource_id: cmd_res,
        text_start:  start,
        text_len:    extra as! u32,
    });
    return GfxError.Ok;
}

fn dl_push_glass_radii8(
    dl:    DisplayList&,
    x:     f32,
    y:     f32,
    w:     f32,
    h:     f32,
    radii: EllipticalRadii,
    rgba:  u32,
) -> GfxError {
    let cr, mr = dl_clamp_radii8(radii, w, h);
    if dl_radii8_is_circular(cr) {
        return dl_push_glass_radii(dl, x, y, w, h, dl_radii8_to_radii4(cr), rgba);
    }
    let rerr = dl_reserve_sideband(dl, 32);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii8(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_GLASS,
        flags:      DL_FLAG_RADII8,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        rgba:       rgba,
        text_start: start,
        text_len:   32,
    });
    return GfxError.Ok;
}

fn dl_push_rounded_clip_radii8(
    dl:    DisplayList&,
    x:     f32,
    y:     f32,
    w:     f32,
    h:     f32,
    radii: EllipticalRadii,
) -> GfxError {
    let cr, mr = dl_clamp_radii8(radii, w, h);
    if dl_radii8_is_circular(cr) {
        return dl_push_rounded_clip(dl, x, y, w, h, dl_radii8_to_radii4(cr));
    }
    let cap_depth = if dl.limits.max_clip_depth < MAX_DISPLAY_CLIP_DEPTH {
        dl.limits.max_clip_depth
    } else {
        MAX_DISPLAY_CLIP_DEPTH
    };
    guard dl.clip_depth < cap_depth else { return GfxError.LimitExceeded; }
    let rerr = dl_reserve_sideband(dl, 32);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_radii8(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_CLIP,
        flags:      DL_FLAG_RADII8,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         mr,
        text_start: start,
        text_len:   32,
    });
    dl.clip_depth += 1;
    return GfxError.Ok;
}

fn dl_layer_depth_ok(dl: const DisplayList&) -> bool {
    let cap_depth = if dl.limits.max_layer_depth < MAX_DISPLAY_LAYER_DEPTH {
        dl.limits.max_layer_depth
    } else {
        MAX_DISPLAY_LAYER_DEPTH
    };
    return dl.layer_depth < cap_depth;
}

fn dl_clamp_opacity(opacity: f32) -> f32 {
    if opacity < 0.0 { return 0.0; }
    if opacity > 1.0 { return 1.0; }
    return opacity;
}

fn dl_push_layer_color_matrix(
    dl:      DisplayList&,
    x:       f32,
    y:       f32,
    w:       f32,
    h:       f32,
    matrix:  const f32[:],
    opacity: f32             = 1.0,
    radii:   EllipticalRadii = EllipticalRadii { .. },
) -> GfxError {
    guard matrix.len == 20
        && dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(opacity)
    else {
        return GfxError.InvalidArg;
    }
    for i in 20 {
        guard dl_is_finite_f32(matrix[i]) else { return GfxError.InvalidArg; }
    }
    guard dl_layer_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let cr, rflag, rbytes = dl_layer_radii_meta(radii, w, h);
    let extra = rbytes + 80;
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_layer_radii(dl.text_buf, cr, rflag);
    for i in 20 {
        binary::write_f32le(dl.text_buf, matrix[i]);
    }
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_LAYER,
        flags:      ((LAYER_MODE_COLOR_MATRIX & 0xFF) << 8) | rflag,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         dl_clamp_opacity(opacity),
        rgba:       0xFFFFFFFF,
        text_start: start,
        text_len:   extra as! u32,
    });
    dl.layer_depth += 1;
    return GfxError.Ok;
}

fn dl_push_layer_filter_chain(
    dl:      DisplayList&,
    x:       f32,
    y:       f32,
    w:       f32,
    h:       f32,
    ops:     const FilterOp[:],
    opacity: f32             = 1.0,
    radii:   EllipticalRadii = EllipticalRadii { .. },
) -> GfxError {
    guard ops.len >= 1 && dl_filter_ops_valid(ops)
        && dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(opacity)
    else {
        return GfxError.InvalidArg;
    }
    guard dl_layer_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let cr, rflag, rbytes = dl_layer_radii_meta(radii, w, h);
    let extra = rbytes + dl_filter_ops_sideband_bytes(ops);
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    dl_append_layer_radii(dl.text_buf, cr, rflag);
    dl_append_filter_ops(dl.text_buf, ops);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_LAYER,
        flags:      ((LAYER_MODE_FILTER_CHAIN & 0xFF) << 8) | rflag,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         dl_clamp_opacity(opacity),
        rgba:       0xFFFFFFFF,
        text_start: start,
        text_len:   extra as! u32,
    });
    dl.layer_depth += 1;
    return GfxError.Ok;
}

fn dl_push_layer_backdrop(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    blur_px:   f32               = 0.0,
    tint_rgba: u32               = 0xFFFFFF00,
    radii:     EllipticalRadii   = EllipticalRadii { .. },
    ops:       const FilterOp[:] = [],
    opacity:   f32               = 1.0,
) -> GfxError {
    guard dl_filter_ops_valid(ops)
        && dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(blur_px) && dl_is_finite_f32(opacity)
    else {
        return GfxError.InvalidArg;
    }
    guard dl_layer_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let cr, rflag, rbytes = dl_layer_radii_meta(radii, w, h);
    let fc_bytes: i64 = dl_filter_ops_sideband_bytes(ops);
    let extra = rbytes + fc_bytes;
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = if extra > 0 { dl.text_buf.len as! u32 } else { 0 };
    dl_append_layer_radii(dl.text_buf, cr, rflag);
    if ops.len > 0 {
        dl_append_filter_ops(dl.text_buf, ops);
    }
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_LAYER,
        flags:      ((LAYER_MODE_BACKDROP & 0xFF) << 8) | rflag,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         dl_clamp_opacity(opacity),
        p1:         if blur_px > 0.0 { blur_px } else { 0.0 },
        rgba:       tint_rgba,
        text_start: start,
        text_len:   extra as! u32,
    });
    dl.layer_depth += 1;
    return GfxError.Ok;
}

fn dl_clip_depth_ok(dl: const DisplayList&) -> bool {
    let cap_depth = if dl.limits.max_clip_depth < MAX_DISPLAY_CLIP_DEPTH {
        dl.limits.max_clip_depth
    } else {
        MAX_DISPLAY_CLIP_DEPTH
    };
    return dl.clip_depth < cap_depth;
}

fn dl_radii8_finite(r: EllipticalRadii) -> bool {
    return dl_is_finite_f32(r.tl_x) && dl_is_finite_f32(r.tl_y)
        && dl_is_finite_f32(r.tr_x) && dl_is_finite_f32(r.tr_y)
        && dl_is_finite_f32(r.br_x) && dl_is_finite_f32(r.br_y)
        && dl_is_finite_f32(r.bl_x) && dl_is_finite_f32(r.bl_y);
}

fn dl_push_conic_gradient(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    from_deg:  f32,
    radii:     CornerRadii,
    stops:     const GradientStop[:],
    cx:        f32  = 0.5,
    cy:        f32  = 0.5,
    repeating: bool = false,
    opacity:   f32  = 1.0,
) -> GfxError {
    guard dl_is_finite_f32(cx) && dl_is_finite_f32(cy) else { return GfxError.InvalidArg; }
    let use_center = dl_fabs_f32(cx - 0.5) > 0.0001 || dl_fabs_f32(cy - 0.5) > 0.0001;
    let geom = RadialGradientGeom { cx: cx, cy: cy, rx: 1.0, ry: 1.0, explicit: use_center };
    let kind = if repeating { GradientKind.RepeatingConic } else { GradientKind.Conic };
    return dl_push_gradient(dl, x, y, w, h, kind, from_deg, radii, stops, opacity, geom);
}

fn dl_push_conic_gradient_radii8(
    dl:        DisplayList&,
    x:         f32,
    y:         f32,
    w:         f32,
    h:         f32,
    from_deg:  f32,
    radii:     EllipticalRadii,
    stops:     const GradientStop[:],
    cx:        f32  = 0.5,
    cy:        f32  = 0.5,
    repeating: bool = false,
    opacity:   f32  = 1.0,
) -> GfxError {
    guard dl_is_finite_f32(cx) && dl_is_finite_f32(cy) else { return GfxError.InvalidArg; }
    let use_center = dl_fabs_f32(cx - 0.5) > 0.0001 || dl_fabs_f32(cy - 0.5) > 0.0001;
    let geom = RadialGradientGeom { cx: cx, cy: cy, rx: 1.0, ry: 1.0, explicit: use_center };
    let kind = if repeating { GradientKind.RepeatingConic } else { GradientKind.Conic };
    return dl_push_gradient_radii8(dl, x, y, w, h, kind, from_deg, radii, stops, opacity, geom);
}

fn dl_push_clip_path_inset(
    dl:    DisplayList&,
    x:     f32,
    y:     f32,
    w:     f32,
    h:     f32,
    radii: EllipticalRadii = EllipticalRadii { .. },
) -> GfxError {
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && w >= 0.0 && h >= 0.0 && dl_radii8_finite(radii)
    else {
        return GfxError.InvalidArg;
    }
    guard dl_clip_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let cr, _ = dl_clamp_radii8(radii, w, h);
    let rerr = dl_reserve_sideband(dl, 56);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    binary::write_u32le(dl.text_buf, CLIP_PATH_INSET);
    binary::write_u32le(dl.text_buf, 0);
    binary::write_f32le(dl.text_buf, x);
    binary::write_f32le(dl.text_buf, y);
    binary::write_f32le(dl.text_buf, w);
    binary::write_f32le(dl.text_buf, h);
    dl_append_radii8(dl.text_buf, cr);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_CLIP_PATH,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        text_start: start,
        text_len:   56,
    });
    dl.clip_depth += 1;
    return GfxError.Ok;
}

fn dl_push_clip_path_circle(
    dl: DisplayList&,
    cx: f32,
    cy: f32,
    r:  f32,
) -> GfxError {
    guard dl_is_finite_f32(cx) && dl_is_finite_f32(cy) && dl_is_finite_f32(r) && r >= 0.0
        && dl_is_finite_f32(cx - r) && dl_is_finite_f32(cy - r) && dl_is_finite_f32(r * 2.0)
    else {
        return GfxError.InvalidArg;
    }
    guard dl_clip_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let rerr = dl_reserve_sideband(dl, 20);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    binary::write_u32le(dl.text_buf, CLIP_PATH_CIRCLE);
    binary::write_u32le(dl.text_buf, 0);
    binary::write_f32le(dl.text_buf, cx);
    binary::write_f32le(dl.text_buf, cy);
    binary::write_f32le(dl.text_buf, r);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_CLIP_PATH,
        x:          cx - r,
        y:          cy - r,
        w:          r * 2.0,
        h:          r * 2.0,
        text_start: start,
        text_len:   20,
    });
    dl.clip_depth += 1;
    return GfxError.Ok;
}

fn dl_push_clip_path_ellipse(
    dl: DisplayList&,
    cx: f32,
    cy: f32,
    rx: f32,
    ry: f32,
) -> GfxError {
    guard dl_is_finite_f32(cx) && dl_is_finite_f32(cy)
        && dl_is_finite_f32(rx) && dl_is_finite_f32(ry) && rx >= 0.0 && ry >= 0.0
        && dl_is_finite_f32(cx - rx) && dl_is_finite_f32(cy - ry)
        && dl_is_finite_f32(rx * 2.0) && dl_is_finite_f32(ry * 2.0)
    else {
        return GfxError.InvalidArg;
    }
    guard dl_clip_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let rerr = dl_reserve_sideband(dl, 24);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    binary::write_u32le(dl.text_buf, CLIP_PATH_ELLIPSE);
    binary::write_u32le(dl.text_buf, 0);
    binary::write_f32le(dl.text_buf, cx);
    binary::write_f32le(dl.text_buf, cy);
    binary::write_f32le(dl.text_buf, rx);
    binary::write_f32le(dl.text_buf, ry);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_CLIP_PATH,
        x:          cx - rx,
        y:          cy - ry,
        w:          rx * 2.0,
        h:          ry * 2.0,
        text_start: start,
        text_len:   24,
    });
    dl.clip_depth += 1;
    return GfxError.Ok;
}

fn dl_push_clip_path_polygon(
    dl:        DisplayList&,
    pts:       const Point2D[:],
    fill_rule: u32 = CLIP_FILL_NONZERO,
) -> GfxError {
    guard pts.len >= 3 && pts.len <= MAX_CLIP_POLYGON_VERTS && fill_rule <= CLIP_FILL_EVENODD else {
        return GfxError.InvalidArg;
    }
    guard dl_is_finite_f32(pts[0].x) && dl_is_finite_f32(pts[0].y) else {
        return GfxError.InvalidArg;
    }
    var min_x = pts[0].x;
    var max_x = pts[0].x;
    var min_y = pts[0].y;
    var max_y = pts[0].y;
    for i in 1..pts.len {
        let px = pts[i].x;
        let py = pts[i].y;
        guard dl_is_finite_f32(px) && dl_is_finite_f32(py) else { return GfxError.InvalidArg; }
        if px < min_x { min_x = px; }
        if px > max_x { max_x = px; }
        if py < min_y { min_y = py; }
        if py > max_y { max_y = py; }
    }
    let bw = max_x - min_x;
    let bh = max_y - min_y;
    guard dl_is_finite_f32(bw) && dl_is_finite_f32(bh) else { return GfxError.InvalidArg; }
    guard dl_clip_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let extra: i64 = 8 + pts.len * 8;
    let rerr = dl_reserve_sideband(dl, extra);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = dl.text_buf.len as! u32;
    let packed: u32 = (pts.len as! u32) | ((fill_rule & 1) << 16);
    binary::write_u32le(dl.text_buf, CLIP_PATH_POLYGON);
    binary::write_u32le(dl.text_buf, packed);
    for i in 0..pts.len {
        binary::write_f32le(dl.text_buf, pts[i].x);
        binary::write_f32le(dl.text_buf, pts[i].y);
    }
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_CLIP_PATH,
        x:          min_x,
        y:          min_y,
        w:          bw,
        h:          bh,
        text_start: start,
        text_len:   extra as! u32,
    });
    dl.clip_depth += 1;
    return GfxError.Ok;
}

fn dl_push_layer_blend(
    dl:         DisplayList&,
    x:          f32,
    y:          f32,
    w:          f32,
    h:          f32,
    blend_mode: u32,
    opacity:    f32             = 1.0,
    radii:      EllipticalRadii = EllipticalRadii { .. },
) -> GfxError {
    guard blend_mode <= BLEND_LUMINOSITY
        && dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(opacity)
    else {
        return GfxError.InvalidArg;
    }
    guard dl_layer_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let cr, rflag, rbytes = dl_layer_radii_meta(radii, w, h);
    let rerr = dl_reserve_sideband(dl, rbytes);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = if rbytes > 0 { dl.text_buf.len as! u32 } else { 0 };
    dl_append_layer_radii(dl.text_buf, cr, rflag);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_LAYER,
        flags:      ((LAYER_MODE_BLEND & 0xFF) << 8) | rflag,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         dl_clamp_opacity(opacity),
        p1:         blend_mode,
        rgba:       0xFFFFFFFF,
        text_start: start,
        text_len:   rbytes as! u32,
    });
    dl.layer_depth += 1;
    return GfxError.Ok;
}

fn dl_push_layer_alpha_mask(
    dl:      DisplayList&,
    x:       f32,
    y:       f32,
    w:       f32,
    h:       f32,
    opacity: f32             = 1.0,
    radii:   EllipticalRadii = EllipticalRadii { .. },
) -> GfxError {
    guard dl_is_finite_f32(x) && dl_is_finite_f32(y) && dl_is_finite_f32(w) && dl_is_finite_f32(h)
        && dl_is_finite_f32(opacity)
    else {
        return GfxError.InvalidArg;
    }
    guard dl_layer_depth_ok(dl) else { return GfxError.LimitExceeded; }
    let cr, rflag, rbytes = dl_layer_radii_meta(radii, w, h);
    let rerr = dl_reserve_sideband(dl, rbytes);
    guard rerr == GfxError.Ok else { return rerr; }
    let start = if rbytes > 0 { dl.text_buf.len as! u32 } else { 0 };
    dl_append_layer_radii(dl.text_buf, cr, rflag);
    dl.cmds.push(DisplayCmd {
        kind:       CMD_PUSH_LAYER,
        flags:      ((LAYER_MODE_ALPHA_MASK & 0xFF) << 8) | rflag,
        x:          x,
        y:          y,
        w:          w,
        h:          h,
        p0:         dl_clamp_opacity(opacity),
        rgba:       0xFFFFFFFF,
        text_start: start,
        text_len:   rbytes as! u32,
    });
    dl.layer_depth += 1;
    return GfxError.Ok;
}

fn dl_push_mask_split(dl: DisplayList&) -> GfxError {
    return dl_push_cmd(dl, DisplayCmd { kind: CMD_MASK_CONTENT_SPLIT });
}

// Deterministic pure-Goose UTF-8 text metrics fallback for headless layout
// when no native font shaper is loaded.
fn estimate_text_metrics_fallback(
    text:         const u8[:],
    font_size_px: f32,
    monospace:    bool,
) -> TextMetrics {
    let sz = if font_size_px > 0.0 { font_size_px } else { 16.0 };
    let advance = sz * (if monospace { 0.6 } else { 0.55 });
    let line_h = sz * 1.2;

    var max_cols: i64 = 0;
    var cur_cols: i64 = 0;
    var lines:    i64 = 1;
    for b in text {
        if b == '\n' {
            if cur_cols > max_cols { max_cols = cur_cols; }
            cur_cols = 0;
            lines += 1;
            continue;
        }
        if b == '\r' { continue; }
        // Count Unicode scalar starts (skip UTF-8 continuation bytes 10xxxxxx).
        if (b & 0xC0) != 0x80 {
            cur_cols += 1;
        }
    }
    if cur_cols > max_cols { max_cols = cur_cols; }
    return TextMetrics {
        width_px:  max_cols * advance,
        height_px: lines * line_h,
        ok:        true,
    };
}
