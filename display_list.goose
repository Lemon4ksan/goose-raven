// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Standalone pure-Goose 2D DisplayList, TextMetrics, RavenLimits, and error
// types for goose-raven. `DisplayCmd` uses an exact 48-byte zero-padding
// C-ABI layout verified by `_Static_assert` in `shim/raven_bridge.c`.
namespace raven;

import std;

const CMD_RECT:         u32 = 1;
const CMD_RECT_OUTLINE: u32 = 2;
const CMD_SHADOW:       u32 = 3;
const CMD_LINE:         u32 = 4;
const CMD_CIRCLE:       u32 = 5;
const CMD_TEXT:         u32 = 6;
const CMD_IMAGE:        u32 = 7;
const CMD_GLASS:        u32 = 8;
const CMD_PUSH_CLIP:    u32 = 9;
const CMD_POP_CLIP:     u32 = 10;

const MAX_DISPLAY_CLIP_DEPTH: u32 = 64;
const MAX_RGBA_BYTES:         i64 = 67108864;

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
    limits:     RavenLimits     = RavenLimits { .. },
    clip_depth: u32             = 0,
    cmds:       DisplayCmd[>..] = [],
    text_buf:   u8[>..]         = [],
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
    if dl.cmds.len > 0 { dl.cmds.clear(); }
    if dl.text_buf.len > 0 { dl.text_buf.clear(); }
}

fn dl_clear(dl: DisplayList&) {
    dl.clip_depth = 0;
    if dl.cmds.len > 0 { dl.cmds.clear(); }
    if dl.text_buf.len > 0 { dl.text_buf.clear(); }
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
