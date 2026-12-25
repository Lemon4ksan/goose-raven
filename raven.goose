// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Standalone Goose bindings for Raven v0.3.0: auto-generated full C API
// (widgets, layouts, controls, XML UI, themes, dialogs, text editor, charts,
// custom drawing) plus a safe DisplayList 2D canvas and Sans-IO event layer.
namespace raven;

import std;
import .raw.constants;
import .raw.api;
import .display_list;
import .shell;

enum GfxBackend {
    Default,
    Vulkan,
    Null,
    Metal,
}

enum FontVariant {
    Regular,
    Bold,
    Italic,
    BoldItalic,
}

struct GfxConfig {
    backend:               GfxBackend = GfxBackend.Default,
    headless:              bool       = false,
    disable_vsync:         bool       = false,
    disable_render_thread: bool       = false,
    ui_scale:              f32        = 0.0,
}

extern fn native_raven_init(
    backend:               i32,
    headless:              i32,
    disable_vsync:         i32,
    disable_render_thread: i32,
    ui_scale:              f32,
    lib_path:              const u8[:],
) -> i32 = "goose_raven_init";
extern fn native_raven_shutdown() = "goose_raven_shutdown";
extern fn native_raven_is_initialized() -> i32 = "goose_raven_is_initialized";
extern fn native_raven_version(dst: u8[:]) -> i32 = "goose_raven_version";
extern fn native_raven_draw_frame() -> i32 = "goose_raven_draw_frame";
extern fn native_raven_wait_frame(timeout_s: f64) -> i32 = "goose_raven_wait_frame";
extern fn native_raven_poll_os_events() = "goose_raven_poll_os_events";
extern fn native_raven_quit(exit_code: i32) = "goose_raven_quit";

extern fn native_raven_font_default() -> u32 = "goose_raven_font_default";
extern fn native_raven_font_monospace() -> u32 = "goose_raven_font_monospace";
extern fn native_raven_font_variant(font_id: u32, variant: i32) -> u32 = "goose_raven_font_variant";
extern fn native_raven_font_load_bytes(ttf: const u8[:]) -> u32 = "goose_raven_font_load_bytes";
extern fn native_raven_font_load_file(path: const u8[:]) -> u32 = "goose_raven_font_load_file";
extern fn native_raven_font_set_fallback(
    font_id:     u32,
    fallback_id: u32,
) = "goose_raven_font_set_fallback";
extern fn native_raven_font_destroy(font_id: u32) = "goose_raven_font_destroy";
extern fn native_raven_measure_text(
    font_id: u32,
    size_px: f32,
    text:    const u8[:],
    out_w:   f32&,
    out_h:   f32&,
) -> i32 = "goose_raven_measure_text";

extern fn native_raven_texture_create_image(encoded: const u8[:]) -> u32 = "goose_raven_texture_create_image";
extern fn native_raven_texture_create_svg(
    svg:   const u8[:],
    scale: f32,
) -> u32 = "goose_raven_texture_create_svg";
extern fn native_raven_texture_create_rgba(
    rgba: const u8[:],
    w:    i32,
    h:    i32,
) -> u32 = "goose_raven_texture_create_rgba";
extern fn native_raven_texture_update_rgba(
    tex_id: u32,
    rgba:   const u8[:],
    w:      i32,
    h:      i32,
) -> i32 = "goose_raven_texture_update_rgba";
extern fn native_raven_texture_size(
    tex_id: u32,
    out_w:  i32&,
    out_h:  i32&,
) -> i32 = "goose_raven_texture_size";
extern fn native_raven_texture_destroy(tex_id: u32) = "goose_raven_texture_destroy";

fn gfx_backend_code(b: GfxBackend) -> i32 {
    match b {
        Default => { return 0; },
        Vulkan => { return 1; },
        Null => { return 2; },
        Metal => { return 3; },
    }
}

fn gfx_init(cfg: GfxConfig, lib_path: const u8[:] = "") -> GfxError {
    let code = native_raven_init(
        gfx_backend_code(cfg.backend),
        if cfg.headless { 1 } else { 0 },
        if cfg.disable_vsync { 1 } else { 0 },
        if cfg.disable_render_thread { 1 } else { 0 },
        cfg.ui_scale,
        lib_path,
    );
    return gfx_error_from_code(code);
}

fn gfx_shutdown() {
    native_raven_shutdown();
}

fn gfx_is_initialized() -> bool {
    return native_raven_is_initialized() != 0;
}

fn gfx_version(out: u8[>..]&) -> bool {
    if out.len > 0 { out.clear(); }
    var buf: u8[64] = [0; 64];
    let n = native_raven_version(buf[..]);
    guard n > 0 && n <= 64 else { return false; }
    out.append(buf[0..n]);
    return true;
}

fn gfx_draw_frame() -> bool {
    return native_raven_draw_frame() != 0;
}

fn gfx_wait_frame(timeout_s: f64) -> bool {
    return native_raven_wait_frame(timeout_s) != 0;
}

fn gfx_poll_os_events() {
    native_raven_poll_os_events();
}

fn gfx_wake_up() {
    guard gfx_is_initialized() else { return; }
    Rwake_up();
}

fn gfx_set_vsync(enabled: bool) {
    guard gfx_is_initialized() else { return; }
    Rset_vsync(if enabled { 1 } else { 0 });
}

fn gfx_vsync() -> bool {
    guard gfx_is_initialized() else { return false; }
    return Rget_vsync() != 0;
}

fn gfx_time_s() -> f64 {
    guard gfx_is_initialized() else { return 0.0; }
    return Rget_time();
}

fn gfx_delta_time_s() -> f64 {
    guard gfx_is_initialized() else { return 0.0; }
    return Rget_delta_time();
}

fn window_set_continuous_redraw(win: GfxWindow, enabled: bool) {
    guard gfx_is_initialized() else { return; }
    let raw_id = window_raw_id(win);
    guard raw_id != R_INVALID_ID else { return; }
    Rwindow_set_continuous_redraw(raw_id, if enabled { 1 } else { 0 });
}

fn window_is_active(win: GfxWindow) -> bool {
    guard gfx_is_initialized() else { return false; }
    let raw_id = window_raw_id(win);
    guard raw_id != R_INVALID_ID else { return false; }
    return Rwindow_is_active(raw_id) != 0;
}

fn gfx_quit(exit_code: i32) {
    native_raven_quit(exit_code);
}

fn font_default() -> u32 {
    return native_raven_font_default();
}

fn font_monospace() -> u32 {
    return native_raven_font_monospace();
}

fn font_variant(font_id: u32, variant: FontVariant) -> u32 {
    let vcode: i32 = match variant {
        Regular => 0,
        Bold => 1,
        Italic => 2,
        BoldItalic => 3,
    };
    return native_raven_font_variant(font_id, vcode);
}

fn font_load_bytes(ttf: const u8[:]) -> u32 {
    return native_raven_font_load_bytes(ttf);
}

fn font_load_file(path: const u8[:]) -> u32 {
    return native_raven_font_load_file(path);
}

fn font_set_fallback(font_id: u32, fallback_id: u32) {
    native_raven_font_set_fallback(font_id, fallback_id);
}

fn font_destroy(font_id: u32) {
    native_raven_font_destroy(font_id);
}

fn measure_text(font_id: u32, size_px: f32, text: const u8[:]) -> TextMetrics {
    var w: f32 = 0.0;
    var h: f32 = 0.0;
    let ok = native_raven_measure_text(font_id, size_px, text, w, h) != 0;
    return TextMetrics {
        width_px:  w,
        height_px: h,
        ok:        ok,
    };
}

fn texture_create_image(encoded: const u8[:]) -> u32 {
    return native_raven_texture_create_image(encoded);
}

fn texture_create_svg(svg: const u8[:], scale: f32 = 0.0) -> u32 {
    return native_raven_texture_create_svg(svg, scale);
}

fn texture_create_rgba(rgba: const u8[:], width: i32, height: i32) -> u32 {
    guard rgba_buffer_valid(rgba, width, height) else { return 0; }
    return native_raven_texture_create_rgba(rgba, width, height);
}

fn texture_update_rgba(tex_id: u32, rgba: const u8[:], width: i32, height: i32) -> bool {
    guard rgba_buffer_valid(rgba, width, height) else { return false; }
    return native_raven_texture_update_rgba(tex_id, rgba, width, height) != 0;
}

fn texture_size(tex_id: u32) -> i32, i32, bool {
    var w: i32 = 0;
    var h: i32 = 0;
    let ok = native_raven_texture_size(tex_id, w, h) != 0;
    return w, h, ok;
}

fn texture_destroy(tex_id: u32) {
    native_raven_texture_destroy(tex_id);
}
