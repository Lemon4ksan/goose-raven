// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Verification suite for standalone goose-raven (`namespace raven;`):
// DisplayList 48-byte command construction, clip depth balance & limits,
// RavenLimits fail-closed checks, pure-Goose TextMetrics fallback, RGBA
// texture bounds validation, uninitialized / missing-library safety, and
// headless GfxBackend.Null window/DisplayList/event execution.
//
// RUN: goose build -o %t.exe %s
// RUN: %t.exe
import std;
import binary;
import raven from "..";
import lit from "github.com/Lemon4ksan/goose-lit@v0.1.0";

fn test_display_list_primitives(t: lit::T&) {
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);

    t.assert_true(
        raven::dl_push_rect(dl, 10.0, 20.0, 100.0, 50.0, 6.0, 0x112233FF) == raven::GfxError.Ok,
        "push rect",
    );
    t.assert_true(
        raven::dl_push_rect_outline(dl, 10.0, 20.0, 100.0, 50.0, 6.0, 2.0, 0x445566FF)
            == raven::GfxError.Ok,
        "push rect outline",
    );
    t.assert_true(
        raven::dl_push_shadow(dl, 12.0, 24.0, 100.0, 50.0, 6.0, 8.0, 0x00000040)
            == raven::GfxError.Ok,
        "push shadow",
    );
    t.assert_true(
        raven::dl_push_line(dl, 0.0, 0.0, 50.0, 25.0, 1.5, 0xFF0000FF) == raven::GfxError.Ok,
        "push line",
    );
    t.assert_true(
        raven::dl_push_circle(dl, 30.0, 40.0, 12.0, 0x00FF00FF) == raven::GfxError.Ok,
        "push circle",
    );
    t.assert_true(
        raven::dl_push_text(dl, 7, 16.0, 14.0, 28.0, "Hello", 0xFFFFFFFF) == raven::GfxError.Ok,
        "push text",
    );
    t.assert_true(
        raven::dl_push_image(dl, 9, 5.0, 5.0, 64.0, 64.0, 0xFFFFFFFF) == raven::GfxError.Ok,
        "push image",
    );
    t.assert_true(
        raven::dl_push_glass(dl, 2.0, 4.0, 80.0, 40.0, 10.0, 0xFFFFFF30) == raven::GfxError.Ok,
        "push glass",
    );

    t.assert_eq(dl.cmds.len, 8, "8 primitive commands emitted");
    t.assert_eq(dl.cmds[0].kind, raven::CMD_RECT, "cmd[0] is rect");
    t.assert_eq(dl.cmds[0].rgba, 0x112233FF, "rect rgba");
    t.assert_eq(dl.cmds[1].kind, raven::CMD_RECT_OUTLINE, "cmd[1] is outline");
    t.assert_eq(dl.cmds[2].kind, raven::CMD_SHADOW, "cmd[2] is shadow");
    t.assert_eq(dl.cmds[3].kind, raven::CMD_LINE, "cmd[3] is line");
    t.assert_eq(dl.cmds[4].kind, raven::CMD_CIRCLE, "cmd[4] is circle");
    t.assert_eq(dl.cmds[5].kind, raven::CMD_TEXT, "cmd[5] is text");
    t.assert_eq(dl.cmds[5].resource_id, 7, "text font_id");
    let ts: i64 = dl.cmds[5].text_start;
    let te = ts + dl.cmds[5].text_len;
    t.assert_true(dl.text_buf[ts..te] == "Hello", "text_buf slice matches Hello");
    t.assert_eq(dl.cmds[6].kind, raven::CMD_IMAGE, "cmd[6] is image");
    t.assert_eq(dl.cmds[6].resource_id, 9, "image texture_id");
    t.assert_eq(dl.cmds[7].kind, raven::CMD_GLASS, "cmd[7] is glass");

    raven::dl_clear(dl);
    t.assert_eq(dl.cmds.len, 0, "dl_clear resets cmds");
    t.assert_eq(dl.text_buf.len, 0, "dl_clear resets text_buf");
}

fn test_clip_balance_and_limits(t: lit::T&) {
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);

    t.assert_true(raven::dl_pop_clip(dl) == raven::GfxError.Ok, "pop at depth 0 is no-op");
    t.assert_eq(dl.cmds.len, 0, "pop at depth 0 emits nothing");

    for _ in 3 {
        t.assert_true(
            raven::dl_push_clip(dl, 0.0, 0.0, 100.0, 100.0) == raven::GfxError.Ok,
            "push clip",
        );
    }
    t.assert_eq(dl.clip_depth, 3, "clip_depth is 3");
    t.assert_true(raven::dl_balance_clips(dl) == raven::GfxError.Ok, "balance clips ok");
    t.assert_eq(dl.clip_depth, 0, "clip_depth balanced to 0");
    t.assert_eq(dl.cmds.len, 6, "3 pushes + 3 pops emitted");
    t.assert_eq(dl.cmds[5].kind, raven::CMD_POP_CLIP, "last cmd is pop clip");

    // Default 64-level clip nesting ceiling.
    raven::dl_clear(dl);
    for _ in 64 {
        t.assert_true(
            raven::dl_push_clip(dl, 0.0, 0.0, 50.0, 50.0) == raven::GfxError.Ok,
            "clip within 64 limit ok",
        );
    }
    t.assert_true(
        raven::dl_push_clip(dl, 0.0, 0.0, 50.0, 50.0) == raven::GfxError.LimitExceeded,
        "65th nested clip fails closed",
    );
    t.assert_eq(dl.clip_depth, 64, "clip_depth unchanged on limit error");

    // Rounded clip radius clamped to [0, min(w, h) * 0.5].
    raven::dl_clear(dl);
    t.assert_true(
        raven::dl_push_clip(dl, 10.0, 20.0, 60.0, 40.0, 12.0) == raven::GfxError.Ok,
        "push rounded clip ok",
    );
    t.assert_true(
        raven::dl_push_clip(dl, 0.0, 0.0, 40.0, 20.0, 99.0) == raven::GfxError.Ok,
        "push oversized rounded clip ok",
    );
    t.assert_true(
        raven::dl_push_clip(dl, 0.0, 0.0, 40.0, 20.0, -5.0) == raven::GfxError.Ok,
        "push negative rounded clip ok",
    );
    t.assert_true(
        dl.cmds[0].kind == raven::CMD_PUSH_CLIP && dl.cmds[0].p0 == 12.0,
        "rounded clip p0 = 12.0",
    );
    t.assert_true(dl.cmds[1].p0 == 10.0, "oversized radius clamped to min(w,h)/2 = 10.0");
    t.assert_true(dl.cmds[2].p0 == 0.0, "negative radius clamped to 0.0");
    t.assert_true(raven::dl_balance_clips(dl) == raven::GfxError.Ok, "balance rounded clips ok");
    t.assert_eq(dl.clip_depth, 0, "rounded clip depth balanced back to 0");

    // Custom RavenLimits enforcement.
    let lim = raven::RavenLimits {
        max_display_cmds:       2,
        max_display_text_bytes: 5,
        max_clip_depth:         1,
    };
    raven::init_display_list(dl, lim);
    t.assert_true(
        raven::dl_push_text(dl, 0, 16.0, 0.0, 0.0, "123456", 0xFFFFFFFF)
            == raven::GfxError.LimitExceeded,
        "text exceeding max_display_text_bytes fails closed",
    );
    t.assert_eq(dl.cmds.len, 0, "failed text push emits no cmd");
    t.assert_eq(dl.text_buf.len, 0, "failed text push appends no bytes");

    t.assert_true(
        raven::dl_push_clip(dl, 0.0, 0.0, 10.0, 10.0) == raven::GfxError.Ok,
        "clip 1 within custom max_clip_depth=1 ok",
    );
    t.assert_true(
        raven::dl_push_clip(dl, 0.0, 0.0, 10.0, 10.0) == raven::GfxError.LimitExceeded,
        "clip 2 exceeds custom max_clip_depth=1",
    );
    t.assert_true(
        raven::dl_push_text(dl, 0, 16.0, 0.0, 0.0, "abc", 0xFFFFFFFF) == raven::GfxError.Ok,
        "cmd 2 within max_display_cmds=2 ok",
    );
    t.assert_true(
        raven::dl_push_rect(dl, 0.0, 0.0, 10.0, 10.0, 0.0, 0xFF0000FF)
            == raven::GfxError.LimitExceeded,
        "cmd 3 exceeds max_display_cmds=2",
    );
    t.assert_eq(dl.cmds.len, 2, "cmds len stayed at 2");
}

fn test_text_metrics_fallback_and_rgba_bounds(t: lit::T&) {
    let m0 = raven::estimate_text_metrics_fallback("", 16.0, false);
    t.assert_true(m0.ok && m0.width_px == 0.0 && m0.height_px > 0.0, "empty string metrics");

    let m1 = raven::estimate_text_metrics_fallback("abc", 16.0, false);
    let m1_mono = raven::estimate_text_metrics_fallback("abc", 16.0, true);
    t.assert_true(m1.ok && m1.width_px > 20.0 && m1.width_px < 30.0, "ascii width sane");
    t.assert_true(m1.height_px > 19.0 && m1.height_px < 19.5, "16px line height ~19.2px");
    t.assert_true(m1_mono.width_px > m1.width_px, "monospace wider than proportional");

    let ml = raven::estimate_text_metrics_fallback("hi\nworld", 20.0, true);
    t.assert_true(ml.ok && ml.width_px > 59.0 && ml.width_px < 61.0, "multiline widest line");
    t.assert_true(ml.height_px > 47.0 && ml.height_px < 49.0, "multiline height 2 lines");

    let ru = raven::estimate_text_metrics_fallback("Привет", 20.0, true);
    t.assert_true(ru.ok && ru.width_px > 71.0 && ru.width_px < 73.0, "UTF-8 counts 6 scalars");

    let m_def = raven::estimate_text_metrics_fallback("ab", 0.0, true);
    t.assert_true(m_def.ok && m_def.height_px > 19.0, "non-positive size falls back to 16px");

    // Pure-Goose RGBA texture helper bounds.
    var rgba_2x2: u8[16] = [255; 16];
    t.assert_true(raven::rgba_buffer_valid(rgba_2x2[..], 2, 2), "exact 2x2 RGBA valid");
    t.assert_true(raven::rgba_buffer_valid(rgba_2x2[..], 1, 1), "oversized buffer for 1x1 valid");
    t.assert_false(raven::rgba_buffer_valid(rgba_2x2[..], 0, 2), "width=0 invalid");
    t.assert_false(raven::rgba_buffer_valid(rgba_2x2[..], 2, 0), "height=0 invalid");
    t.assert_false(raven::rgba_buffer_valid(rgba_2x2[..], -1, 2), "negative width invalid");
    t.assert_false(raven::rgba_buffer_valid(rgba_2x2[..], 65536, 65536), "65536x65536 exceeds 64 MiB");
    t.assert_false(raven::rgba_buffer_valid(rgba_2x2[0..15], 2, 2), "15 bytes short for 2x2");
    t.assert_false(raven::rgba_buffer_valid("", 1, 1), "empty slice invalid");
}

fn test_uninit_and_missing_library_safety(t: lit::T&) {
    t.assert_false(raven::gfx_is_initialized(), "not initialized initially");
    t.assert_true(raven::gfx_error_name(raven::GfxError.Ok) == "Ok", "error name Ok");
    t.assert_true(
        raven::gfx_error_name(raven::GfxError.LimitExceeded) == "LimitExceeded",
        "error name LimitExceeded",
    );

    let m0 = raven::measure_text(0, 16.0, "Hello");
    t.assert_false(m0.ok, "measure_text before init returns ok=false");

    let _, werr = raven::create_canvas_window("Uninit", 320, 200);
    t.assert_true(
        werr == raven::GfxError.NotInitialized,
        "create_canvas_window before init returns NotInitialized",
    );

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let _ = raven::dl_push_rect(dl, 0.0, 0.0, 100.0, 100.0, 0.0, 0xFF0000FF);
    let null_win = raven::GfxWindow { .. };
    t.assert_true(
        raven::submit_display_list(null_win, dl) == raven::GfxError.NotInitialized,
        "submit_display_list on uninit bridge fails closed with NotInitialized",
    );

    var rgba_2x2: u8[16] = [255; 16];
    t.assert_eq(raven::texture_create_rgba(rgba_2x2[..], 2, 2), 0, "texture_create_rgba before init is 0");
    t.assert_false(
        raven::texture_update_rgba(1, rgba_2x2[..], 2, 2),
        "texture_update_rgba before init is false",
    );

    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let ierr = raven::gfx_init(cfg, "nonexistent_raven_lib_99999.dll");
    t.assert_true(
        ierr == raven::GfxError.LibraryNotFound,
        "explicit missing library returns LibraryNotFound",
    );
    t.assert_false(raven::gfx_is_initialized(), "remains uninitialized after missing lib");

    var bad_path: u8[..16] = [];
    bad_path.append("raven");
    bad_path.push(0);
    bad_path.append(".dll");
    let nul_err = raven::gfx_init(cfg, bad_path[..]);
    t.assert_true(
        nul_err == raven::GfxError.InvalidArg,
        "embedded NUL in lib_path returns InvalidArg",
    );
    t.assert_false(raven::gfx_is_initialized(), "remains uninitialized after invalid path");
}

fn test_headless_null_backend_batch_and_events(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr == raven::GfxError.LibraryNotFound {
        lit::skip(t, "Raven shared library not present; null-backend live check skipped");
        return;
    }
    t.assert_true(ierr == raven::GfxError.Ok, "headless GfxBackend.Null init ok");
    defer raven::gfx_shutdown();

    t.assert_true(raven::gfx_is_initialized(), "is_initialized is true");
    t.assert_true(
        raven::gfx_init(cfg) == raven::GfxError.AlreadyInitialized,
        "second gfx_init returns AlreadyInitialized",
    );

    var ver: u8[>..] = [];
    ver.append("stale");
    t.assert_true(raven::gfx_version(ver) && ver.len >= 3, "gfx_version filled");
    t.assert_true(ver[0] == '0' && ver[1] == '.' && ver[2] == '3', "Raven version starts with 0.3");

    let f_def = raven::font_default();
    let f_mono = raven::font_monospace();
    t.assert_true(f_def != 0 && f_mono != 0, "default and monospace fonts valid");
    t.assert_true(raven::font_variant(f_def, raven::FontVariant.Bold) != 0, "bold variant valid");

    let m16 = raven::measure_text(f_def, 16.0, "Hello");
    let m32 = raven::measure_text(f_def, 32.0, "Hello");
    t.assert_true(m16.ok && m16.width_px > 0.0 && m16.height_px > 0.0, "measure_text 16px sane");
    t.assert_true(m32.ok && m32.width_px > m16.width_px, "32px wider than 16px");

    var rgba_2x2: u8[16] = [255; 16];
    let tex = raven::texture_create_rgba(rgba_2x2[..], 2, 2);
    t.assert_true(tex != 0, "2x2 RGBA texture created");
    let tw, th, tok = raven::texture_size(tex);
    t.assert_true(tok && tw == 2 && th == 2, "texture_size returns 2x2");

    var rgba_4x4: u8[64] = [128; 64];
    t.assert_true(raven::texture_update_rgba(tex, rgba_4x4[..], 4, 4), "texture_update_rgba 4x4 ok");
    t.assert_false(raven::texture_update_rgba(tex, rgba_2x2[..], 0, 2), "update width=0 rejected");
    t.assert_false(
        raven::texture_update_rgba(tex, rgba_2x2[..], 65536, 65536),
        "update 65536x65536 rejected",
    );
    t.assert_false(raven::texture_update_rgba(tex, rgba_2x2[0..4], 2, 2), "update short buffer rejected");

    var win, werr = raven::create_canvas_window("goose-raven test", 800, 600);
    t.assert_true(werr == raven::GfxError.Ok, "headless canvas window created");
    t.assert_true(
        raven::window_raw_id(win) != raven::R_INVALID_ID
            && raven::canvas_raw_id(win) != raven::R_INVALID_ID,
        "raw window and canvas Rid accessible",
    );

    raven::set_window_title(win, "goose-raven updated");
    raven::set_window_clear_color(win, 0x181825FF);
    let ww, wh, wok = raven::window_size(win);
    t.assert_true(wok && ww == 800 && wh == 600, "window_size 800x600");

    // 48-byte DisplayCmd batch submission including rounded clip + image + text.
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let _ = raven::dl_push_rect(dl, 0.0, 0.0, 800.0, 600.0, 0.0, 0x1E1E2EFF);
    let _ = raven::dl_push_shadow(dl, 20.0, 20.0, 200.0, 120.0, 8.0, 12.0, 0x00000080);
    let _ = raven::dl_push_rect_outline(dl, 20.0, 20.0, 200.0, 120.0, 8.0, 2.0, 0x89B4FAFF);
    let _ = raven::dl_push_line(dl, 20.0, 50.0, 220.0, 50.0, 1.0, 0xCDD6F4FF);
    let _ = raven::dl_push_circle(dl, 40.0, 35.0, 6.0, 0xA6E3A1FF);
    let _ = raven::dl_push_clip(dl, 20.0, 20.0, 200.0, 120.0, 16.0);
    let _ = raven::dl_push_image(dl, tex, 24.0, 24.0, 32.0, 32.0, 0xFFFFFFFF);
    let _ = raven::dl_push_text(dl, f_def, 16.0, 30.0, 64.0, "Hello goose-raven", 0xCDD6F4FF);
    let _ = raven::dl_pop_clip(dl);

    t.assert_true(
        raven::submit_display_list(win, dl) == raven::GfxError.Ok,
        "submit valid DisplayList ok",
    );
    t.assert_true(raven::gfx_draw_frame(), "draw_frame with valid DisplayList ok");

    // Malformed DisplayList hardening (>64 clips, pop at 0, wrapping text span).
    var bad_dl = raven::DisplayList { .. };
    raven::init_display_list(bad_dl);
    bad_dl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_CLIP });
    for _ in 70 {
        bad_dl.cmds.push(raven::DisplayCmd {
            kind: raven::CMD_PUSH_CLIP,
            x:    0.0,
            y:    0.0,
            w:    100.0,
            h:    100.0,
        });
    }
    bad_dl.cmds.push(raven::DisplayCmd {
        kind:        raven::CMD_TEXT,
        x:           10.0,
        y:           10.0,
        p1:          16.0,
        rgba:        0xFFFFFFFF,
        resource_id: f_def,
        text_start:  0xFFFFFFF0,
        text_len:    32,
    });
    t.assert_true(
        raven::submit_display_list(win, bad_dl) == raven::GfxError.Ok,
        "submit malformed DisplayList ok",
    );
    t.assert_true(raven::gfx_draw_frame(), "draw_frame unwinds malformed clips safely");

    // Sans-IO event round-trip via input injection.
    let cx, cy, cw, ch, cok = raven::canvas_rect(win);
    t.assert_true(cok && cw > 0.0 && ch > 0.0, "canvas_rect non-empty after draw_frame");
    var ev = raven::GfxEvent { .. };
    while raven::poll_event(ev) {}

    raven::inject_mouse_move(win, cx + 20.0, cy + 25.0);
    raven::inject_mouse_button(win, 0, true);
    raven::inject_mouse_button(win, 0, false);
    raven::inject_key(win, 65, true, 0);
    raven::inject_text(win, "z");
    raven::gfx_poll_os_events();
    let _ = raven::gfx_draw_frame();

    var saw_move = false;
    var saw_down = false;
    var saw_key = false;
    var saw_text = false;
    while raven::poll_event(ev) {
        if ev.kind == raven::GfxEventKind.MouseMove && ev.window_handle == win.handle {
            saw_move = true;
        } else if ev.kind == raven::GfxEventKind.MouseDown {
            saw_down = true;
        } else if ev.kind == raven::GfxEventKind.KeyDown && ev.key_or_button == 65 {
            saw_key = true;
        } else if ev.kind == raven::GfxEventKind.TextInput && ev.codepoint == 'z' {
            saw_text = true;
        }
    }
    t.assert_true(saw_move && saw_down && saw_key && saw_text, "Sans-IO event ring round-trip ok");

    // Generational window handle ABA isolation & 16-window limit.
    var stale_win = win;
    raven::destroy_window(win);
    raven::destroy_window(win);
    t.assert_true(
        raven::submit_display_list(stale_win, dl) == raven::GfxError.InvalidArg,
        "submit on destroyed handle returns InvalidArg",
    );
    let win2, w2err = raven::create_canvas_window_ex(
        "Reuse",
        320,
        240,
        raven::WIN_FLAG_CUSTOM_HEADER,
    );
    t.assert_true(w2err == raven::GfxError.Ok && win2.handle != stale_win.handle, "slot reused with new generation");
    t.assert_true(
        raven::submit_display_list(stale_win, dl) == raven::GfxError.InvalidArg,
        "stale handle rejected after slot reuse",
    );
    raven::texture_destroy(tex);
}

fn append_display_cmd_le(out: u8[>..]&, c: raven::DisplayCmd) {
    binary::write_u32le(out, c.kind);
    binary::write_u32le(out, c.flags);
    binary::write_f32le(out, c.x);
    binary::write_f32le(out, c.y);
    binary::write_f32le(out, c.w);
    binary::write_f32le(out, c.h);
    binary::write_f32le(out, c.p0);
    binary::write_f32le(out, c.p1);
    binary::write_u32le(out, c.rgba);
    binary::write_u32le(out, c.resource_id);
    binary::write_u32le(out, c.text_start);
    binary::write_u32le(out, c.text_len);
}

fn test_raw_submit_and_blurred_shadows(t: lit::T&) {
    let null_win = raven::GfxWindow { .. };
    var empty_cmds: raven::DisplayCmd[>..] = [];
    t.assert_true(
        raven::submit_display_cmds(null_win, empty_cmds[..], "") == raven::GfxError.NotInitialized,
        "submit_display_cmds before init returns NotInitialized",
    );
    t.assert_true(
        raven::submit_display_list_bytes(null_win, "", "") == raven::GfxError.NotInitialized,
        "submit_display_list_bytes before init returns NotInitialized",
    );

    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr == raven::GfxError.LibraryNotFound {
        lit::skip(t, "Raven shared library not present; shadow/raw-submit check skipped");
        return;
    }
    t.assert_true(ierr == raven::GfxError.Ok, "gfx_init ok for shadow/raw-submit test");
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window("Shadow & Raw Submit", 640, 480);
    t.assert_true(werr == raven::GfxError.Ok, "window created");

    let bad_bytes: u8[3] = [1, 2, 3];
    t.assert_true(
        raven::submit_display_list_bytes(win, bad_bytes[..], "") == raven::GfxError.InvalidArg,
        "submit_display_list_bytes rejects non-48-byte aligned payload",
    );

    var cmds: raven::DisplayCmd[>..] = [];
    cmds.push(raven::DisplayCmd { kind: raven::CMD_RECT, w: 640.0, h: 480.0, rgba: 0x1E1E2EFF });
    cmds.push(raven::DisplayCmd {
        kind: raven::CMD_SHADOW,
        x:    12.0,
        y:    16.0,
        w:    120.0,
        h:    64.0,
        p0:   10.0,
        p1:   18.0,
        rgba: 0x00000066,
    });
    t.assert_true(
        raven::submit_display_cmds(win, cmds[..], "") == raven::GfxError.Ok,
        "submit_display_cmds ok",
    );
    t.assert_true(raven::gfx_draw_frame(), "draw_frame after submit_display_cmds ok");

    var packed: u8[>..] = [];
    for c in cmds {
        append_display_cmd_le(packed, c);
    }
    let tiny_lim = raven::RavenLimits {
        max_display_cmds:       1,
        max_display_text_bytes: 1024,
        max_clip_depth:         16,
    };
    t.assert_true(
        raven::submit_display_list_bytes(win, packed[..], "", tiny_lim)
            == raven::GfxError.LimitExceeded,
        "submit_display_list_bytes enforces max_display_cmds",
    );

    // Exercise zero-blur, sharp blurred, rounded blurred, same-q_blur distinct-pad,
    // non-finite/negative fail-closed inputs, and >64 shadow cache saturation across 3 frames.
    packed.clear();
    let nan_f = binary::f32_of_bits(0x7FC00000);
    let inf_f = binary::f32_of_bits(0x7F800000);
    append_display_cmd_le(
        packed,
        raven::DisplayCmd { kind: raven::CMD_SHADOW, x: 4.0, y: 4.0, w: 40.0, h: 20.0, p0: 4.0, p1: 0.0, rgba: 0x00000080 },
    );
    append_display_cmd_le(
        packed,
        raven::DisplayCmd { kind: raven::CMD_SHADOW, x: 20.0, y: 24.0, w: 80.0, h: 32.0, p0: 0.0, p1: 8.0, rgba: 0x11223344 },
    );
    append_display_cmd_le(
        packed,
        raven::DisplayCmd { kind: raven::CMD_SHADOW, x: 10.0, y: 10.0, w: 60.0, h: 30.0, p0: 4.0, p1: 2.0, rgba: 0x00000055 },
    );
    append_display_cmd_le(
        packed,
        raven::DisplayCmd { kind: raven::CMD_SHADOW, x: 10.0, y: 50.0, w: 60.0, h: 30.0, p0: 4.0, p1: 2.2, rgba: 0x00000055 },
    );
    append_display_cmd_le(
        packed,
        raven::DisplayCmd { kind: raven::CMD_SHADOW, x: nan_f, y: 0.0, w: 40.0, h: 40.0, p0: 4.0, p1: 8.0, rgba: 0x00000080 },
    );
    append_display_cmd_le(
        packed,
        raven::DisplayCmd { kind: raven::CMD_SHADOW, x: 0.0, y: 0.0, w: inf_f, h: 40.0, p0: 4.0, p1: 8.0, rgba: 0x00000080 },
    );
    append_display_cmd_le(
        packed,
        raven::DisplayCmd { kind: raven::CMD_SHADOW, x: 0.0, y: 0.0, w: -10.0, h: 40.0, p0: 4.0, p1: 8.0, rgba: 0x00000080 },
    );
    for idx in 80 {
        let sz: f32 = 24.0 + idx;
        append_display_cmd_le(
            packed,
            raven::DisplayCmd {
                kind: raven::CMD_SHADOW,
                x:    8.0,
                y:    8.0,
                w:    sz,
                h:    sz * 0.5,
                p0:   4.0,
                p1:   10.0 + (idx % 5),
                rgba: 0x00000055,
            },
        );
    }
    t.assert_true(
        raven::submit_display_list_bytes(win, packed[..], "") == raven::GfxError.Ok,
        "submit_display_list_bytes with 87 shadow commands ok",
    );
    t.assert_true(raven::gfx_draw_frame(), "shadow cache frame 1 ok (saturates 64-slot cache)");
    t.assert_true(raven::gfx_draw_frame(), "shadow cache frame 2 ok (cache reuse)");
    t.assert_true(raven::gfx_draw_frame(), "shadow cache frame 3 ok (deferred retire flush)");
}

fn test_v030_compositor_builders_and_limits(t: lit::T&) {
    let null_win = raven::GfxWindow { .. };
    t.assert_true(raven::window_scale(null_win) == 1.0, "window_scale before init defaults to 1.0");

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let nan_f = binary::f32_of_bits(0x7FC00000);
    let inf_f = binary::f32_of_bits(0x7F800000);

    // 4-corner radii: uniform omits sideband, asymmetric writes 16B & CSS §5.5 clamps.
    let uni_r = raven::CornerRadii { tl: 8.0, tr: 8.0, br: 8.0, bl: 8.0 };
    let asym_r = raven::CornerRadii { tl: 80.0, tr: 80.0, br: 0.0, bl: 20.0 };
    t.assert_true(
        raven::dl_push_rect_radii(dl, 0.0, 0.0, 100.0, 100.0, uni_r, 0xFF0000FF) == raven::GfxError.Ok,
        "uniform rect radii ok",
    );
    t.assert_eq(dl.cmds[0].flags & raven::DL_FLAG_RADII4, 0, "uniform rect omits RADII4");
    t.assert_eq(dl.cmds[0].text_len, 0, "uniform rect has 0 sideband bytes");

    t.assert_true(
        raven::dl_push_rect_radii(dl, 0.0, 0.0, 100.0, 100.0, asym_r, 0x00FF00FF) == raven::GfxError.Ok,
        "asymmetric rect radii ok",
    );
    t.assert_true((dl.cmds[1].flags & raven::DL_FLAG_RADII4) != 0, "asymmetric rect sets RADII4");
    t.assert_eq(dl.cmds[1].text_len, 16, "asymmetric rect writes 16B radii");
    t.assert_true(dl.cmds[1].p0 == 50.0, "CSS §5.5 clamps tl=80,tr=80 on w=100 to 50.0");

    t.assert_true(
        raven::dl_push_rect_outline_radii(dl, 0.0, 0.0, 80.0, 40.0, asym_r, 2.0, 0xFFFFFFFF)
            == raven::GfxError.Ok,
        "asymmetric outline ok",
    );
    t.assert_true(
        raven::dl_push_glass_radii(dl, 0.0, 0.0, 80.0, 40.0, asym_r, 0xFFFFFF30) == raven::GfxError.Ok,
        "asymmetric glass ok",
    );
    t.assert_true(
        raven::dl_push_shadow_ex(
            dl, 4.0, 4.0, 80.0, 40.0, asym_r, 8.0, 0x00000080, raven::ShadowCutout.Interior,
        ) == raven::GfxError.Ok,
        "shadow with cutout & radii4 ok",
    );
    t.assert_true(
        (dl.cmds[4].flags & raven::DL_FLAG_SHADOW_CUTOUT) != 0,
        "shadow sets DL_FLAG_SHADOW_CUTOUT",
    );
    t.assert_true(
        raven::dl_push_rounded_clip(dl, 0.0, 0.0, 80.0, 40.0, asym_r) == raven::GfxError.Ok,
        "rounded clip 4-corner ok",
    );
    t.assert_true(raven::dl_pop_clip(dl) == raven::GfxError.Ok, "pop rounded clip ok");

    // Gradient: 2-stop fast path, multi-stop, radial geom, and invalid input rejection.
    let stops2: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let stops3: raven::GradientStop[3] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.5, rgba: 0x00FF00FF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let g_idx0 = dl.cmds.len;
    t.assert_true(
        raven::dl_push_gradient(
            dl, 0.0, 0.0, 100.0, 50.0, raven::GradientKind.Linear, 90.0, uni_r, stops2[..],
        ) == raven::GfxError.Ok,
        "2-stop gradient fast path ok",
    );
    t.assert_eq(dl.cmds[g_idx0].kind, raven::CMD_GRADIENT, "cmd kind is CMD_GRADIENT");
    t.assert_eq(dl.cmds[g_idx0].text_len, 0, "2-stop uniform gradient uses 0 sideband bytes");
    t.assert_eq(dl.cmds[g_idx0].rgba, 0xFF0000FF, "2-stop stop0 in rgba");
    t.assert_eq(dl.cmds[g_idx0].resource_id, 0x0000FFFF, "2-stop stop1 in resource_id");

    let rgeom = raven::RadialGradientGeom { cx: 0.3, cy: 0.4, rx: 0.5, ry: 0.5, explicit: true };
    let g_idx1 = dl.cmds.len;
    t.assert_true(
        raven::dl_push_gradient(
            dl, 0.0, 0.0, 100.0, 50.0, raven::GradientKind.RepeatingRadial, 0.0, asym_r, stops3[..],
            0.8, rgeom,
        ) == raven::GfxError.Ok,
        "3-stop repeating radial gradient with geom ok",
    );
    t.assert_true(
        (dl.cmds[g_idx1].flags & raven::DL_FLAG_GRAD_RADIAL_GEOM) != 0,
        "radial geom flag set",
    );
    t.assert_eq(dl.cmds[g_idx1].text_len, 60, "16B radii + 16B rgeom + 4B hdr + 24B stops = 60B");

    t.assert_true(
        raven::dl_push_gradient(
            dl, 0.0, 0.0, 100.0, 50.0, raven::GradientKind.Linear, nan_f, uni_r, stops2[..],
        ) == raven::GfxError.InvalidArg,
        "NaN gradient angle rejected",
    );
    t.assert_true(
        raven::dl_push_gradient(
            dl, 0.0, 0.0, 100.0, 50.0, raven::GradientKind.Linear, 90.0, uni_r, stops2[0..1],
        ) == raven::GfxError.InvalidArg,
        "1-stop gradient rejected",
    );

    // Inset shadow & image subrect validation.
    let is_idx = dl.cmds.len;
    t.assert_true(
        raven::dl_push_inset_shadow(dl, 0.0, 0.0, 80.0, 40.0, uni_r, 0.0, 0.0, 6.0, 0.0, 0x00000060)
            == raven::GfxError.Ok,
        "symmetric inset shadow fast path ok",
    );
    t.assert_eq(dl.cmds[is_idx].text_len, 0, "symmetric uniform inset shadow uses 0 sideband");
    t.assert_true(
        raven::dl_push_inset_shadow(dl, 0.0, 0.0, 80.0, 40.0, asym_r, 2.0, 3.0, 6.0, 1.0, 0x00000060)
            == raven::GfxError.Ok,
        "offset 4-corner inset shadow ok",
    );
    t.assert_true(
        raven::dl_push_inset_shadow(dl, 0.0, 0.0, 80.0, 40.0, uni_r, nan_f, 0.0, 6.0, 0.0, 0x00000060)
            == raven::GfxError.InvalidArg,
        "NaN inset shadow rejected",
    );
    t.assert_true(
        raven::dl_push_image_subrect(
            dl, 5, 0.0, 0.0, 32.0, 32.0, raven::UvRect { u0: 0.25, v0: 0.25, u1: 0.75, v1: 0.75 },
        ) == raven::GfxError.Ok,
        "valid image subrect ok",
    );
    t.assert_true(
        raven::dl_push_image_subrect(
            dl, 5, 0.0, 0.0, 32.0, 32.0, raven::UvRect { u0: 0.8, v0: 0.0, u1: 0.2, v1: 1.0 },
        ) == raven::GfxError.InvalidArg,
        "inverted UV subrect rejected",
    );
    t.assert_true(
        raven::dl_push_image_subrect(
            dl, 5, 0.0, 0.0, 32.0, 32.0, raven::UvRect { u0: 0.0, v0: 0.0, u1: inf_f, v1: 1.0 },
        ) == raven::GfxError.InvalidArg,
        "Inf UV subrect rejected",
    );
}

fn test_v030_transform_and_layer_limits(t: lit::T&) {
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let nan_f = binary::f32_of_bits(0x7FC00000);
    t.assert_true(
        raven::dl_push_transform(dl, raven::Transform2D { a: nan_f, .. }) == raven::GfxError.InvalidArg,
        "NaN transform rejected",
    );
    t.assert_true(
        raven::dl_push_layer(dl, 0.0, 0.0, 50.0, 50.0, nan_f) == raven::GfxError.InvalidArg,
        "NaN layer opacity rejected",
    );
    t.assert_true(raven::dl_pop_transform(dl) == raven::GfxError.Ok && dl.cmds.len == 0, "pop transform at 0 no-op");
    t.assert_true(raven::dl_pop_layer(dl) == raven::GfxError.Ok && dl.cmds.len == 0, "pop layer at 0 no-op");
    for _ in 32 {
        t.assert_true(
            raven::dl_push_transform(dl, raven::Transform2D { tx: 1.0, .. }) == raven::GfxError.Ok,
            "transform push within 32 ok",
        );
    }
    t.assert_true(
        raven::dl_push_transform(dl, raven::Transform2D { .. }) == raven::GfxError.LimitExceeded,
        "33rd transform push fails closed",
    );
    t.assert_true(raven::dl_balance_transforms(dl) == raven::GfxError.Ok, "balance transforms ok");
    t.assert_eq(dl.transform_depth, 0, "transform_depth back to 0");

    for _ in 16 {
        t.assert_true(
            raven::dl_push_layer(dl, 0.0, 0.0, 20.0, 20.0, 0.5) == raven::GfxError.Ok,
            "layer push within 16 ok",
        );
    }
    t.assert_true(
        raven::dl_push_layer(dl, 0.0, 0.0, 20.0, 20.0, 0.5) == raven::GfxError.LimitExceeded,
        "17th layer push fails closed",
    );
    t.assert_true(raven::dl_balance_layers(dl) == raven::GfxError.Ok, "balance layers ok");
    t.assert_eq(dl.layer_depth, 0, "layer_depth back to 0");

    // Uniform-radius layer must emit DL_FLAG_RADII4 + 16B sideband (p0 stores opacity, not radius).
    let l_zero = dl.cmds.len;
    t.assert_true(
        raven::dl_push_layer(dl, 0.0, 0.0, 64.0, 64.0, 1.0, raven::LAYER_MODE_BACKDROP) == raven::GfxError.Ok,
        "zero-radius backdrop layer ok",
    );
    t.assert_eq(dl.cmds[l_zero].flags & raven::DL_FLAG_RADII4, 0, "zero-radius layer omits DL_FLAG_RADII4");
    t.assert_eq(dl.cmds[l_zero].text_len, 0, "zero-radius layer uses 0 sideband");
    let l_uni = dl.cmds.len;
    let r_uni = raven::CornerRadii { tl: 16.0, tr: 16.0, br: 16.0, bl: 16.0 };
    t.assert_true(
        raven::dl_push_layer(dl, 0.0, 0.0, 64.0, 64.0, 0.75, raven::LAYER_MODE_BACKDROP, 8.0, 0xFFFFFF40, r_uni)
            == raven::GfxError.Ok,
        "uniform-radius backdrop layer ok",
    );
    t.assert_true(
        (dl.cmds[l_uni].flags & raven::DL_FLAG_RADII4) != 0,
        "uniform-radius layer sets DL_FLAG_RADII4",
    );
    t.assert_eq(dl.cmds[l_uni].text_len, 16, "uniform-radius layer encodes 16B radii sideband");
    t.assert_true(raven::dl_balance_layers(dl) == raven::GfxError.Ok, "balance backdrop layers ok");
}

fn push_malformed_v030_cmds(dl: raven::DisplayList&, tex: u32) {
    let nan_f = binary::f32_of_bits(0x7FC00000);
    let inf_f = binary::f32_of_bits(0x7F800000);
    // Truncated & wrapping sideband spans + invalid UVs + NaN/Inf fields.
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_RECT, flags: raven::DL_FLAG_RADII4, w: 40.0, h: 40.0,
        rgba: 0xFF0000FF, text_start: 0, text_len: 8,
    });
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_RECT, flags: raven::DL_FLAG_RADII4, w: 40.0, h: 40.0,
        rgba: 0xFF0000FF, text_start: 0xFFFFFFF0, text_len: 16,
    });
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_GRADIENT, flags: raven::DL_FLAG_GRAD_RADIAL_GEOM, w: 40.0, h: 40.0,
        rgba: 0xFF0000FF, text_start: 0, text_len: 4,
    });
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_INSET_SHADOW, w: 40.0, h: 40.0, p1: 4.0,
        rgba: 0x00000080, text_start: 0, text_len: 4,
    });
    dl.cmds.push(raven::DisplayCmd {
        kind:        raven::CMD_IMAGE_SUBRECT, w: 40.0, h: 40.0, rgba: 0xFFFFFFFF,
        resource_id: tex, text_start: 0, text_len: 4,
    });
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_PUSH_TRANSFORM, x: nan_f, h: inf_f,
    });
    // Extreme-scale (overflows coords to Inf) and zero-scale transforms + negative clip dims.
    let huge_stops: raven::GradientStop[2] = [
        raven::GradientStop { pos: -1.0e38, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 1.0e38, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_gradient(
        dl, 0.0, 0.0, 40.0, 40.0, raven::GradientKind.RepeatingLinear, 45.0,
        raven::CornerRadii { .. }, huge_stops[..],
    );
    let _ = raven::dl_push_gradient(
        dl, 0.0, 0.0, 40.0, 40.0, raven::GradientKind.RepeatingRadial, 0.0,
        raven::CornerRadii { .. }, huge_stops[..], 1.0,
        raven::RadialGradientGeom { cx: 0.5, cy: 0.5, rx: 1.0e-5, ry: 1.0e-5, explicit: true },
    );
    let _ = raven::dl_push_inset_shadow(
        dl, 0.0, 0.0, 40.0, 40.0, raven::CornerRadii { .. }, 1.0e38, 1.0e38, 4.0, 1.0e38, 0x000000FF,
    );
    let _ = raven::dl_push_transform(dl, raven::Transform2D { a: 1.0e30, d: 1.0e30, tx: 1.0e30, ty: 1.0e30, .. });
    dl.cmds.push(raven::DisplayCmd { kind: raven::CMD_PUSH_CLIP, x: 10.0, y: 10.0, w: -50.0, h: -20.0 });
    let _ = raven::dl_push_rect_radii(
        dl, 10.0, 10.0, 1.0e20, 1.0e20, raven::CornerRadii { tl: 1.0e19, tr: 0.0, br: 0.0, bl: 0.0 }, 0xFF0000FF,
    );
    let _ = raven::dl_push_gradient(
        dl, 10.0, 10.0, 1.0e20, 1.0e20, raven::GradientKind.Linear, 90.0,
        raven::CornerRadii { .. }, huge_stops[..],
    );
    let _ = raven::dl_pop_clip(dl);
    let _ = raven::dl_pop_transform(dl);
    let _ = raven::dl_push_transform(dl, raven::Transform2D { a: 0.0, d: 0.0, .. });
    let _ = raven::dl_push_rect(dl, 0.0, 0.0, 40.0, 40.0, 4.0, 0x00FF00FF);
    let _ = raven::dl_push_gradient(
        dl, 0.0, 0.0, 40.0, 40.0, raven::GradientKind.Linear, 90.0,
        raven::CornerRadii { .. }, huge_stops[..],
    );
    let _ = raven::dl_pop_transform(dl);
    // Nested opacity=0.0 layer inside outer layer must suppress text replay.
    let _ = raven::dl_push_layer(dl, 0.0, 0.0, 60.0, 30.0, 0.8, raven::LAYER_MODE_OPACITY);
    let _ = raven::dl_push_layer(dl, 0.0, 0.0, 60.0, 30.0, 0.0, raven::LAYER_MODE_OPACITY);
    let _ = raven::dl_push_text(dl, 0, 14.0, 4.0, 4.0, "Hidden", 0xFFFFFFFF);
    let _ = raven::dl_pop_layer(dl);
    let _ = raven::dl_pop_layer(dl);

    // Malformed v0.4.0 commands: conflicting RADII4|RADII8, truncated RADII8, extreme backdrop dims.
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_RECT, flags: raven::DL_FLAG_RADII4 | raven::DL_FLAG_RADII8,
        w:    40.0, h: 40.0, rgba: 0xFF0000FF, text_start: 0, text_len: 32,
    });
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_RECT, flags: raven::DL_FLAG_RADII8,
        w:    40.0, h: 40.0, rgba: 0xFF0000FF, text_start: 0, text_len: 16,
    });
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_PUSH_LAYER, flags: (raven::LAYER_MODE_BACKDROP << 8),
        x:    0.0, y: 0.0, w: 1.0e38, h: 1.0e38, p0: 1.0, p1: 8.0, rgba: 0xFFFFFF40,
    });
    dl.cmds.push(raven::DisplayCmd {
        kind: raven::CMD_SHADOW, flags: raven::DL_FLAG_SHADOW_CUTOUT,
        w:    40.0, h: 40.0, p1: 0.0, rgba: 0xFF0000FF, text_start: 0, text_len: 8,
    });
    dl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_LAYER });

    dl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_TRANSFORM });
    dl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_TRANSFORM });
    dl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_LAYER });
    for _ in 36 {
        dl.cmds.push(raven::DisplayCmd { kind: raven::CMD_PUSH_TRANSFORM, x: 1.0, h: 1.0 });
    }
    for _ in 20 {
        dl.cmds.push(raven::DisplayCmd { kind: raven::CMD_PUSH_LAYER, w: 20.0, h: 20.0, p0: 0.5 });
    }
}

fn test_v030_compositor_null_runtime_and_hardening(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr == raven::GfxError.LibraryNotFound {
        lit::skip(t, "Raven shared library not present; v0.3.0 runtime check skipped");
        return;
    }
    t.assert_true(ierr == raven::GfxError.Ok, "gfx_init ok for v0.3.0 runtime test");
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window("v0.3.0 Compositor", 320, 240);
    t.assert_true(werr == raven::GfxError.Ok, "window created");
    t.assert_true(raven::window_scale(win) > 0.0, "window_scale positive");

    var rgba_4x4: u8[64] = [200; 64];
    let tex = raven::texture_create_rgba(rgba_4x4[..], 4, 4);
    let svg = "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"32\" height=\"32\"><rect width=\"32\" height=\"32\" fill=\"#00ff00\"/></svg>";
    let svg_tex = raven::texture_create_svg(svg, 1.0);
    let f_def = raven::font_default();
    t.assert_true(tex != 0 && svg_tex != 0, "RGBA and SVG textures created");

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let r_quad = raven::CornerRadii { tl: 16.0, tr: 4.0, br: 12.0, bl: 0.0 };
    let r_big = raven::CornerRadii { tl: 36.0, tr: 0.0, br: 0.0, bl: 0.0 };
    let stops: raven::GradientStop[3] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.5, rgba: 0x00FF00FF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_rect_radii(dl, 10.0, 10.0, 80.0, 50.0, r_quad, 0x334455FF);
    let _ = raven::dl_push_rect_radii(dl, 100.0, 10.0, 48.0, 48.0, r_big, 0x554433FF);
    let _ = raven::dl_push_rect_outline_radii(dl, 10.0, 10.0, 80.0, 50.0, r_quad, 2.0, 0xFFFFFFFF);
    let _ = raven::dl_push_shadow_ex(dl, 12.0, 14.0, 80.0, 50.0, r_quad, 8.0, 0x00000060, raven::ShadowCutout.Interior);
    let _ = raven::dl_push_inset_shadow(dl, 10.0, 10.0, 80.0, 50.0, r_quad, 2.0, 3.0, 8.0, 1.0, 0x00000070);
    let _ = raven::dl_push_gradient(
        dl, 10.0, 70.0, 120.0, 40.0, raven::GradientKind.Linear, 135.0, r_quad, stops[..],
    );
    let _ = raven::dl_push_gradient(
        dl, 140.0, 70.0, 100.0, 60.0, raven::GradientKind.Radial, 0.0, r_quad, stops[..], 1.0,
        raven::RadialGradientGeom { cx: 0.3, cy: 0.4, rx: 0.6, ry: 0.6, explicit: true },
    );
    let _ = raven::dl_push_rounded_clip(dl, 10.0, 120.0, 64.0, 64.0, r_quad);
    let _ = raven::dl_push_image(dl, svg_tex, 10.0, 120.0, 64.0, 64.0, 0xFFFFFFFF);
    let _ = raven::dl_push_image_subrect(
        dl, tex, 14.0, 124.0, 24.0, 24.0, raven::UvRect { u0: 0.0, v0: 0.0, u1: 0.5, v1: 0.5 },
    );
    let _ = raven::dl_pop_clip(dl);

    // Axis-aligned + rotated transforms & isolated opacity/blur/backdrop layers.
    let _ = raven::dl_push_transform(dl, raven::Transform2D { a: 1.2, d: 1.2, tx: 5.0, ty: 5.0, .. });
    let _ = raven::dl_push_rect_radii(dl, 0.0, 0.0, 20.0, 20.0, r_quad, 0xAABBCCFF);
    let _ = raven::dl_push_transform(dl, raven::Transform2D { a: 0.866, b: 0.5, c: -0.5, d: 0.866, tx: 100.0, ty: 20.0 });
    let _ = raven::dl_push_rect(dl, 0.0, 0.0, 30.0, 20.0, 0.0, 0xFF8800FF);
    let _ = raven::dl_push_rect(dl, 0.0, 0.0, 30.0, 20.0, 6.0, 0x0088FFFF);
    let _ = raven::dl_pop_transform(dl);
    let _ = raven::dl_pop_transform(dl);

    let _ = raven::dl_push_layer(dl, 180.0, 10.0, 100.0, 80.0, 0.5, raven::LAYER_MODE_OPACITY);
    let _ = raven::dl_push_rect(dl, 180.0, 10.0, 60.0, 60.0, 8.0, 0xFF0000FF);
    let _ = raven::dl_push_rect(dl, 200.0, 20.0, 60.0, 60.0, 8.0, 0x00FF00FF);
    let _ = raven::dl_push_text(dl, f_def, 14.0, 186.0, 30.0, "Layer", 0xFFFFFFFF);
    let _ = raven::dl_pop_layer(dl);

    let _ = raven::dl_push_layer(dl, 180.0, 100.0, 80.0, 50.0, 1.0, raven::LAYER_MODE_BLUR, 4.0);
    let _ = raven::dl_push_rect(dl, 190.0, 110.0, 40.0, 30.0, 4.0, 0xFFFFFFFF);
    let _ = raven::dl_pop_layer(dl);

    let _ = raven::dl_push_layer(dl, 180.0, 160.0, 80.0, 40.0, 1.0, raven::LAYER_MODE_BACKDROP, 8.0, 0xFFFFFF30, r_quad);
    let _ = raven::dl_pop_layer(dl);

    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "submit v0.3.0 DL ok");
    t.assert_true(raven::gfx_draw_frame(), "v0.3.0 frame 1 ok");
    t.assert_true(raven::gfx_draw_frame(), "v0.3.0 frame 2 ok (cache reuse)");

    // Malformed / adversarial commands must fail closed without crash.
    var bad = raven::DisplayList { .. };
    raven::init_display_list(bad);
    push_malformed_v030_cmds(bad, tex);
    t.assert_true(raven::submit_display_list(win, bad) == raven::GfxError.Ok, "submit malformed v0.3.0 DL ok");
    t.assert_true(raven::gfx_draw_frame(), "malformed v0.3.0 draw_frame safe");

    raven::texture_destroy(tex);
    raven::texture_destroy(svg_tex);
}

fn px_at(rgba: const u8[:], w: i32, x: i32, y: i32) -> u8, u8, u8, u8 {
    let off: i64 = ((y as i64) * w + x) * 4;
    guard off >= 0 && off + 3 < rgba.len else { return 0, 0, 0, 0; }
    return rgba[off], rgba[off + 1], rgba[off + 2], rgba[off + 3];
}

fn test_v030_vulkan_pixel_verification(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
        ui_scale:              1.0,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable; live GPU pixel verification skipped");
        return;
    }
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window_ex("v0.3.0 GPU", 256, 256, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden Vulkan window unavailable; pixel verification skipped");
        return;
    }
    raven::set_window_clear_color(win, 0x000000FF);

    // 2x1 atlas texture: left pixel red, right pixel blue.
    let atlas_px: u8[8] = [255, 0, 0, 255, 0, 0, 255, 255];
    let atlas_tex = raven::texture_create_rgba(atlas_px[..], 2, 1);
    let svg = "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"64\" height=\"64\"><rect width=\"64\" height=\"64\" fill=\"#00ff00\"/></svg>";
    let svg_tex = raven::texture_create_svg(svg, 1.0);

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    // 1. Asymmetric 4-corner rect at (0,0)-(64,64): tl=24 rounded, tr=0 sharp.
    let _ = raven::dl_push_rect_radii(
        dl, 0.0, 0.0, 64.0, 64.0,
        raven::CornerRadii { tl: 24.0, tr: 0.0, br: 0.0, bl: 0.0 },
        0xFF0000FF,
    );
    // 2. SVG inside uniform rounded clip at (80,0)-(144,64), r=24.
    let _ = raven::dl_push_clip(dl, 80.0, 0.0, 64.0, 64.0, 24.0);
    let _ = raven::dl_push_image(dl, svg_tex, 80.0, 0.0, 64.0, 64.0, 0xFFFFFFFF);
    let _ = raven::dl_pop_clip(dl);
    // 3. Linear gradient (90deg red->blue) at (0,80)-(64,144).
    let gstops: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_gradient(
        dl, 0.0, 80.0, 64.0, 64.0, raven::GradientKind.Linear, 90.0, raven::CornerRadii { .. }, gstops[..],
    );
    // 4. Image subrect sampling right blue half [0.5..1.0] at (80,80)-(144,144).
    let _ = raven::dl_push_image_subrect(
        dl, atlas_tex, 80.0, 80.0, 64.0, 64.0, raven::UvRect { u0: 0.5, v0: 0.0, u1: 1.0, v1: 1.0 },
    );
    // 5. Isolated opacity=0.5 layer with overlapping opaque red then opaque green at (0,160)-(64,224).
    let _ = raven::dl_push_layer(dl, 0.0, 160.0, 64.0, 64.0, 0.5, raven::LAYER_MODE_OPACITY);
    let _ = raven::dl_push_rect(dl, 0.0, 160.0, 64.0, 64.0, 0.0, 0xFF0000FF);
    let _ = raven::dl_push_rect(dl, 16.0, 176.0, 48.0, 48.0, 0.0, 0x00FF00FF);
    let _ = raven::dl_pop_layer(dl);
    // 6. Inset shadow on white box at (80,160)-(144,224).
    let _ = raven::dl_push_rect(dl, 80.0, 160.0, 64.0, 64.0, 0.0, 0xFFFFFFFF);
    let _ = raven::dl_push_inset_shadow(
        dl, 80.0, 160.0, 64.0, 64.0, raven::CornerRadii { .. }, 0.0, 12.0, 6.0, 0.0, 0x000000FF,
    );
    // 7. Nested opacity=0.0 layer inside outer opacity=0.8 layer suppresses replayed text at (160,0)-(224,64).
    let f_def = raven::font_default();
    let _ = raven::dl_push_layer(dl, 160.0, 0.0, 64.0, 64.0, 0.8, raven::LAYER_MODE_OPACITY);
    let _ = raven::dl_push_layer(dl, 160.0, 0.0, 64.0, 64.0, 0.0, raven::LAYER_MODE_OPACITY);
    let _ = raven::dl_push_text(dl, f_def, 32.0, 164.0, 12.0, "MMMM", 0xFFFFFFFF);
    let _ = raven::dl_pop_layer(dl);
    let _ = raven::dl_pop_layer(dl);
    // 8. Uniform-radius (24px) backdrop layer at (160,80)-(224,144) preserves 24px corner radius (not opacity=1.0).
    let _ = raven::dl_push_layer(
        dl, 160.0, 80.0, 64.0, 64.0, 1.0, raven::LAYER_MODE_BACKDROP, 8.0, 0xFFFFFFFF,
        raven::CornerRadii { tl: 24.0, tr: 24.0, br: 24.0, bl: 24.0 },
    );
    let _ = raven::dl_pop_layer(dl);

    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "GPU submit ok");
    t.assert_true(raven::gfx_draw_frame(), "GPU draw_frame ok");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 230 || ch < 230 {
        lit::skip(t, "Vulkan capture unavailable");
        return;
    }
    // Check 1: asymmetric 4-corner rect (tl=24 rounded -> black at (2,2), tr=0 sharp -> red at (62,2)).
    let r1, _, _, _ = px_at(cap[..], cw, 2, 2);
    let r2, _, _, _ = px_at(cap[..], cw, 62, 2);
    t.assert_true(r1 < 16, "asymmetric rect tl corner is rounded/black");
    t.assert_true(r2 > 220, "asymmetric rect tr corner is sharp/red");
    // Check 2: SVG rounded-clip (corner (82,2) black, center (112,32) green).
    let _, sg1, _, _ = px_at(cap[..], cw, 82, 2);
    let _, sg2, _, _ = px_at(cap[..], cw, 112, 32);
    t.assert_true(sg1 < 16, "SVG corner is rounded-clipped on GPU");
    t.assert_true(sg2 > 220, "SVG center is green");
    // Check 3: linear gradient left red, right blue.
    let gl_r, _, gl_b, _ = px_at(cap[..], cw, 4, 112);
    let gr_r, _, gr_b, _ = px_at(cap[..], cw, 60, 112);
    t.assert_true(gl_r > 200 && gl_b < 50, "gradient left edge is red");
    t.assert_true(gr_b > 200 && gr_r < 50, "gradient right edge is blue");
    // Check 4: image subrect right half is blue (no red bleed).
    let sr_r, _, sr_b, _ = px_at(cap[..], cw, 112, 112);
    t.assert_true(sr_b > 200 && sr_r < 30, "CMD_IMAGE_SUBRECT samples blue right half");
    // Check 5: isolated opacity=0.5 overlap has ZERO red bleed-through (pure 50% green over black).
    let lr, lg, _, _ = px_at(cap[..], cw, 32, 192);
    t.assert_true(lr < 8 && lg > 100 && lg < 155, "isolated opacity layer prevents red bleed-through");
    // Check 6: inset shadow darkens top edge (112, 164) relative to center (112, 210).
    let is_top, _, _, _ = px_at(cap[..], cw, 112, 164);
    let is_bot, _, _, _ = px_at(cap[..], cw, 112, 210);
    t.assert_true(is_top < 80 && is_bot > 220, "inset shadow darkens top edge and leaves bottom white");
    // Check 7: nested opacity=0.0 layer suppresses replayed text pixels in (160..224, 0..64).
    var max_hidden_r: u8 = 0;
    for hy in 8..48 {
        for hx in 164..220 {
            let hr, _, _, _ = px_at(cap[..], cw, hx as! i32, hy as! i32);
            if hr > max_hidden_r { max_hidden_r = hr; }
        }
    }
    t.assert_true(max_hidden_r < 8, "nested opacity=0.0 layer suppresses replayed text");
    // Check 8: uniform-radius backdrop layer rounds corner (162, 82) while filling center (192, 112).
    let bd_cor, _, _, _ = px_at(cap[..], cw, 162, 82);
    let bd_ctr, _, _, _ = px_at(cap[..], cw, 192, 112);
    t.assert_true(bd_cor < 16 && bd_ctr > 40, "uniform-radius backdrop layer preserves corner radius");

    raven::texture_destroy(atlas_tex);
    raven::texture_destroy(svg_tex);
}

fn test_v040_elliptical_and_filter_builders(t: lit::T&) {
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let nan_f = binary::f32_of_bits(0x7FC00000);

    // Elliptical 50% on 240x120 emits DL_FLAG_RADII8 + 32B sideband.
    let ell = raven::EllipticalRadii {
        tl_x: 120.0, tl_y: 60.0, tr_x: 120.0, tr_y: 60.0,
        br_x: 120.0, br_y: 60.0, bl_x: 120.0, bl_y: 60.0,
    };
    let idx_r = dl.cmds.len;
    t.assert_true(
        raven::dl_push_rect_radii8(dl, 0.0, 0.0, 240.0, 120.0, ell, 0xFF0000FF) == raven::GfxError.Ok,
        "elliptical rect push ok",
    );
    t.assert_true((dl.cmds[idx_r].flags & raven::DL_FLAG_RADII8) != 0, "elliptical rect sets DL_FLAG_RADII8");
    t.assert_eq(dl.cmds[idx_r].text_len, 32, "elliptical rect writes 32B sideband");

    // Circular EllipticalRadii downgrades to uniform/RADII4 fast path.
    let circ = raven::EllipticalRadii {
        tl_x: 12.0, tl_y: 12.0, tr_x: 12.0, tr_y: 12.0,
        br_x: 12.0, br_y: 12.0, bl_x: 12.0, bl_y: 12.0,
    };
    let idx_c = dl.cmds.len;
    t.assert_true(
        raven::dl_push_rect_radii8(dl, 0.0, 0.0, 80.0, 80.0, circ, 0x00FF00FF) == raven::GfxError.Ok,
        "circular radii8 push ok",
    );
    t.assert_eq(dl.cmds[idx_c].flags & raven::DL_FLAG_RADII8, 0, "circular radii8 downgrades to uniform");
    t.assert_eq(dl.cmds[idx_c].text_len, 0, "circular uniform uses 0 sideband");

    // CSS §5.5 clamping scales oversized elliptical axes proportionally.
    let big_ell = raven::EllipticalRadii { tl_x: 200.0, tl_y: 100.0, tr_x: 200.0, tr_y: 100.0, .. };
    let clamped, _ = raven::dl_clamp_radii8(big_ell, 200.0, 100.0);
    t.assert_true(clamped.tl_x > 99.0 && clamped.tl_x < 101.0, "clamped tl_x == 100");
    t.assert_true(clamped.tl_y > 49.0 && clamped.tl_y < 51.0, "clamped tl_y == 50");

    // Zero on either axis makes corner square.
    let zero_y = raven::EllipticalRadii { tl_x: 20.0, tl_y: 0.0, .. };
    let cz, _ = raven::dl_clamp_radii8(zero_y, 100.0, 100.0);
    t.assert_true(cz.tl_x == 0.0 && cz.tl_y == 0.0, "zero ry zeroes rx");

    // Outline, shadow, inset shadow, gradient, glass, clip with elliptical radii.
    let stops: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    t.assert_true(
        raven::dl_push_rect_outline_radii8(dl, 0.0, 0.0, 120.0, 60.0, ell, 2.0, 0xFFFFFFFF) == raven::GfxError.Ok,
        "elliptical outline ok",
    );
    t.assert_true(
        raven::dl_push_shadow_radii8(dl, 0.0, 0.0, 120.0, 60.0, ell, 6.0, 0x00000080) == raven::GfxError.Ok,
        "elliptical shadow ok",
    );
    let idx_cut = dl.cmds.len;
    let r4_zero = raven::dl_radii8_from_radii4(raven::CornerRadii { .. });
    t.assert_true(
        raven::dl_push_shadow_cutout(
            dl, 0.0, 2.0, 80.0, 20.0, r4_zero, 0.0, 0xFF0000FF,
            0.0, 0.0, 80.0, 20.0, r4_zero,
        ) == raven::GfxError.Ok,
        "element-box shadow cutout ok",
    );
    t.assert_true(
        (dl.cmds[idx_cut].flags & raven::DL_FLAG_SHADOW_CUTOUT) != 0 && dl.cmds[idx_cut].text_len == 48,
        "shadow cutout encodes 48B element box + radii",
    );
    t.assert_true(
        raven::dl_push_inset_shadow_radii8(dl, 0.0, 0.0, 120.0, 60.0, ell, 0.0, 4.0, 4.0, 0.0, 0x00000080)
            == raven::GfxError.Ok,
        "elliptical inset shadow ok",
    );
    t.assert_true(
        raven::dl_push_gradient_radii8(
            dl, 0.0, 0.0, 120.0, 60.0, raven::GradientKind.Linear, 90.0, ell, stops[..],
        ) == raven::GfxError.Ok,
        "elliptical gradient ok",
    );
    t.assert_true(
        raven::dl_push_glass_radii8(dl, 0.0, 0.0, 120.0, 60.0, ell, 0xFFFFFF40) == raven::GfxError.Ok,
        "elliptical glass ok",
    );
    t.assert_true(
        raven::dl_push_rounded_clip_radii8(dl, 0.0, 0.0, 120.0, 60.0, ell) == raven::GfxError.Ok,
        "elliptical clip ok",
    );
    t.assert_true(raven::dl_pop_clip(dl) == raven::GfxError.Ok, "pop elliptical clip ok");

    // Color matrix & filter chain builders validation.
    let short_mat: f32[4] = [1.0, 0.0, 0.0, 0.0];
    t.assert_true(
        raven::dl_push_layer_color_matrix(dl, 0.0, 0.0, 40.0, 40.0, short_mat[..]) == raven::GfxError.InvalidArg,
        "short color matrix rejected",
    );
    let id_mat: f32[20] = [
        1.0, 0.0, 0.0, 0.0, 0.0,
        0.0, 1.0, 0.0, 0.0, 0.0,
        0.0, 0.0, 1.0, 0.0, 0.0,
        0.0, 0.0, 0.0, 1.0, 0.0,
    ];
    let idx_cm = dl.cmds.len;
    t.assert_true(
        raven::dl_push_layer_color_matrix(dl, 0.0, 0.0, 40.0, 40.0, id_mat[..], 1.0) == raven::GfxError.Ok,
        "color matrix layer ok",
    );
    t.assert_eq(dl.cmds[idx_cm].text_len, 80, "color matrix writes 80B sideband");
    t.assert_true(raven::dl_pop_layer(dl) == raven::GfxError.Ok, "pop color matrix ok");

    let bad_ops: raven::FilterOp[1] = [raven::FilterOp { kind: 99, p0: 1.0, .. }];
    t.assert_true(
        raven::dl_push_layer_filter_chain(dl, 0.0, 0.0, 40.0, 40.0, bad_ops[..]) == raven::GfxError.InvalidArg,
        "invalid filter op kind rejected",
    );
    let nan_ops: raven::FilterOp[1] = [raven::FilterOp { kind: raven::FILTER_OP_BLUR, p0: nan_f, .. }];
    t.assert_true(
        raven::dl_push_layer_filter_chain(dl, 0.0, 0.0, 40.0, 40.0, nan_ops[..]) == raven::GfxError.InvalidArg,
        "NaN filter op rejected",
    );
    let good_ops: raven::FilterOp[2] = [
        raven::FilterOp { kind: raven::FILTER_OP_BLUR, p0: 4.0, .. },
        raven::FilterOp { kind: raven::FILTER_OP_HUE_ROTATE, p0: 120.0, .. },
    ];
    let idx_fc = dl.cmds.len;
    t.assert_true(
        raven::dl_push_layer_filter_chain(dl, 0.0, 0.0, 40.0, 40.0, good_ops[..], 1.0) == raven::GfxError.Ok,
        "filter chain layer ok",
    );
    t.assert_eq(dl.cmds[idx_fc].text_len, 36, "2-op filter chain writes 36B sideband");
    t.assert_true(raven::dl_pop_layer(dl) == raven::GfxError.Ok, "pop filter chain ok");

    let idx_bd = dl.cmds.len;
    t.assert_true(
        raven::dl_push_layer_backdrop(dl, 0.0, 0.0, 120.0, 60.0, 6.0, 0xFFFFFF20, ell, good_ops[..])
            == raven::GfxError.Ok,
        "backdrop layer with elliptical radii and ops ok",
    );
    t.assert_eq(dl.cmds[idx_bd].text_len, 68, "backdrop writes 32B radii8 + 36B ops");
    t.assert_true(raven::dl_pop_layer(dl) == raven::GfxError.Ok, "pop backdrop ok");
}

fn test_v040_vulkan_pixel_verification(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
        ui_scale:              1.0,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable; v0.4.0 GPU pixel verification skipped");
        return;
    }
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window_ex("v0.4.0 GPU", 320, 320, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden Vulkan window unavailable; v0.4.0 pixel verification skipped");
        return;
    }
    raven::set_window_clear_color(win, 0x000000FF);

    // 4x4 white+alpha atlas: left 2 cols transparent, right 2 cols opaque white.
    var glyph_px: u8[64] = [0; 64];
    for gy in 4 {
        for gx in 2..4 {
            let off = (gy * 4 + gx) * 4;
            glyph_px[off] = 255;
            glyph_px[off + 1] = 255;
            glyph_px[off + 2] = 255;
            glyph_px[off + 3] = 255;
        }
    }
    let glyph_tex = raven::texture_create_rgba(glyph_px[..], 4, 4);

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);

    // 1. Elliptical 50% rect (240x120 at (10,10), rx=120, ry=60) in pure red.
    let ell = raven::EllipticalRadii {
        tl_x: 120.0, tl_y: 60.0, tr_x: 120.0, tr_y: 60.0,
        br_x: 120.0, br_y: 60.0, bl_x: 120.0, bl_y: 60.0,
    };
    let _ = raven::dl_push_rect_radii8(dl, 10.0, 10.0, 240.0, 120.0, ell, 0xFF0000FF);

    // 2a. Filter chain (blur=4 + grayscale=1) on red 40x40 rect at (20,160).
    let ops_bg: raven::FilterOp[2] = [
        raven::FilterOp { kind: raven::FILTER_OP_BLUR, p0: 4.0, .. },
        raven::FilterOp { kind: raven::FILTER_OP_GRAYSCALE, p0: 1.0, .. },
    ];
    let _ = raven::dl_push_layer_filter_chain(dl, 20.0, 160.0, 40.0, 40.0, ops_bg[..]);
    let _ = raven::dl_push_rect(dl, 20.0, 160.0, 40.0, 40.0, 0.0, 0xFF0000FF);
    let _ = raven::dl_pop_layer(dl);

    // 2b. Filter chain (hue-rotate=120deg + opacity=0.5) on red 40x40 rect at (90,160).
    let ops_ho: raven::FilterOp[2] = [
        raven::FilterOp { kind: raven::FILTER_OP_HUE_ROTATE, p0: 120.0, .. },
        raven::FilterOp { kind: raven::FILTER_OP_OPACITY, p0: 0.5, .. },
    ];
    let _ = raven::dl_push_layer_filter_chain(dl, 90.0, 160.0, 40.0, 40.0, ops_ho[..]);
    let _ = raven::dl_push_rect(dl, 90.0, 160.0, 40.0, 40.0, 0.0, 0xFF0000FF);
    let _ = raven::dl_pop_layer(dl);

    // 3. Backdrop layer with elliptical radii + blur=6 + grayscale=1 over red/blue split at (160,150)-(260,210).
    let _ = raven::dl_push_rect(dl, 160.0, 150.0, 50.0, 60.0, 0.0, 0xFF0000FF);
    let _ = raven::dl_push_rect(dl, 210.0, 150.0, 50.0, 60.0, 0.0, 0x0000FFFF);
    let bd_ell = raven::EllipticalRadii {
        tl_x: 40.0, tl_y: 25.0, tr_x: 40.0, tr_y: 25.0,
        br_x: 40.0, br_y: 25.0, bl_x: 40.0, bl_y: 25.0,
    };
    let ops_gray: raven::FilterOp[1] = [
        raven::FilterOp { kind: raven::FILTER_OP_GRAYSCALE, p0: 1.0, .. },
    ];
    let _ = raven::dl_push_layer_backdrop(
        dl, 170.0, 155.0, 80.0, 50.0, 6.0, 0xFFFFFF00, bd_ell, ops_gray[..],
    );
    let _ = raven::dl_pop_layer(dl);

    // 4a. Axis-aligned tinted CMD_IMAGE_SUBRECT (green tint) at (10,240,40,40).
    let _ = raven::dl_push_image_subrect(
        dl, glyph_tex, 10.0, 240.0, 40.0, 40.0,
        raven::UvRect { u0: 0.5, v0: 0.0, u1: 1.0, v1: 1.0 }, 0x00FF00FF,
    );

    // 4b. 45-degree rotated tinted CMD_IMAGE_SUBRECT (cyan tint) centered at (110,260).
    // Local bar (-20,-6)-(20,6) rotated +45deg about (110,260).
    let s45: f32 = 0.70710678;
    let _ = raven::dl_push_transform(
        dl, raven::Transform2D { a: s45, b: s45, c: -s45, d: s45, tx: 110.0, ty: 260.0 },
    );
    let _ = raven::dl_push_image_subrect(
        dl, glyph_tex, -20.0, -6.0, 40.0, 12.0,
        raven::UvRect { u0: 0.5, v0: 0.0, u1: 1.0, v1: 1.0 }, 0x00FFFFFF,
    );
    let _ = raven::dl_pop_transform(dl);

    // 5. Transparent element (170,240,80,30) with zero-blur hairline `box-shadow: 0 2px 0 0 #ff0000`:
    // shadow rect shifted +2px down to (170,242,80,30), element cutout at (170,240,80,30).
    let zero_r8 = raven::EllipticalRadii { .. };
    let _ = raven::dl_push_shadow_cutout(
        dl, 170.0, 242.0, 80.0, 30.0, zero_r8, 0.0, 0xFF0000FF,
        170.0, 240.0, 80.0, 30.0, zero_r8,
    );

    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "v0.4.0 GPU submit ok");
    t.assert_true(raven::gfx_draw_frame(), "v0.4.0 GPU draw_frame ok");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 270 || ch < 290 {
        lit::skip(t, "Vulkan capture unavailable");
        return;
    }

    // Check 1: elliptical 240x120 rect — (72,14) is outside ellipse (distinguishes from r=60 pill!), (130,14) inside.
    let e_out, _, _, _ = px_at(cap[..], cw, 72, 14);
    let e_in, _, _, _ = px_at(cap[..], cw, 130, 14);
    t.assert_true(e_out < 16, "elliptical 50% rect excludes (72,14) outside ellipse");
    t.assert_true(e_in > 220, "elliptical 50% rect fills (130,14) inside ellipse");

    // Check 2a: blur + grayscale filter chain — gray center + blurred halo outside original left edge (18,180).
    let fg_r, fg_g, fg_b, _ = px_at(cap[..], cw, 40, 180);
    let fg_dr = if fg_r > fg_g { fg_r - fg_g } else { fg_g - fg_r };
    let fg_db = if fg_g > fg_b { fg_g - fg_b } else { fg_b - fg_g };
    t.assert_true(fg_r > 30 && fg_r < 90 && fg_dr < 8 && fg_db < 8, "filter chain grayscale converts red to luma");
    let halo_r, _, _, _ = px_at(cap[..], cw, 18, 180);
    t.assert_true(halo_r > 6, "filter chain blur pads outside original box edge");

    // Check 2b: hue-rotate(120deg) + opacity(0.5) turns red into half-alpha green.
    let hr_r, hr_g, hr_b, _ = px_at(cap[..], cw, 110, 180);
    t.assert_true(hr_g > hr_r + 35 && hr_g > hr_b + 35 && hr_g > 45 && hr_g < 165, "hue-rotate + opacity shifts red to 50% green");

    // Check 3: elliptical backdrop filter — corner (172,157) stays red, center seam (210,180) is grayscaled & blurred.
    let bc_r, bc_g, bc_b, _ = px_at(cap[..], cw, 172, 157);
    t.assert_true(bc_r > 200 && bc_g < 20 && bc_b < 20, "backdrop honors elliptical corner clip");
    let bm_r, bm_g, bm_b, _ = px_at(cap[..], cw, 210, 180);
    let bm_dr = if bm_r > bm_g { bm_r - bm_g } else { bm_g - bm_r };
    let bm_db = if bm_g > bm_b { bm_g - bm_b } else { bm_b - bm_g };
    t.assert_true(bm_r > 15 && bm_dr < 10 && bm_db < 10, "backdrop applies blur + grayscale chain");

    // Check 4a: axis-aligned tinted CMD_IMAGE_SUBRECT -> pure green.
    let tg_r, tg_g, tg_b, _ = px_at(cap[..], cw, 30, 260);
    t.assert_true(tg_g > 220 && tg_r < 16 && tg_b < 16, "axis-aligned CMD_IMAGE_SUBRECT honors tint_rgba");

    // Check 4b: 45-deg rotated tinted CMD_IMAGE_SUBRECT -> cyan on diagonal, black on horizontal unrotated wing.
    let rc_r, rc_g, rc_b, _ = px_at(cap[..], cw, 110, 260);
    let rd_r, rd_g, rd_b, _ = px_at(cap[..], cw, 118, 268);
    let _, ro_g, ro_b, _ = px_at(cap[..], cw, 126, 260);
    t.assert_true(rc_r < 20 && rc_g > 200 && rc_b > 200, "rotated CMD_IMAGE_SUBRECT center is tinted cyan");
    t.assert_true(rd_r < 20 && rd_g > 180 && rd_b > 180, "rotated CMD_IMAGE_SUBRECT renders along 45deg diagonal");
    t.assert_true(ro_g < 16 && ro_b < 16, "rotated CMD_IMAGE_SUBRECT clears unrotated horizontal wing");

    // Check 5: transparent box with `box-shadow: 0 2px 0 0 #ff0000` -> interior (210,255) stays black,
    // 2px bottom hairline (210,271) is red.
    let sc_in_r, _, _, _ = px_at(cap[..], cw, 210, 255);
    let sc_bot_r, sc_bot_g, sc_bot_b, _ = px_at(cap[..], cw, 210, 271);
    t.assert_true(sc_in_r < 16, "shadow cutout keeps transparent element interior clear");
    t.assert_true(sc_bot_r > 200 && sc_bot_g < 20 && sc_bot_b < 20, "shadow cutout renders 2px bottom hairline red");

    raven::texture_destroy(glyph_tex);
}

fn test_v050_builders_and_limits(t: lit::T&) {
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let nan_f = binary::f32_of_bits(0x7FC00000);
    let uni_r = raven::CornerRadii { tl: 4.0, tr: 4.0, br: 4.0, bl: 4.0 };

    // 1. MAX_GRADIENT_STOPS raised from 8 to 32.
    t.assert_eq(raven::MAX_GRADIENT_STOPS, 32, "MAX_GRADIENT_STOPS == 32");
    var stops12: raven::GradientStop[12] = [raven::GradientStop { .. }; 12];
    for i in 12 {
        stops12[i] = raven::GradientStop {
            pos:  i / 11.0,
            rgba: if i < 4 { 0xFF0000FF } else if i < 8 { 0x00FF00FF } else { 0x0000FFFF },
        };
    }
    let idx_g12 = dl.cmds.len;
    t.assert_true(
        raven::dl_push_gradient(
            dl, 0.0, 0.0, 120.0, 40.0, raven::GradientKind.Linear, 90.0, uni_r, stops12[..],
        ) == raven::GfxError.Ok,
        "12-stop gradient accepted",
    );
    t.assert_eq(dl.cmds[idx_g12].text_len, 100, "12-stop gradient writes 4 + 12*8 = 100B sideband");

    var stops32: raven::GradientStop[32] = [raven::GradientStop { .. }; 32];
    for i in 32 {
        stops32[i] = raven::GradientStop { pos: i / 31.0, rgba: 0xFFFFFFFF };
    }
    let idx_g32 = dl.cmds.len;
    t.assert_true(
        raven::dl_push_gradient(
            dl, 0.0, 0.0, 120.0, 40.0, raven::GradientKind.Linear, 90.0, uni_r, stops32[..],
        ) == raven::GfxError.Ok,
        "32-stop gradient accepted",
    );
    t.assert_eq(dl.cmds[idx_g32].text_len, 260, "32-stop gradient writes 4 + 32*8 = 260B sideband");

    var stops33: raven::GradientStop[33] = [raven::GradientStop { .. }; 33];
    for i in 33 {
        stops33[i] = raven::GradientStop { pos: i / 32.0, rgba: 0xFFFFFFFF };
    }
    t.assert_true(
        raven::dl_push_gradient(
            dl, 0.0, 0.0, 120.0, 40.0, raven::GradientKind.Linear, 90.0, uni_r, stops33[..],
        ) == raven::GfxError.InvalidArg,
        "33-stop gradient rejected",
    );

    // 2. FILTER_OP_DROP_SHADOW (kind = 10) validation and sideband layout.
    t.assert_eq(raven::FILTER_OP_DROP_SHADOW, 10, "FILTER_OP_DROP_SHADOW == 10");
    let ds_only: raven::FilterOp[1] = [
        raven::FilterOp {
            kind: raven::FILTER_OP_DROP_SHADOW,
            p0:   6.0,
            p1:   8.0,
            p2:   4.0,
            rgba: 0x00FF00FF,
        },
    ];
    let idx_ds = dl.cmds.len;
    t.assert_true(
        raven::dl_push_layer_filter_chain(dl, 0.0, 0.0, 40.0, 40.0, ds_only[..]) == raven::GfxError.Ok,
        "drop-shadow filter chain ok",
    );
    t.assert_eq(dl.cmds[idx_ds].text_len, 24, "single drop-shadow writes 4 + 20 = 24B sideband");
    t.assert_true(raven::dl_pop_layer(dl) == raven::GfxError.Ok, "pop drop-shadow layer ok");

    let mixed_ops: raven::FilterOp[3] = [
        raven::FilterOp { kind: raven::FILTER_OP_BLUR, p0: 2.0, .. },
        raven::FilterOp {
            kind: raven::FILTER_OP_DROP_SHADOW,
            p0:   4.0,
            p1:   6.0,
            p2:   3.0,
            rgba: 0xFF0000FF,
        },
        raven::FilterOp { kind: raven::FILTER_OP_OPACITY, p0: 0.8, .. },
    ];
    let idx_mix = dl.cmds.len;
    t.assert_true(
        raven::dl_push_layer_filter_chain(dl, 0.0, 0.0, 40.0, 40.0, mixed_ops[..]) == raven::GfxError.Ok,
        "mixed blur + drop-shadow + opacity chain ok",
    );
    t.assert_eq(dl.cmds[idx_mix].text_len, 56, "mixed chain writes 4 + 16 + 20 + 16 = 56B sideband");
    t.assert_true(raven::dl_pop_layer(dl) == raven::GfxError.Ok, "pop mixed layer ok");

    let neg_blur: raven::FilterOp[1] = [
        raven::FilterOp {
            kind: raven::FILTER_OP_DROP_SHADOW,
            p0:   2.0,
            p1:   2.0,
            p2:   -1.0,
            rgba: 0x000000FF,
        },
    ];
    t.assert_true(
        raven::dl_push_layer_filter_chain(dl, 0.0, 0.0, 40.0, 40.0, neg_blur[..])
            == raven::GfxError.InvalidArg,
        "negative drop-shadow blur rejected",
    );
    let nan_ds: raven::FilterOp[1] = [
        raven::FilterOp {
            kind: raven::FILTER_OP_DROP_SHADOW,
            p0:   nan_f,
            p1:   2.0,
            p2:   4.0,
            rgba: 0x000000FF,
        },
    ];
    t.assert_true(
        raven::dl_push_layer_filter_chain(dl, 0.0, 0.0, 40.0, 40.0, nan_ds[..])
            == raven::GfxError.InvalidArg,
        "NaN drop-shadow offset rejected",
    );
    let bad_kind: raven::FilterOp[1] = [raven::FilterOp { kind: 11, p0: 1.0, .. }];
    t.assert_true(
        raven::dl_push_layer_filter_chain(dl, 0.0, 0.0, 40.0, 40.0, bad_kind[..])
            == raven::GfxError.InvalidArg,
        "unknown filter op kind 11 rejected",
    );
}

fn push_v050_test_scene(dl: raven::DisplayList&, quad_tex: u32) {
    let full_uv = raven::UvRect { u0: 0.0, v0: 0.0, u1: 1.0, v1: 1.0 };

    // 1a. rotate(180deg) (a=-1, d=-1) on CMD_IMAGE_SUBRECT at (10,10,60,60).
    let _ = raven::dl_push_transform(
        dl, raven::Transform2D { a: -1.0, b: 0.0, c: 0.0, d: -1.0, tx: 80.0, ty: 80.0 },
    );
    let _ = raven::dl_push_image_subrect(dl, quad_tex, 10.0, 10.0, 60.0, 60.0, full_uv);
    let _ = raven::dl_pop_transform(dl);

    // 1b. scale(-1, 1) (a=-1, d=1) on CMD_IMAGE_SUBRECT at (90,10,60,60).
    let _ = raven::dl_push_transform(
        dl, raven::Transform2D { a: -1.0, b: 0.0, c: 0.0, d: 1.0, tx: 240.0, ty: 0.0 },
    );
    let _ = raven::dl_push_image_subrect(dl, quad_tex, 90.0, 10.0, 60.0, 60.0, full_uv);
    let _ = raven::dl_pop_transform(dl);

    // 1c. rotate(180deg) on 90deg red->blue linear gradient at (170,10,60,60).
    let rb_stops: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_transform(
        dl, raven::Transform2D { a: -1.0, b: 0.0, c: 0.0, d: -1.0, tx: 400.0, ty: 80.0 },
    );
    let _ = raven::dl_push_gradient(
        dl, 170.0, 10.0, 60.0, 60.0, raven::GradientKind.Linear, 90.0,
        raven::CornerRadii { .. }, rb_stops[..],
    );
    let _ = raven::dl_pop_transform(dl);

    // 2. Edge-clamped backdrop-filter: blur(16px) over exact yellow rect (250,10,120,60) on black bg.
    let _ = raven::dl_push_rect(dl, 250.0, 10.0, 120.0, 60.0, 0.0, 0xFFFF00FF);
    let _ = raven::dl_push_layer_backdrop(dl, 250.0, 10.0, 120.0, 60.0, 16.0, 0xFFFFFF00);
    let _ = raven::dl_pop_layer(dl);

    // 3. 12-stop (>8) linear gradient at (10,90,240,40): red -> green -> blue.
    var stops12: raven::GradientStop[12] = [raven::GradientStop { .. }; 12];
    for i in 12 {
        stops12[i] = raven::GradientStop {
            pos:  i / 11.0,
            rgba: if i < 4 { 0xFF0000FF } else if i < 8 { 0x00FF00FF } else { 0x0000FFFF },
        };
    }
    let _ = raven::dl_push_gradient(
        dl, 10.0, 90.0, 240.0, 40.0, raven::GradientKind.Linear, 90.0,
        raven::CornerRadii { .. }, stops12[..],
    );

    // 4. FILTER_OP_DROP_SHADOW (dx=14, dy=12, blur=4, bright green) behind red 40x40 rect at (270,90).
    let ds_ops: raven::FilterOp[1] = [
        raven::FilterOp {
            kind: raven::FILTER_OP_DROP_SHADOW,
            p0:   14.0,
            p1:   12.0,
            p2:   4.0,
            rgba: 0x00FF00FF,
        },
    ];
    let _ = raven::dl_push_layer_filter_chain(dl, 270.0, 90.0, 40.0, 40.0, ds_ops[..]);
    let _ = raven::dl_push_rect(dl, 270.0, 90.0, 40.0, 40.0, 0.0, 0xFF0000FF);
    let _ = raven::dl_pop_layer(dl);

    // 5a-5b. GPU elliptical solid fill (10,160,120,60) and elliptical outline (140,160,120,60).
    let ell = raven::EllipticalRadii {
        tl_x: 60.0, tl_y: 30.0, tr_x: 60.0, tr_y: 30.0,
        br_x: 60.0, br_y: 30.0, bl_x: 60.0, bl_y: 30.0,
    };
    let _ = raven::dl_push_rect_radii8(dl, 10.0, 160.0, 120.0, 60.0, ell, 0xFF00FFFF);
    let _ = raven::dl_push_rect_outline_radii8(dl, 140.0, 160.0, 120.0, 60.0, ell, 6.0, 0x00FFFFFF);

    // 5c. GPU 2-stop analytical linear gradient with uniform radius=12 at (270,160,100,60).
    let r12 = raven::CornerRadii { tl: 12.0, tr: 12.0, br: 12.0, bl: 12.0 };
    let _ = raven::dl_push_gradient(
        dl, 270.0, 160.0, 100.0, 60.0, raven::GradientKind.Linear, 90.0, r12, rb_stops[..],
    );

    // 5d. GPU 2-stop analytical radial gradient (white -> blue) at (10,240,80,80).
    let wb_stops: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFFFFFFFF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_gradient(
        dl, 10.0, 240.0, 80.0, 80.0, raven::GradientKind.Radial, 0.0,
        raven::CornerRadii { .. }, wb_stops[..], 1.0,
        raven::RadialGradientGeom { cx: 0.5, cy: 0.5, rx: 0.5, ry: 0.5, explicit: true },
    );

    // 5e. GPU analytical rounded outer shadow with interior self-cutout at (120,250,80,60).
    let _ = raven::dl_push_shadow_ex(
        dl, 120.0, 250.0, 80.0, 60.0, r12, 10.0, 0xFF0000FF, raven::ShadowCutout.Interior,
    );

    // 5f. GPU analytical rounded inset shadow on white box at (240,240,100,80).
    let _ = raven::dl_push_rect(dl, 240.0, 240.0, 100.0, 80.0, 12.0, 0xFFFFFFFF);
    let _ = raven::dl_push_inset_shadow(
        dl, 240.0, 240.0, 100.0, 80.0, r12, 0.0, 10.0, 8.0, 0.0, 0x000000FF,
    );
}

fn build_quad_test_atlas() -> u8[64] {
    var px: u8[64] = [0; 64];
    for y in 4 {
        for x in 4 {
            let off = (y * 4 + x) * 4;
            if y < 2 && x < 2 {
                px[off] = 255; px[off + 3] = 255;
            } else if y < 2 && x >= 2 {
                px[off + 1] = 255; px[off + 3] = 255;
            } else if y >= 2 && x < 2 {
                px[off + 2] = 255; px[off + 3] = 255;
            } else {
                px[off] = 255; px[off + 1] = 255; px[off + 2] = 255; px[off + 3] = 255;
            }
        }
    }
    return px;
}

fn test_v050_vulkan_and_null_verification(t: lit::T&) {
    // Part A: Pure-C11 fallback execution on GfxBackend.Null (no Vulkan shaders).
    let null_cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let nerr = raven::gfx_init(null_cfg);
    if nerr != raven::GfxError.LibraryNotFound {
        t.assert_true(nerr == raven::GfxError.Ok, "v0.5.0 Null backend init ok");
        let nwin, nwerr = raven::create_canvas_window("v0.5.0 Null", 384, 384);
        t.assert_true(nwerr == raven::GfxError.Ok, "v0.5.0 Null window created");
        let qpx = build_quad_test_atlas();
        let ntex = raven::texture_create_rgba(qpx[..], 4, 4);
        var ndl = raven::DisplayList { .. };
        raven::init_display_list(ndl);
        push_v050_test_scene(ndl, ntex);
        t.assert_true(raven::submit_display_list(nwin, ndl) == raven::GfxError.Ok, "v0.5.0 Null submit ok");
        t.assert_true(raven::gfx_draw_frame(), "v0.5.0 Null draw_frame ok (software fallback)");
        raven::texture_destroy(ntex);
        raven::gfx_shutdown();
    }

    // Part B: Live Vulkan GPU shader & pixel verification.
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
        ui_scale:              1.0,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable; v0.5.0 GPU pixel verification skipped");
        return;
    }
    defer raven::gfx_shutdown();
    raven::error_capture_enable(true);

    var win, werr = raven::create_canvas_window_ex("v0.5.0 GPU", 384, 384, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden Vulkan window unavailable; v0.5.0 pixel verification skipped");
        return;
    }
    raven::set_window_clear_color(win, 0x000000FF);

    let qpx = build_quad_test_atlas();
    let quad_tex = raven::texture_create_rgba(qpx[..], 4, 4);
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    push_v050_test_scene(dl, quad_tex);

    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "v0.5.0 GPU submit ok");
    t.assert_true(raven::gfx_draw_frame(), "v0.5.0 GPU draw_frame ok");

    // Verify zero Raven/Vulkan shader errors were reported during SPIR-V compilation & draw.
    var err_code: i32     = 0;
    var err_sev:  i32     = 0;
    var err_buf:  u8[256] = [0; 256];
    let _, has_err = raven::poll_error(err_code, err_sev, err_buf[..]);
    t.assert_false(has_err, "all 5 SPIR-V GPU shaders compiled & ran with zero Raven errors");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 380 || ch < 340 {
        lit::skip(t, "Vulkan capture unavailable");
        return;
    }

    // Check 1a: rotate(180deg) flips quad atlas diagonally (TL=white, TR=blue, BL=green, BR=red).
    let r1_tl, g1_tl, b1_tl, _ = px_at(cap[..], cw, 20, 20);
    let r1_tr, g1_tr, b1_tr, _ = px_at(cap[..], cw, 60, 20);
    let r1_bl, g1_bl, b1_bl, _ = px_at(cap[..], cw, 20, 60);
    let r1_br, g1_br, b1_br, _ = px_at(cap[..], cw, 60, 60);
    t.assert_true(r1_tl > 220 && g1_tl > 220 && b1_tl > 220, "rotate(180deg) TL is white");
    t.assert_true(b1_tr > 220 && r1_tr < 20 && g1_tr < 20, "rotate(180deg) TR is blue");
    t.assert_true(g1_bl > 220 && r1_bl < 20 && b1_bl < 20, "rotate(180deg) BL is green");
    t.assert_true(r1_br > 220 && g1_br < 20 && b1_br < 20, "rotate(180deg) BR is red");

    // Check 1b: scale(-1, 1) flips quad atlas horizontally (TL=green, TR=red, BL=white, BR=blue).
    let r2_tl, g2_tl, b2_tl, _ = px_at(cap[..], cw, 100, 20);
    let r2_tr, g2_tr, b2_tr, _ = px_at(cap[..], cw, 140, 20);
    t.assert_true(g2_tl > 220 && r2_tl < 20 && b2_tl < 20, "scale(-1,1) TL is green");
    t.assert_true(r2_tr > 220 && g2_tr < 20 && b2_tr < 20, "scale(-1,1) TR is red");

    // Check 1c: rotate(180deg) flips 90deg red->blue linear gradient to blue->red.
    let rg_l, _, bg_l, _ = px_at(cap[..], cw, 174, 40);
    let rg_r, _, bg_r, _ = px_at(cap[..], cw, 226, 40);
    t.assert_true(bg_l > 200 && rg_l < 50, "rotate(180deg) gradient left edge is blue");
    t.assert_true(rg_r > 200 && bg_r < 50, "rotate(180deg) gradient right edge is red");

    // Check 2: edge-clamped backdrop-filter: blur(16px) has ZERO dark border halo at corners/edges.
    let bd_tl_r, bd_tl_g, bd_tl_b, _ = px_at(cap[..], cw, 252, 12);
    let bd_tr_r, bd_tr_g, bd_tr_b, _ = px_at(cap[..], cw, 367, 12);
    let bd_bl_r, bd_bl_g, bd_bl_b, _ = px_at(cap[..], cw, 252, 67);
    let bd_ct_r, bd_ct_g, bd_ct_b, _ = px_at(cap[..], cw, 310, 40);
    t.assert_true(bd_tl_r > 240 && bd_tl_g > 240 && bd_tl_b < 15, "backdrop blur(16px) TL edge has zero halo");
    t.assert_true(bd_tr_r > 240 && bd_tr_g > 240 && bd_tr_b < 15, "backdrop blur(16px) TR edge has zero halo");
    t.assert_true(bd_bl_r > 240 && bd_bl_g > 240 && bd_bl_b < 15, "backdrop blur(16px) BL edge has zero halo");
    t.assert_true(bd_ct_r > 240 && bd_ct_g > 240 && bd_ct_b < 15, "backdrop blur(16px) center stays yellow");

    // Check 3: 12-stop gradient renders red -> green -> blue smoothly across (10..250, 90..130).
    let g12_lr, g12_lg, g12_lb, _ = px_at(cap[..], cw, 30, 110);
    let g12_mr, g12_mg, g12_mb, _ = px_at(cap[..], cw, 130, 110);
    let g12_rr, g12_rg, g12_rb, _ = px_at(cap[..], cw, 230, 110);
    t.assert_true(g12_lr > 220 && g12_lg < 20 && g12_lb < 20, "12-stop gradient left is red");
    t.assert_true(g12_mg > 220 && g12_mr < 20 && g12_mb < 20, "12-stop gradient middle is green");
    t.assert_true(g12_rb > 220 && g12_rr < 20 && g12_rg < 20, "12-stop gradient right is blue");

    // Check 4: FILTER_OP_DROP_SHADOW renders blurred offset green shadow behind opaque red box.
    let ds_in_r, ds_in_g, _, _ = px_at(cap[..], cw, 290, 110);
    let ds_sh_r, ds_sh_g, ds_sh_b, _ = px_at(cap[..], cw, 316, 134);
    let ds_op_r, ds_op_g, _, _ = px_at(cap[..], cw, 264, 84);
    t.assert_true(ds_in_r > 220 && ds_in_g < 20, "drop-shadow stays behind opaque red element");
    t.assert_true(ds_sh_g > 100 && ds_sh_r < 40 && ds_sh_b < 40, "drop-shadow renders offset green shadow outside box");
    t.assert_true(ds_op_r < 16 && ds_op_g < 16, "drop-shadow opposite corner remains clear");

    // Check 5a-5b: GPU elliptical solid fill + GPU elliptical outline.
    let ef_out, _, _, _ = px_at(cap[..], cw, 14, 164);
    let ef_in_r, ef_in_g, ef_in_b, _ = px_at(cap[..], cw, 70, 190);
    t.assert_true(ef_out < 16, "GPU elliptical fill excludes outer corner");
    t.assert_true(ef_in_r > 220 && ef_in_g < 20 && ef_in_b > 220, "GPU elliptical fill renders magenta center");

    let eo_out, _, _, _ = px_at(cap[..], cw, 144, 164);
    let eo_st_r, eo_st_g, eo_st_b, _ = px_at(cap[..], cw, 200, 163);
    let _, eo_in_g, eo_in_b, _ = px_at(cap[..], cw, 200, 190);
    t.assert_true(eo_out < 16, "GPU elliptical outline excludes outer corner");
    t.assert_true(eo_st_r < 20 && eo_st_g > 220 && eo_st_b > 220, "GPU elliptical outline strokes top arc");
    t.assert_true(eo_in_g < 16 && eo_in_b < 16, "GPU elliptical outline leaves interior hollow");

    // Check 5c: GPU 2-stop analytical linear gradient with rounded corners.
    let gl_cor, _, _, _ = px_at(cap[..], cw, 271, 161);
    let gl_lr, _, gl_lb, _ = px_at(cap[..], cw, 280, 190);
    let gl_mr, _, gl_mb, _ = px_at(cap[..], cw, 320, 190);
    let gl_rr, _, gl_rb, _ = px_at(cap[..], cw, 360, 190);
    t.assert_true(gl_cor < 16, "GPU linear gradient clips rounded corner");
    t.assert_true(gl_lr > 200 && gl_lb < 60, "GPU linear gradient left is red");
    t.assert_true(gl_mr > 90 && gl_mb > 90, "GPU linear gradient midpoint mixes red+blue");
    t.assert_true(gl_rb > 200 && gl_rr < 60, "GPU linear gradient right is blue");

    // Check 5d: GPU 2-stop analytical radial gradient.
    let gr_cr, gr_cg, gr_cb, _ = px_at(cap[..], cw, 50, 280);
    let gr_er, _, gr_eb, _ = px_at(cap[..], cw, 86, 280);
    t.assert_true(gr_cr > 210 && gr_cg > 210 && gr_cb > 210, "GPU radial gradient center is white");
    t.assert_true(gr_eb > 200 && gr_er < 60, "GPU radial gradient outer edge is blue");

    // Check 5e: GPU analytical rounded outer shadow with interior self-cutout.
    let sh_in, _, _, _ = px_at(cap[..], cw, 160, 280);
    let sh_gl, _, _, _ = px_at(cap[..], cw, 203, 280);
    t.assert_true(sh_in < 16, "GPU outer shadow self-cutout keeps interior clear");
    t.assert_true(sh_gl > 40, "GPU outer shadow renders blurred red halo outside edge");

    // Check 5f: GPU analytical rounded inset shadow with vertical offset.
    let is_cor, _, _, _ = px_at(cap[..], cw, 241, 241);
    let is_top, _, _, _ = px_at(cap[..], cw, 290, 245);
    let is_bot, _, _, _ = px_at(cap[..], cw, 290, 310);
    t.assert_true(is_cor < 16, "GPU inset shadow clips rounded corner");
    t.assert_true(is_top < 120 && is_bot > 220, "GPU inset shadow darkens top edge and leaves bottom white");

    raven::texture_destroy(quad_tex);
}

fn push_v051_gradient_aa_scene(dl: raven::DisplayList&) {
    let no_r = raven::CornerRadii { .. };

    // 1. 45deg repeating hard-stop linear gradient (200x100 at 10,10):
    //    repeating-linear-gradient(45deg, #1d4ed8 0px, #1d4ed8 14px, #93c5fd 14px, #93c5fd 28px)
    //    grad_len = (200 + 100) / sqrt(2) = 212.132034
    let inv_gl: f32 = 1.0 / 212.132034;
    let diag_stops: raven::GradientStop[4] = [
        raven::GradientStop { pos: 0.0, rgba: 0x1D4ED8FF },
        raven::GradientStop { pos: 14.0 * inv_gl, rgba: 0x1D4ED8FF },
        raven::GradientStop { pos: 14.0 * inv_gl, rgba: 0x93C5FDFF },
        raven::GradientStop { pos: 28.0 * inv_gl, rgba: 0x93C5FDFF },
    ];
    let _ = raven::dl_push_gradient(
        dl, 10.0, 10.0, 200.0, 100.0, raven::GradientKind.RepeatingLinear, 45.0, no_r, diag_stops[..],
    );

    // 2. Axis-aligned 90deg integer hard-stop linear gradient (100x60 at 220,10): exact crisp edge at x=50.
    let axis_stops: raven::GradientStop[4] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.5, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.5, rgba: 0x0000FFFF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_gradient(
        dl, 220.0, 10.0, 100.0, 60.0, raven::GradientKind.Linear, 90.0, no_r, axis_stops[..],
    );

    // 3. Repeating hard-stop radial gradient (120x120 at 10,130, r=60px, 15px red / 15px blue rings).
    let rad_stops: raven::GradientStop[4] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.25, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.25, rgba: 0x0000FFFF },
        raven::GradientStop { pos: 0.5, rgba: 0x0000FFFF },
    ];
    let rgeom = raven::RadialGradientGeom { cx: 0.5, cy: 0.5, rx: 0.5, ry: 0.5, explicit: true };
    let _ = raven::dl_push_gradient(
        dl, 10.0, 130.0, 120.0, 120.0, raven::GradientKind.RepeatingRadial, 0.0, no_r, rad_stops[..],
        1.0, rgeom,
    );

    // 4. GPU 2-stop repeating linear (45deg) and repeating radial (center-protected wrap AA).
    let rep2_lin: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.2, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_gradient(
        dl, 150.0, 130.0, 120.0, 120.0, raven::GradientKind.RepeatingLinear, 45.0, no_r, rep2_lin[..],
    );
    let rep2_rad: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.4, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_gradient(
        dl, 280.0, 130.0, 90.0, 90.0, raven::GradientKind.RepeatingRadial, 0.0, no_r, rep2_rad[..],
        1.0, rgeom,
    );
}

fn check_v051_diag_stripe_aa(t: lit::T&, cap: const u8[:], cw: i32) {
    var dark_cnt:  i32 = 0;
    var light_cnt: i32 = 0;
    var aa_cnt:    i32 = 0;
    var bad_cnt:   i32 = 0;
    for y in 12..108 {
        for x in 12..208 {
            let r, g, b, _ = px_at(cap, cw, x as! i32, y as! i32);
            if r >= 27 && r <= 31 && g >= 76 && g <= 80 && b >= 214 && b <= 218 {
                dark_cnt += 1;
            } else if r >= 145 && r <= 149 && g >= 195 && g <= 199 && b >= 251 {
                light_cnt += 1;
            } else if r > 35 && r < 140 && g > 85 && g < 190 && b >= 218 && b <= 252 {
                aa_cnt += 1;
            } else if r < 25 || r > 152 || g < 74 || g > 202 || b < 212 {
                bad_cnt += 1;
            }
        }
    }
    t.assert_true(dark_cnt > 4000, "45deg repeating gradient dark stripe interiors stay pure #1d4ed8");
    t.assert_true(light_cnt > 4000, "45deg repeating gradient light stripe interiors stay pure #93c5fd");
    t.assert_true(aa_cnt > 250, "45deg repeating gradient renders antialiased diagonal seam pixels");
    t.assert_eq(bad_cnt, 0, "45deg repeating gradient produces zero out-of-range pixels");

    // Along y=60, every dark<->light stripe transition must pass through >= 1 intermediate AA pixel.
    var prev_state: i32 = 0;
    var hard_jumps: i32 = 0;
    var aa_seams:   i32 = 0;
    for x in 12..208 {
        let r, _, _, _ = px_at(cap, cw, x as! i32, 60);
        let st: i32 = if r <= 32 { 1 } else if r >= 144 { 2 } else { 3 };
        if (prev_state == 1 && st == 2) || (prev_state == 2 && st == 1) {
            hard_jumps += 1;
        }
        if st == 3 && prev_state != 3 {
            aa_seams += 1;
        }
        prev_state = st;
    }
    t.assert_eq(hard_jumps, 0, "45deg repeating gradient has zero un-antialiased hard jumps on scanline");
    t.assert_true(aa_seams >= 8, "both interior hard-stop and repeating wrap seams are antialiased");
}

fn check_v051_axis_and_radial_aa(t: lit::T&, cap: const u8[:], cw: i32) {
    // Axis-aligned 90deg integer hard stop at x = 220 + 50 = 270 stays razor crisp.
    let al_r, _, al_b, _ = px_at(cap, cw, 269, 40);
    let ar_r, _, ar_b, _ = px_at(cap, cw, 270, 40);
    t.assert_true(al_r > 250 && al_b < 5, "axis-aligned integer hard stop left pixel is pure red");
    t.assert_true(ar_b > 250 && ar_r < 5, "axis-aligned integer hard stop right pixel is pure blue");

    // Repeating radial hard-stop gradient: center stays pure red, rings alternate, diagonal seams AA.
    let rc_r, _, rc_b, _ = px_at(cap, cw, 70, 190);
    let rm_r, _, rm_b, _ = px_at(cap, cw, 92, 190);
    let ro_r, _, ro_b, _ = px_at(cap, cw, 108, 190);
    t.assert_true(rc_r > 250 && rc_b < 5, "repeating radial center stays pure red without wrap bleed");
    t.assert_true(rm_b > 250 && rm_r < 5, "repeating radial second ring interior is pure blue");
    t.assert_true(ro_r > 250 && ro_b < 5, "repeating radial third ring interior is pure red");

    var hard_ring_aa: i32 = 0;
    var wrap_ring_aa: i32 = 0;
    for y in 134..246 {
        for x in 14..126 {
            let r, _, b, _ = px_at(cap, cw, x as! i32, y as! i32);
            if r > 30 && b > 30 {
                let dx:    f32 = x + 0.5 - 70.0;
                let dy:    f32 = y + 0.5 - 190.0;
                let dist2: f32 = dx * dx + dy * dy;
                if dist2 >= 169.0 && dist2 <= 289.0 {
                    hard_ring_aa += 1;
                } else if dist2 >= 784.0 && dist2 <= 1024.0 {
                    wrap_ring_aa += 1;
                }
            }
        }
    }
    t.assert_true(hard_ring_aa >= 40, "repeating radial 15px hard-stop ring has smooth AA circumference");
    t.assert_true(wrap_ring_aa >= 80, "repeating radial 30px wrap ring has smooth AA circumference");

    // GPU 2-stop repeating linear shader (45deg at 150,130,120,120): zero hard blue->red wrap jumps.
    var gpu_wrap_jumps: i32 = 0;
    var gpu_wrap_seen:  i32 = 0;
    var prev_state:     i32 = 0;
    for x in 152..268 {
        let r, _, b, _ = px_at(cap, cw, x as! i32, 190);
        let st: i32 = if b > 200 && r < 55 { 1 } else if r > 200 && b < 55 { 2 } else { 3 };
        if prev_state == 1 && st == 2 {
            gpu_wrap_jumps += 1;
        }
        if prev_state == 3 && st == 2 {
            gpu_wrap_seen += 1;
        }
        prev_state = st;
    }
    t.assert_eq(gpu_wrap_jumps, 0, "GPU 2-stop repeating linear shader has zero hard wrap jumps");
    t.assert_true(gpu_wrap_seen >= 2, "GPU 2-stop repeating linear shader renders antialiased wrap seams");

    // GPU 2-stop repeating radial shader: center remains pure red (u < h protected).
    let g2_r, _, g2_b, _ = px_at(cap, cw, 325, 175);
    t.assert_true(g2_r > 240 && g2_b < 15, "GPU 2-stop repeating radial center stays pure red");
}

fn test_v051_gradient_hardstop_aa(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
        ui_scale:              1.0,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable; v0.5.1 gradient AA pixel test skipped");
        return;
    }
    defer raven::gfx_shutdown();
    raven::error_capture_enable(true);

    var win, werr = raven::create_canvas_window_ex("v0.5.1 Grad AA", 384, 280, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden Vulkan window unavailable; v0.5.1 gradient AA pixel test skipped");
        return;
    }
    raven::set_window_clear_color(win, 0x000000FF);

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    push_v051_gradient_aa_scene(dl);
    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "v0.5.1 GPU submit ok");
    t.assert_true(raven::gfx_draw_frame(), "v0.5.1 GPU draw_frame ok");

    var err_code: i32     = 0;
    var err_sev:  i32     = 0;
    var err_buf:  u8[256] = [0; 256];
    let _, has_err = raven::poll_error(err_code, err_sev, err_buf[..]);
    t.assert_false(has_err, "v0.5.1 gradient shaders compiled & ran with zero Raven errors");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 380 || ch < 260 {
        lit::skip(t, "Vulkan capture unavailable");
        return;
    }
    check_v051_diag_stripe_aa(t, cap[..], cw);
    check_v051_axis_and_radial_aa(t, cap[..], cw);
}

fn test_v060_builders_and_limits(t: lit::T&) {
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let nan_f = binary::f32_of_bits(0x7FC00000);
    let inf_f = binary::f32_of_bits(0x7F800000);

    // Constant ABI values.
    t.assert_eq(raven::DL_FLAG_GRAD_CONIC, 64, "DL_FLAG_GRAD_CONIC == 64");
    t.assert_eq(raven::CMD_PUSH_CLIP_PATH, 18, "CMD_PUSH_CLIP_PATH == 18");
    t.assert_eq(raven::CMD_MASK_CONTENT_SPLIT, 19, "CMD_MASK_CONTENT_SPLIT == 19");
    t.assert_eq(raven::LAYER_MODE_BLEND, 5, "LAYER_MODE_BLEND == 5");
    t.assert_eq(raven::LAYER_MODE_ALPHA_MASK, 6, "LAYER_MODE_ALPHA_MASK == 6");
    t.assert_eq(raven::BLEND_LUMINOSITY, 15, "BLEND_LUMINOSITY == 15");

    // 1. Conic gradient builders & validation.
    let stops2: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let no_r = raven::CornerRadii { .. };
    let idx_c0 = dl.cmds.len;
    t.assert_true(
        raven::dl_push_conic_gradient(dl, 0.0, 0.0, 80.0, 80.0, 45.0, no_r, stops2[..]) == raven::GfxError.Ok,
        "default-center conic gradient ok",
    );
    t.assert_true((dl.cmds[idx_c0].flags & raven::DL_FLAG_GRAD_CONIC) != 0, "conic sets DL_FLAG_GRAD_CONIC");
    t.assert_eq(dl.cmds[idx_c0].flags & raven::DL_FLAG_GRAD_RADIAL_GEOM, 0, "default center omits radial geom");
    t.assert_eq(dl.cmds[idx_c0].text_len, 0, "2-stop default-center conic uses 0 sideband");

    let idx_c1 = dl.cmds.len;
    let ell = raven::EllipticalRadii {
        tl_x: 12.0, tl_y: 6.0, tr_x: 12.0, tr_y: 6.0,
        br_x: 12.0, br_y: 6.0, bl_x: 12.0, bl_y: 6.0,
    };
    t.assert_true(
        raven::dl_push_conic_gradient_radii8(
            dl, 0.0, 0.0, 80.0, 80.0, 30.0, ell, stops2[..], 0.25, 0.75, true, 0.9,
        ) == raven::GfxError.Ok,
        "custom-center repeating conic radii8 ok",
    );
    t.assert_true(
        (dl.cmds[idx_c1].flags & raven::DL_FLAG_GRAD_CONIC) != 0
            && (dl.cmds[idx_c1].flags & raven::DL_FLAG_GRAD_REPEATING) != 0
            && (dl.cmds[idx_c1].flags & raven::DL_FLAG_GRAD_RADIAL_GEOM) != 0
            && (dl.cmds[idx_c1].flags & raven::DL_FLAG_RADII8) != 0,
        "conic radii8 sets conic+repeating+geom+radii8 flags",
    );
    t.assert_eq(dl.cmds[idx_c1].text_len, 48, "32B radii8 + 16B center geom = 48B");
    t.assert_true(
        raven::dl_push_conic_gradient(dl, 0.0, 0.0, 80.0, 80.0, 0.0, no_r, stops2[..], nan_f, 0.5)
            == raven::GfxError.InvalidArg,
        "NaN conic cx rejected",
    );

    // 2. Geometric clip-path builders, sideband sizes, and bounds.
    let idx_in = dl.cmds.len;
    t.assert_true(
        raven::dl_push_clip_path_inset(dl, 10.0, 10.0, 60.0, 40.0, ell) == raven::GfxError.Ok,
        "clip-path inset ok",
    );
    t.assert_eq(dl.cmds[idx_in].kind, raven::CMD_PUSH_CLIP_PATH, "inset emits CMD_PUSH_CLIP_PATH");
    t.assert_eq(dl.cmds[idx_in].text_len, 56, "inset sideband is 8 + 48 = 56B");
    let idx_ci = dl.cmds.len;
    t.assert_true(raven::dl_push_clip_path_circle(dl, 40.0, 40.0, 20.0) == raven::GfxError.Ok, "clip-path circle ok");
    t.assert_eq(dl.cmds[idx_ci].text_len, 20, "circle sideband is 8 + 12 = 20B");
    let idx_el = dl.cmds.len;
    t.assert_true(
        raven::dl_push_clip_path_ellipse(dl, 40.0, 40.0, 30.0, 15.0) == raven::GfxError.Ok,
        "clip-path ellipse ok",
    );
    t.assert_eq(dl.cmds[idx_el].text_len, 24, "ellipse sideband is 8 + 16 = 24B");
    let tri: raven::Point2D[3] = [
        raven::Point2D { x: 20.0, y: 10.0 },
        raven::Point2D { x: 40.0, y: 50.0 },
        raven::Point2D { x: 0.0, y: 50.0 },
    ];
    let idx_pg = dl.cmds.len;
    t.assert_true(
        raven::dl_push_clip_path_polygon(dl, tri[..], raven::CLIP_FILL_EVENODD) == raven::GfxError.Ok,
        "clip-path polygon ok",
    );
    t.assert_eq(dl.cmds[idx_pg].text_len, 32, "3-vert polygon sideband is 8 + 24 = 32B");
    t.assert_eq(dl.clip_depth, 4, "4 clip-paths increment clip_depth to 4");
    t.assert_true(raven::dl_balance_clips(dl) == raven::GfxError.Ok && dl.clip_depth == 0, "clip-paths pop via CMD_POP_CLIP");

    // Clip-path negative validation.
    t.assert_true(
        raven::dl_push_clip_path_circle(dl, 0.0, 0.0, -1.0) == raven::GfxError.InvalidArg,
        "negative circle radius rejected",
    );
    t.assert_true(
        raven::dl_push_clip_path_ellipse(dl, inf_f, 0.0, 10.0, 10.0) == raven::GfxError.InvalidArg,
        "Inf ellipse cx rejected",
    );
    t.assert_true(
        raven::dl_push_clip_path_polygon(dl, tri[0..2], raven::CLIP_FILL_NONZERO) == raven::GfxError.InvalidArg,
        "2-vertex polygon rejected",
    );
    t.assert_true(
        raven::dl_push_clip_path_polygon(dl, tri[..], 2) == raven::GfxError.InvalidArg,
        "invalid fill_rule=2 rejected",
    );
    var verts33: raven::Point2D[33] = [raven::Point2D { .. }; 33];
    t.assert_true(
        raven::dl_push_clip_path_polygon(dl, verts33[..], raven::CLIP_FILL_NONZERO) == raven::GfxError.InvalidArg,
        "33-vertex polygon rejected",
    );

    // 3. Blend & alpha-mask layer builders and validation.
    let idx_bl = dl.cmds.len;
    t.assert_true(
        raven::dl_push_layer_blend(dl, 0.0, 0.0, 60.0, 60.0, raven::BLEND_MULTIPLY, 0.8) == raven::GfxError.Ok,
        "blend layer ok",
    );
    t.assert_eq((dl.cmds[idx_bl].flags & raven::DL_FLAG_LAYER_MODE_MASK) >> 8, raven::LAYER_MODE_BLEND, "blend layer mode == 5");
    t.assert_true(dl.cmds[idx_bl].p1 == 1.0, "BLEND_MULTIPLY encoded in p1 == 1.0");
    t.assert_true(
        raven::dl_push_layer_blend(dl, 0.0, 0.0, 60.0, 60.0, 16, 1.0) == raven::GfxError.InvalidArg,
        "blend_mode=16 rejected",
    );
    let idx_am = dl.cmds.len;
    t.assert_true(
        raven::dl_push_layer_alpha_mask(dl, 0.0, 0.0, 60.0, 60.0) == raven::GfxError.Ok,
        "alpha-mask layer ok",
    );
    t.assert_eq((dl.cmds[idx_am].flags & raven::DL_FLAG_LAYER_MODE_MASK) >> 8, raven::LAYER_MODE_ALPHA_MASK, "alpha-mask mode == 6");
    let idx_sp = dl.cmds.len;
    t.assert_true(raven::dl_push_mask_split(dl) == raven::GfxError.Ok, "mask split ok");
    t.assert_eq(dl.cmds[idx_sp].kind, raven::CMD_MASK_CONTENT_SPLIT, "split emits CMD_MASK_CONTENT_SPLIT");
    t.assert_true(raven::dl_balance_layers(dl) == raven::GfxError.Ok && dl.layer_depth == 0, "layers balanced");
}

fn push_v060_conic_and_clip_scene(dl: raven::DisplayList&) {
    let no_r = raven::CornerRadii { .. };

    // 1a. 4-quadrant conic-gradient (0deg top clockwise: Red, Green, Blue, Yellow) at (10,10,100,100).
    let quad_stops: raven::GradientStop[8] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.25, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.25, rgba: 0x00FF00FF },
        raven::GradientStop { pos: 0.5, rgba: 0x00FF00FF },
        raven::GradientStop { pos: 0.5, rgba: 0x0000FFFF },
        raven::GradientStop { pos: 0.75, rgba: 0x0000FFFF },
        raven::GradientStop { pos: 0.75, rgba: 0xFFFF00FF },
        raven::GradientStop { pos: 1.0, rgba: 0xFFFF00FF },
    ];
    let _ = raven::dl_push_conic_gradient(dl, 10.0, 10.0, 100.0, 100.0, 0.0, no_r, quad_stops[..]);

    // 1b. Rotated from_deg=30deg hard-stop 2-half conic at (120,10,100,100) for diagonal & 0/360 wrap AA.
    let half_stops: raven::GradientStop[4] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.5, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.5, rgba: 0x0000FFFF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_conic_gradient(dl, 120.0, 10.0, 100.0, 100.0, 30.0, no_r, half_stops[..]);

    // 1c. Repeating conic-gradient (8 alternating red/blue wedges) at (230,10,100,100).
    let rep_stops: raven::GradientStop[4] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.125, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 0.125, rgba: 0x0000FFFF },
        raven::GradientStop { pos: 0.25, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_conic_gradient(
        dl, 230.0, 10.0, 100.0, 100.0, 0.0, no_r, rep_stops[..], 0.5, 0.5, true,
    );

    // 2a. clip-path: circle(40px at 50,170) clipping red 80x80 rect.
    let _ = raven::dl_push_clip_path_circle(dl, 50.0, 170.0, 40.0);
    let _ = raven::dl_push_rect(dl, 10.0, 130.0, 80.0, 80.0, 0.0, 0xFF0000FF);
    let _ = raven::dl_pop_clip(dl);

    // 2b. clip-path: ellipse(45px 25px at 150,170) clipping green 100x80 rect.
    let _ = raven::dl_push_clip_path_ellipse(dl, 150.0, 170.0, 45.0, 25.0);
    let _ = raven::dl_push_rect(dl, 100.0, 130.0, 100.0, 80.0, 0.0, 0x00FF00FF);
    let _ = raven::dl_pop_clip(dl);

    // 2c. clip-path: polygon(triangle, nonzero) clipping blue 90x90 rect.
    let tri: raven::Point2D[3] = [
        raven::Point2D { x: 250.0, y: 130.0 },
        raven::Point2D { x: 290.0, y: 210.0 },
        raven::Point2D { x: 210.0, y: 210.0 },
    ];
    let _ = raven::dl_push_clip_path_polygon(dl, tri[..], raven::CLIP_FILL_NONZERO);
    let _ = raven::dl_push_rect(dl, 205.0, 125.0, 90.0, 90.0, 0.0, 0x0000FFFF);
    let _ = raven::dl_pop_clip(dl);

    // 2d. clip-path: polygon(5-point star, evenodd) centered at (345,170), radius 40.
    let star: raven::Point2D[5] = [
        raven::Point2D { x: 345.0, y: 130.0 },
        raven::Point2D { x: 368.5, y: 202.4 },
        raven::Point2D { x: 307.0, y: 157.6 },
        raven::Point2D { x: 383.0, y: 157.6 },
        raven::Point2D { x: 321.5, y: 202.4 },
    ];
    let _ = raven::dl_push_clip_path_polygon(dl, star[..], raven::CLIP_FILL_EVENODD);
    let _ = raven::dl_push_rect(dl, 300.0, 125.0, 90.0, 90.0, 0.0, 0xFFFF00FF);
    let _ = raven::dl_pop_clip(dl);
}

fn push_v060_blend_and_mask_scene(dl: raven::DisplayList&, mask_tex: u32) {
    let no_r = raven::CornerRadii { .. };
    let full_uv = raven::UvRect { u0: 0.0, v0: 0.0, u1: 1.0, v1: 1.0 };

    // 3. mix-blend-mode over orange backdrop (#FF8040FF) across (10,230,380,50).
    let _ = raven::dl_push_rect(dl, 10.0, 230.0, 380.0, 50.0, 0.0, 0xFF8040FF);
    let _ = raven::dl_push_layer_blend(dl, 10.0, 230.0, 60.0, 50.0, raven::BLEND_MULTIPLY);
    let _ = raven::dl_push_rect(dl, 10.0, 230.0, 60.0, 50.0, 0.0, 0x80FF80FF);
    let _ = raven::dl_pop_layer(dl);

    let _ = raven::dl_push_layer_blend(dl, 80.0, 230.0, 60.0, 50.0, raven::BLEND_SCREEN);
    let _ = raven::dl_push_rect(dl, 80.0, 230.0, 60.0, 50.0, 0.0, 0x0080FFFF);
    let _ = raven::dl_pop_layer(dl);

    let _ = raven::dl_push_layer_blend(dl, 150.0, 230.0, 60.0, 50.0, raven::BLEND_DIFFERENCE);
    let _ = raven::dl_push_rect(dl, 150.0, 230.0, 60.0, 50.0, 0.0, 0xFF8040FF);
    let _ = raven::dl_pop_layer(dl);

    let _ = raven::dl_push_layer_blend(dl, 220.0, 230.0, 50.0, 50.0, raven::BLEND_DIFFERENCE);
    let _ = raven::dl_push_rect(dl, 220.0, 230.0, 50.0, 50.0, 0.0, 0xFFFFFFFF);
    let _ = raven::dl_pop_layer(dl);

    // Non-separable HSL blend mode: BLEND_COLOR with pure gray (#808080FF) desaturates backdrop to its Lum.
    let _ = raven::dl_push_layer_blend(dl, 280.0, 230.0, 50.0, 50.0, raven::BLEND_COLOR);
    let _ = raven::dl_push_rect(dl, 280.0, 230.0, 50.0, 50.0, 0.0, 0x808080FF);
    let _ = raven::dl_pop_layer(dl);

    // clip-path: inset with rounded corners at (270,295,110,55).
    let inset_r = raven::EllipticalRadii {
        tl_x: 16.0, tl_y: 16.0, tr_x: 16.0, tr_y: 16.0,
        br_x: 16.0, br_y: 16.0, bl_x: 16.0, bl_y: 16.0,
    };
    let _ = raven::dl_push_clip_path_inset(dl, 280.0, 305.0, 90.0, 35.0, inset_r);
    let _ = raven::dl_push_rect(dl, 270.0, 295.0, 110.0, 55.0, 0.0, 0xFF00FFFF);
    let _ = raven::dl_pop_clip(dl);

    // 4. LAYER_MODE_ALPHA_MASK: red->blue linear gradient clipped to white+alpha mask quads.
    let rb_stops: raven::GradientStop[2] = [
        raven::GradientStop { pos: 0.0, rgba: 0xFF0000FF },
        raven::GradientStop { pos: 1.0, rgba: 0x0000FFFF },
    ];
    let _ = raven::dl_push_layer_alpha_mask(dl, 10.0, 295.0, 160.0, 55.0);
    let _ = raven::dl_push_gradient(
        dl, 10.0, 295.0, 160.0, 55.0, raven::GradientKind.Linear, 90.0, no_r, rb_stops[..],
    );
    let _ = raven::dl_push_mask_split(dl);
    // Left half of mask_tex is 100% alpha white, right half is 50% alpha white.
    let uv_full_a = raven::UvRect { u0: 0.0, v0: 0.0, u1: 0.5, v1: 1.0 };
    let uv_half_a = raven::UvRect { u0: 0.5, v0: 0.0, u1: 1.0, v1: 1.0 };
    let _ = raven::dl_push_image_subrect(dl, mask_tex, 20.0, 305.0, 40.0, 35.0, uv_full_a);
    let _ = raven::dl_push_image_subrect(dl, mask_tex, 110.0, 305.0, 40.0, 35.0, uv_full_a);
    let _ = raven::dl_pop_layer(dl);

    // Half-alpha mask quad over solid green fill at (190,295,60,55).
    let _ = raven::dl_push_layer_alpha_mask(dl, 190.0, 295.0, 60.0, 55.0);
    let _ = raven::dl_push_rect(dl, 190.0, 295.0, 60.0, 55.0, 0.0, 0x00FF00FF);
    let _ = raven::dl_push_mask_split(dl);
    let _ = raven::dl_push_image_subrect(dl, mask_tex, 200.0, 305.0, 40.0, 35.0, uv_half_a);
    let _ = raven::dl_pop_layer(dl);
    let _ = full_uv;
}

fn check_v060_conic_pixels(t: lit::T&, cap: const u8[:], cw: i32) {
    // 1a: 4 quadrants (TR=red, BR=green, BL=blue, TL=yellow) + finite non-black center.
    let tr_r, tr_g, tr_b, _ = px_at(cap, cw, 85, 35);
    let br_r, br_g, br_b, _ = px_at(cap, cw, 85, 85);
    let bl_r, bl_g, bl_b, _ = px_at(cap, cw, 35, 85);
    let tl_r, tl_g, tl_b, _ = px_at(cap, cw, 35, 35);
    let ct_r, ct_g, ct_b, _ = px_at(cap, cw, 60, 60);
    t.assert_true(tr_r > 235 && tr_g < 15 && tr_b < 15, "conic Q1 (0-90deg) is red");
    t.assert_true(br_g > 235 && br_r < 15 && br_b < 15, "conic Q2 (90-180deg) is green");
    t.assert_true(bl_b > 235 && bl_r < 15 && bl_g < 15, "conic Q3 (180-270deg) is blue");
    t.assert_true(tl_r > 235 && tl_g > 235 && tl_b < 15, "conic Q4 (270-360deg) is yellow");
    t.assert_true((ct_r as i32) + ct_g + ct_b > 100, "conic center guarded without singularity");

    // 1b: from_deg=30deg hard-stop + 0/360deg wrap seams both produce smooth AA pixels.
    var wrap_aa: i32 = 0;
    var hard_aa: i32 = 0;
    for y in 15..105 {
        for x in 125..215 {
            let r, _, b, _ = px_at(cap, cw, x as! i32, y as! i32);
            if r > 30 && b > 30 {
                if y < 60 { wrap_aa += 1; } else { hard_aa += 1; }
            }
        }
    }
    t.assert_true(wrap_aa >= 15, "conic 0/360deg wrap seam has analytical AA");
    t.assert_true(hard_aa >= 15, "conic 180deg hard-stop seam has analytical AA");

    // 1c: repeating conic-gradient alternates 8 red/blue wedges around (280,60).
    let w0_r, _, w0_b, _ = px_at(cap, cw, 294, 26); // ~22.5deg -> red
    let w1_r, _, w1_b, _ = px_at(cap, cw, 314, 46); // ~67.5deg -> blue
    let w2_r, _, w2_b, _ = px_at(cap, cw, 314, 74); // ~112.5deg -> red
    let w3_r, _, w3_b, _ = px_at(cap, cw, 294, 94); // ~157.5deg -> blue
    t.assert_true(w0_r > 230 && w0_b < 20, "repeating conic wedge 0 is red");
    t.assert_true(w1_b > 230 && w1_r < 20, "repeating conic wedge 1 is blue");
    t.assert_true(w2_r > 230 && w2_b < 20, "repeating conic wedge 2 is red");
    t.assert_true(w3_b > 230 && w3_r < 20, "repeating conic wedge 3 is blue");
}

fn check_v060_clip_blend_mask_pixels(t: lit::T&, cap: const u8[:], cw: i32) {
    // 2a-2b: circle and ellipse clip-paths.
    let ci_in, _, _, _ = px_at(cap, cw, 50, 170);
    let ci_out, _, _, _ = px_at(cap, cw, 14, 134);
    t.assert_true(ci_in > 235 && ci_out < 15, "clip-path circle keeps center and clips corner");

    let _, el_in, _, _ = px_at(cap, cw, 185, 170);
    let _, el_out, _, _ = px_at(cap, cw, 150, 136);
    t.assert_true(el_in > 235 && el_out < 15, "clip-path ellipse keeps x-wing and clips y-outside");

    // 2c: triangle polygon clip-path (nonzero).
    let _, _, tr_in, _ = px_at(cap, cw, 250, 190);
    let _, _, tr_out_l, _ = px_at(cap, cw, 218, 140);
    let _, _, tr_out_r, _ = px_at(cap, cw, 282, 140);
    t.assert_true(tr_in > 235 && tr_out_l < 15 && tr_out_r < 15, "clip-path triangle keeps interior and clips outside");

    // 2d: 5-point star polygon clip-path (evenodd punches out center pentagon!).
    let st_hole_r, st_hole_g, _, _ = px_at(cap, cw, 345, 170);
    let st_tip_r, st_tip_g, _, _ = px_at(cap, cw, 345, 144);
    let st_out_r, st_out_g, _, _ = px_at(cap, cw, 305, 130);
    t.assert_true(st_hole_r < 15 && st_hole_g < 15, "evenodd star center pentagon is punched out");
    t.assert_true(st_tip_r > 230 && st_tip_g > 230, "evenodd star outer tip is filled yellow");
    t.assert_true(st_out_r < 15 && st_out_g < 15, "evenodd star outside corner is clipped");

    // 3: mix-blend-mode multiply, screen, difference over #FF8040.
    let bm_r, bm_g, bm_b, _ = px_at(cap, cw, 40, 255);
    t.assert_true(
        bm_r >= 120 && bm_r <= 136 && bm_g >= 120 && bm_g <= 136 && bm_b >= 24 && bm_b <= 40,
        "mix-blend-mode multiply matches W3C formula",
    );
    let bs_r, bs_g, bs_b, _ = px_at(cap, cw, 110, 255);
    t.assert_true(
        bs_r > 245 && bs_g >= 182 && bs_g <= 200 && bs_b > 245,
        "mix-blend-mode screen matches W3C formula",
    );
    let bd0_r, bd0_g, bd0_b, _ = px_at(cap, cw, 180, 255);
    t.assert_true(bd0_r < 10 && bd0_g < 10 && bd0_b < 10, "mix-blend-mode difference(C, C) == black");
    let bd1_r, bd1_g, bd1_b, _ = px_at(cap, cw, 245, 255);
    t.assert_true(
        bd1_r < 10 && bd1_g >= 120 && bd1_g <= 135 && bd1_b >= 184 && bd1_b <= 198,
        "mix-blend-mode difference(C, white) == 1 - C",
    );
    // HSL BLEND_COLOR with gray (#808080) over #FF8040 -> Lum = 0.3*1 + 0.59*0.5 + 0.11*0.25 = 0.6225 (~159).
    let bc_r, bc_g, bc_b, _ = px_at(cap, cw, 305, 255);
    t.assert_true(
        bc_r >= 150 && bc_r <= 168 && bc_g >= 150 && bc_g <= 168 && bc_b >= 150 && bc_b <= 168,
        "mix-blend-mode HSL color desaturates to backdrop luminance",
    );

    // clip-path: inset rounded corners.
    let in_ct_r, _, in_ct_b, _ = px_at(cap, cw, 325, 322);
    let in_co_r, _, in_co_b, _ = px_at(cap, cw, 282, 307);
    let in_ou_r, _, in_ou_b, _ = px_at(cap, cw, 274, 322);
    t.assert_true(in_ct_r > 235 && in_ct_b > 235, "clip-path inset keeps center magenta");
    t.assert_true(in_co_r < 15 && in_co_b < 15, "clip-path inset clips rounded corner");
    t.assert_true(in_ou_r < 15 && in_ou_b < 15, "clip-path inset clips outside inset box");

    // 4: LAYER_MODE_ALPHA_MASK red->blue gradient clipped to opaque + 50% alpha mask quads.
    let am_lr, _, am_lb, _ = px_at(cap, cw, 35, 322);
    let am_gr, am_gg, am_gb, _ = px_at(cap, cw, 85, 322);
    let am_rr, _, am_rb, _ = px_at(cap, cw, 135, 322);
    let _, am_hg, _, _ = px_at(cap, cw, 220, 322);
    let _, am_ho, _, _ = px_at(cap, cw, 193, 298);
    t.assert_true(am_lr > 180 && am_lb < 70, "alpha-mask left mask quad reveals red gradient");
    t.assert_true(am_gr < 15 && am_gg < 15 && am_gb < 15, "alpha-mask unmasked gap stays black");
    t.assert_true(am_rb > 180 && am_rr < 70, "alpha-mask right mask quad reveals blue gradient");
    t.assert_true(am_hg >= 115 && am_hg <= 140 && am_ho < 15, "alpha-mask 50% alpha scales source to ~50%");
}

fn build_alpha_mask_test_tex() -> u8[64] {
    var px: u8[64] = [0; 64];
    for y in 4 {
        for x in 4 {
            let off = (y * 4 + x) * 4;
            px[off] = 255;
            px[off + 1] = 255;
            px[off + 2] = 255;
            px[off + 3] = if x < 2 { 255 } else { 128 };
        }
    }
    return px;
}

fn test_v060_vulkan_and_null_verification(t: lit::T&) {
    let mpx = build_alpha_mask_test_tex();

    // Part A: Null backend execution including malformed v0.6.0 commands.
    let null_cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let nerr = raven::gfx_init(null_cfg);
    if nerr != raven::GfxError.LibraryNotFound {
        t.assert_true(nerr == raven::GfxError.Ok, "v0.6.0 Null init ok");
        let nwin, nwerr = raven::create_canvas_window("v0.6.0 Null", 400, 360);
        t.assert_true(nwerr == raven::GfxError.Ok, "v0.6.0 Null window ok");
        let ntex = raven::texture_create_rgba(mpx[..], 4, 4);
        var ndl = raven::DisplayList { .. };
        raven::init_display_list(ndl);
        push_v060_conic_and_clip_scene(ndl);
        push_v060_blend_and_mask_scene(ndl, ntex);
        // Malformed v0.6.0 commands (fail-closed, must not crash).
        ndl.cmds.push(raven::DisplayCmd {
            kind:  raven::CMD_GRADIENT,
            flags: raven::DL_FLAG_GRAD_CONIC | raven::DL_FLAG_GRAD_RADIAL,
            w:     40.0,
            h:     40.0,
        });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_PUSH_CLIP_PATH, text_start: 0, text_len: 4 });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_CLIP });
        ndl.cmds.push(raven::DisplayCmd {
            kind:  raven::CMD_PUSH_LAYER,
            flags: raven::LAYER_MODE_BLEND << 8,
            w:     40.0,
            h:     40.0,
            p0:    1.0,
            p1:    99.0,
        });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_LAYER });
        // Extreme out-of-range float p1 (guards against float-to-int overflow UB).
        ndl.cmds.push(raven::DisplayCmd {
            kind:  raven::CMD_PUSH_LAYER,
            flags: raven::LAYER_MODE_BLEND << 8,
            w:     40.0,
            h:     40.0,
            p0:    1.0,
            p1:    1.0e30,
        });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_RECT, w: 20.0, h: 20.0, rgba: 0xFF0000FF });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_LAYER });
        // Nested blend & alpha-mask with non-finite/zero dims and truncated radii fail closed.
        let nan_f = binary::f32_of_bits(0x7FC00000);
        let _ = raven::dl_push_layer(ndl, 0.0, 0.0, 60.0, 60.0, 1.0);
        ndl.cmds.push(raven::DisplayCmd {
            kind:     raven::CMD_PUSH_LAYER,
            flags:    (raven::LAYER_MODE_BLEND << 8) | raven::DL_FLAG_RADII8,
            x:        nan_f,
            w:        0.0,
            h:        20.0,
            p0:       1.0,
            p1:       1.0,
            text_len: 4,
        });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_RECT, w: 20.0, h: 20.0, rgba: 0x00FF00FF });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_LAYER });
        ndl.cmds.push(raven::DisplayCmd {
            kind:     raven::CMD_PUSH_LAYER,
            flags:    (raven::LAYER_MODE_ALPHA_MASK << 8) | raven::DL_FLAG_RADII8,
            w:        0.0,
            h:        20.0,
            p0:       1.0,
            text_len: 4,
        });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_RECT, w: 20.0, h: 20.0, rgba: 0x0000FFFF });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_MASK_CONTENT_SPLIT });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_RECT, w: 20.0, h: 20.0, rgba: 0xFFFFFFFF });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_LAYER });
        let _ = raven::dl_pop_layer(ndl);
        ndl.cmds.push(raven::DisplayCmd {
            kind:  raven::CMD_PUSH_LAYER,
            flags: raven::LAYER_MODE_ALPHA_MASK << 8,
            w:     40.0,
            h:     40.0,
            p0:    1.0,
        });
        ndl.cmds.push(raven::DisplayCmd { kind: raven::CMD_POP_LAYER });
        t.assert_true(raven::submit_display_list(nwin, ndl) == raven::GfxError.Ok, "v0.6.0 Null submit ok");
        t.assert_true(raven::gfx_draw_frame(), "v0.6.0 Null draw_frame ok");
        raven::texture_destroy(ntex);
        raven::gfx_shutdown();
    }

    // Part B: Live Vulkan pixel verification.
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
        ui_scale:              1.0,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable; v0.6.0 pixel verification skipped");
        return;
    }
    defer raven::gfx_shutdown();
    raven::error_capture_enable(true);

    var win, werr = raven::create_canvas_window_ex("v0.6.0 GPU", 400, 360, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden Vulkan window unavailable; v0.6.0 pixel verification skipped");
        return;
    }
    raven::set_window_clear_color(win, 0x000000FF);

    let mask_tex = raven::texture_create_rgba(mpx[..], 4, 4);
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    push_v060_conic_and_clip_scene(dl);
    push_v060_blend_and_mask_scene(dl, mask_tex);

    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "v0.6.0 GPU submit ok");
    t.assert_true(raven::gfx_draw_frame(), "v0.6.0 GPU draw_frame ok");

    var err_code: i32     = 0;
    var err_sev:  i32     = 0;
    var err_buf:  u8[256] = [0; 256];
    let _, has_err = raven::poll_error(err_code, err_sev, err_buf[..]);
    t.assert_false(has_err, "v0.6.0 draw completed with zero Raven errors");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 395 || ch < 355 {
        lit::skip(t, "Vulkan capture unavailable");
        return;
    }
    check_v060_conic_pixels(t, cap[..], cw);
    check_v060_clip_blend_mask_pixels(t, cap[..], cw);
    raven::texture_destroy(mask_tex);
}

fn push_crisp_stripes(
    dl:       raven::DisplayList&,
    x:        f32,
    y:        f32,
    pitch:    f32,
    count:    i32,
    len:      f32,
    vertical: bool,
) {
    for idx in count {
        let off = idx * pitch * 2.0;
        let rx = if vertical { x + off } else { x };
        let ry = if vertical { y } else { y + off };
        let rw = if vertical { pitch } else { len };
        let rh = if vertical { len } else { pitch };
        let _ = raven::dl_push_rect(dl, rx, ry, rw, rh, 0.0, 0xFFFFFFFF);
    }
}

fn assert_stripe_pair(
    t:       lit::T&,
    cap:     const u8[:],
    cw:      i32,
    on_x:    i32,
    on_y:    i32,
    off_x:   i32,
    off_y:   i32,
    min_on:  u8,
    max_on:  u8,
    msg_on:  const u8[:],
    msg_off: const u8[:],
) {
    let r_on, _, _, _ = px_at(cap, cw, on_x, on_y);
    let r_off, _, _, _ = px_at(cap, cw, off_x, off_y);
    t.assert_true(r_on >= min_on && r_on <= max_on, msg_on);
    t.assert_true(r_off < 12, msg_off);
}

fn test_tall_viewport_clipped_and_noop_layers(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
        ui_scale:              1.0,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable; tall layer verification skipped");
        return;
    }
    defer raven::gfx_shutdown();
    raven::error_capture_enable(true);

    var win, werr = raven::create_canvas_window_ex("Tall Layer Crispness", 640, 400, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden 640x400 Vulkan window unavailable; tall layer verification skipped");
        return;
    }
    raven::set_window_clear_color(win, 0x000000FF);

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);

    // Underlying red patch at (340, 100) to verify isolated nested blend does not leak to backdrop.
    let _ = raven::dl_push_rect(dl, 340.0, 100.0, 60.0, 60.0, 0.0, 0xFF0000FF);

    // 1. Tall 1280x10000 no-op OPACITY(1.0) layer without nested BLEND -> fast-path directly on painter.
    let _ = raven::dl_push_layer(dl, 0.0, 0.0, 1280.0, 10000.0, 1.0, raven::LAYER_MODE_OPACITY);
    push_crisp_stripes(dl, 40.0, 40.0, 1.0, 8, 40.0, true);
    push_crisp_stripes(dl, 80.0, 40.0, 1.0, 8, 40.0, false);
    let _ = raven::dl_pop_layer(dl);

    // 2. Tall 1280x10000 OPACITY(0.8) layer -> offscreen path clipped to 640x400 viewport (1:1).
    let _ = raven::dl_push_layer(dl, 0.0, 0.0, 1280.0, 10000.0, 0.8, raven::LAYER_MODE_OPACITY);
    push_crisp_stripes(dl, 160.0, 40.0, 2.0, 6, 40.0, true);
    push_crisp_stripes(dl, 220.0, 40.0, 2.0, 6, 40.0, false);
    let _ = raven::dl_pop_layer(dl);

    // 3. Scrolled tall 1280x10000 OPACITY(0.8) layer (ty = -3000) with stripes at local y=3200 -> screen y=200.
    let _ = raven::dl_push_transform(dl, raven::Transform2D { a: 1.0, d: 1.0, ty: -3000.0, .. });
    let _ = raven::dl_push_layer(dl, 0.0, 0.0, 1280.0, 10000.0, 0.8, raven::LAYER_MODE_OPACITY);
    push_crisp_stripes(dl, 160.0, 3200.0, 2.0, 6, 40.0, true);
    let _ = raven::dl_pop_layer(dl);
    let _ = raven::dl_pop_transform(dl);

    // 4. Tall 1280x10000 OPACITY(1.0) layer WITH nested LAYER_MODE_BLEND -> keeps isolation AND stays 1:1.
    let _ = raven::dl_push_layer(dl, 0.0, 0.0, 1280.0, 10000.0, 1.0, raven::LAYER_MODE_OPACITY);
    let _ = raven::dl_push_layer_blend(dl, 340.0, 100.0, 60.0, 60.0, raven::BLEND_MULTIPLY, 1.0);
    let _ = raven::dl_push_rect(dl, 340.0, 100.0, 60.0, 60.0, 0.0, 0x00FF00FF);
    let _ = raven::dl_pop_layer(dl);
    push_crisp_stripes(dl, 440.0, 100.0, 2.0, 6, 40.0, true);
    let _ = raven::dl_pop_layer(dl);

    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "tall layer submit ok");
    t.assert_true(raven::gfx_draw_frame(), "tall layer draw_frame ok");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 630 || ch < 390 {
        lit::skip(t, "640x400 Vulkan capture unavailable");
        return;
    }

    // Check 1: 1px vertical and horizontal stripes in opacity=1.0 fast-path stay razor sharp.
    assert_stripe_pair(
        t, cap[..], cw, 40, 60, 41, 60, 240, 255,
        "opacity=1.0 fast-path 1px vertical stripe stays white",
        "opacity=1.0 fast-path 1px vertical gap stays black",
    );
    assert_stripe_pair(
        t, cap[..], cw, 100, 40, 100, 41, 240, 255,
        "opacity=1.0 fast-path 1px horizontal stripe stays white",
        "opacity=1.0 fast-path 1px horizontal gap stays black",
    );

    // Check 2: 2px stripes in tall 1280x10000 opacity=0.8 layer stay crisp at 1:1 (~204 vs ~0).
    assert_stripe_pair(
        t, cap[..], cw, 160, 60, 162, 60, 190, 220,
        "tall opacity=0.8 layer vertical 2px stripe crisp 1:1",
        "tall opacity=0.8 layer vertical 2px gap unblurred",
    );
    assert_stripe_pair(
        t, cap[..], cw, 240, 40, 240, 42, 190, 220,
        "tall opacity=0.8 layer horizontal 2px stripe crisp 1:1",
        "tall opacity=0.8 layer horizontal 2px gap unblurred",
    );

    // Check 3: Scrolled tall layer (ty=-3000) renders local y=3200 crisply at screen y=200.
    assert_stripe_pair(
        t, cap[..], cw, 160, 220, 162, 220, 190, 220,
        "scrolled tall opacity=0.8 layer stripe crisp 1:1",
        "scrolled tall opacity=0.8 layer gap unblurred",
    );

    // Check 4: Isolation preserved for nested blend (stays green over red backdrop) + 2px stripe crisp.
    let iso_r, iso_g, iso_b, _ = px_at(cap[..], cw, 370, 130);
    t.assert_true(
        iso_r < 12 && iso_g > 240 && iso_b < 12,
        "opacity=1.0 layer with nested blend preserves isolation",
    );
    assert_stripe_pair(
        t, cap[..], cw, 440, 120, 442, 120, 240, 255,
        "opacity=1.0 layer with nested blend keeps 2px stripe crisp",
        "opacity=1.0 layer with nested blend keeps 2px gap black",
    );
}

fn test_hidpi_layer_crispness(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
        ui_scale:              2.0,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable; HiDPI layer verification skipped");
        return;
    }
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window_ex("HiDPI Layer", 400, 300, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden HiDPI Vulkan window unavailable; HiDPI verification skipped");
        return;
    }
    raven::set_window_clear_color(win, 0x000000FF);

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let _ = raven::dl_push_layer(dl, 0.0, 0.0, 400.0, 10000.0, 0.8, raven::LAYER_MODE_OPACITY);
    // 0.5 logical px wide rect -> 1 physical px at 2x HiDPI; fails to hit ~204 if rasterized at 1x.
    let _ = raven::dl_push_rect(dl, 70.0, 50.0, 0.5, 40.0, 0.0, 0xFFFFFFFF);
    let _ = raven::dl_pop_layer(dl);

    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "HiDPI submit ok");
    t.assert_true(raven::gfx_draw_frame(), "HiDPI draw_frame ok");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 790 || ch < 590 {
        lit::skip(t, "HiDPI Vulkan capture unavailable");
        return;
    }

    let eff_scale = cw / 400.0;
    let cx = (70.25 * eff_scale) as! i32;
    let cy = (70.0 * eff_scale) as! i32;
    let lx = (69.6 * eff_scale) as! i32;
    let rx = (70.9 * eff_scale) as! i32;
    let r_mid, _, _, _ = px_at(cap[..], cw, cx, cy);
    let r_left, _, _, _ = px_at(cap[..], cw, lx, cy);
    let r_right, _, _, _ = px_at(cap[..], cw, rx, cy);
    t.assert_true(r_mid >= 185 && r_mid <= 225, "HiDPI 2x layer renders 0.5-logical-px rect at full coverage");
    t.assert_true(r_left < 15 && r_right < 15, "HiDPI 2x layer keeps flanking physical pixels sharp");
}

fn test_svg_clip_path_transparency_and_scale(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable for SVG clipPath pixel test");
        return;
    }
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window_ex("SVG ClipPath Test", 160, 160, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden Vulkan window unavailable for SVG clipPath pixel test");
        return;
    }

    // Matches go.dev/images/gophers/ladder.svg structure: a white <rect> inside <defs><clipPath>.
    // Rimage_decode painted that clipPath rect as solid white; native Rtexture_create_from_svg
    // must keep corner pixels transparent while honoring the requested raster scale.
    let svg = "<svg width=\"40\" height=\"40\" viewBox=\"0 0 40 40\" fill=\"none\" xmlns=\"http://www.w3.org/2000/svg\"><g clip-path=\"url(#c0)\"><rect x=\"12\" y=\"12\" width=\"16\" height=\"16\" fill=\"#00cc44\"/></g><defs><clipPath id=\"c0\"><rect width=\"40\" height=\"40\" fill=\"white\"/></clipPath></defs></svg>";
    let tex1 = raven::texture_create_svg(svg, 1.0);
    let tex2 = raven::texture_create_svg(svg, 2.0);
    t.assert_true(tex1 != 0 && tex2 != 0, "SVG textures created at 1x and 2x scale");
    let w1, h1, ok1 = raven::texture_size(tex1);
    let w2, h2, ok2 = raven::texture_size(tex2);
    t.assert_true(ok1 && ok2 && w1 > 0 && h1 > 0 && w2 >= w1 && h2 >= h1, "SVG 2x texture honors scale >= 1x");
    defer raven::texture_destroy(tex1);
    defer raven::texture_destroy(tex2);

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let _ = raven::dl_push_rect(dl, 0.0, 0.0, 160.0, 160.0, 0.0, 0x0000FFFF);
    let _ = raven::dl_push_image(dl, tex1, 20.0, 20.0, 80.0, 80.0, 0xFFFFFFFF);
    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "SVG submit ok");
    t.assert_true(raven::gfx_draw_frame(), "SVG draw_frame ok");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 150 || ch < 150 {
        lit::skip(t, "SVG Vulkan capture unavailable");
        return;
    }
    let eff = cw / 160.0;
    let cr, cg, cb, _ = px_at(cap[..], cw, (24.0 * eff) as! i32, (24.0 * eff) as! i32);
    let mr, mg, mb, _ = px_at(cap[..], cw, (60.0 * eff) as! i32, (60.0 * eff) as! i32);
    t.assert_true(cb > 200 && cr < 30 && cg < 30, "SVG <defs><clipPath> white rect stays transparent over blue background");
    t.assert_true(mg > 150 && mr < 40 && mb < 80, "SVG green shape inside clipPath renders properly");
}

fn test_svg_rotated_and_clip_path_software_fallback(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
    };
    if raven::gfx_init(cfg) != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable for rotated SVG pixel test");
        return;
    }
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window_ex("SVG Rotated Test", 160, 160, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden Vulkan window unavailable for rotated SVG pixel test");
        return;
    }

    // Matches GitHub navbar .ButtonIcon__jioMke (octicon-triangle-right + transform: rotate(90deg)).
    // Without CPU pixel registration in tex_src_store, rotated GR_CMD_IMAGE vanishes in gr_soft_raster_cmd.
    let tri_svg = "<svg width=\"24\" height=\"24\" viewBox=\"0 0 24 24\" xmlns=\"http://www.w3.org/2000/svg\"><path d=\"M6 4l12 8-12 8z\" fill=\"#00cc44\"/></svg>";
    let clip_svg = "<svg width=\"40\" height=\"40\" viewBox=\"0 0 40 40\" fill=\"none\" xmlns=\"http://www.w3.org/2000/svg\"><g clip-path=\"url(#c0)\"><rect x=\"12\" y=\"12\" width=\"16\" height=\"16\" fill=\"#00cc44\"/></g><defs><clipPath id=\"c0\"><rect width=\"40\" height=\"40\" fill=\"white\"/></clipPath></defs></svg>";
    let tri_tex = raven::texture_create_svg(tri_svg, 1.0);
    let clip_tex = raven::texture_create_svg(clip_svg, 1.0);
    t.assert_true(tri_tex != 0 && clip_tex != 0, "rotated SVG textures created");
    defer raven::texture_destroy(tri_tex);
    defer raven::texture_destroy(clip_tex);

    let rot90 = raven::Transform2D {
        a:  0.0,
        b:  1.0,
        c:  -1.0,
        d:  0.0,
        tx: 160.0,
        ty: 0.0,
    };

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let _ = raven::dl_push_rect(dl, 0.0, 0.0, 160.0, 160.0, 0.0, 0x0000FFFF);
    let _ = raven::dl_push_transform(dl, rot90);
    let _ = raven::dl_push_image(dl, tri_tex, 40.0, 40.0, 80.0, 80.0, 0xFFFFFFFF);
    let _ = raven::dl_pop_transform(dl);
    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "rotated tri submit ok");
    t.assert_true(raven::gfx_draw_frame(), "rotated tri draw_frame ok");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 150 || ch < 150 {
        lit::skip(t, "Rotated SVG Vulkan capture unavailable");
        return;
    }
    let eff = cw / 160.0;
    let mr, mg, mb, _ = px_at(cap[..], cw, (80.0 * eff) as! i32, (80.0 * eff) as! i32);
    t.assert_true(mg > 150 && mr < 40 && mb < 80, "rotated SVG triangle renders via software fallback");

    // Rotated SVG with <defs><clipPath> white rect must keep corners transparent.
    raven::init_display_list(dl);
    let _ = raven::dl_push_rect(dl, 0.0, 0.0, 160.0, 160.0, 0.0, 0x0000FFFF);
    let _ = raven::dl_push_transform(dl, rot90);
    let _ = raven::dl_push_image(dl, clip_tex, 40.0, 40.0, 80.0, 80.0, 0xFFFFFFFF);
    let _ = raven::dl_pop_transform(dl);
    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "rotated clip submit ok");
    t.assert_true(raven::gfx_draw_frame(), "rotated clip draw_frame ok");
    let cw2, ch2, cok2 = raven::capture_window_rgba(win, cap);
    if !cok2 || cw2 < 150 || ch2 < 150 {
        lit::skip(t, "Rotated clip SVG Vulkan capture unavailable");
        return;
    }
    let eff2 = cw2 / 160.0;
    let cr, cg, cb, _ = px_at(cap[..], cw2, (46.0 * eff2) as! i32, (46.0 * eff2) as! i32);
    let mr2, mg2, mb2, _ = px_at(cap[..], cw2, (80.0 * eff2) as! i32, (80.0 * eff2) as! i32);
    t.assert_true(cb > 200 && cr < 30 && cg < 30, "rotated SVG clipPath corner stays transparent");
    t.assert_true(mg2 > 150 && mr2 < 40 && mb2 < 80, "rotated SVG clipPath green center renders");
}

fn test_v070_interactivity_uninit_and_null_events(t: lit::T&) {
    let dummy = raven::GfxWindow { .. };
    var tev = raven::GfxTouchEvent { .. };
    var gev = raven::GfxGestureEvent { .. };
    t.assert_true(
        raven::window_set_scroll_offset(dummy, 0.0, 10.0) == raven::GfxError.NotInitialized,
        "scroll offset rejects uninitialized",
    );
    t.assert_true(raven::window_refresh_hz(dummy) == 0.0, "refresh hz 0 uninitialized");
    t.assert_true(!raven::poll_touch_event(tev), "poll_touch_event false uninitialized");
    t.assert_true(!raven::poll_gesture_event(gev), "poll_gesture_event false uninitialized");
    t.assert_true(!raven::gfx_vsync(), "gfx_vsync false uninitialized");
    t.assert_true(raven::gfx_time_s() == 0.0, "gfx_time_s 0 uninitialized");
    t.assert_true(!raven::window_is_active(dummy), "window_is_active false uninitialized");
    raven::gfx_wake_up();
    raven::gfx_set_vsync(false);
    raven::window_set_continuous_redraw(dummy, true);
    raven::window_set_touch_events(dummy, true);
    raven::window_set_gesture_events(dummy, true);

    t.assert_true(
        raven::gfx_event_kind_from_u32(10) == raven::GfxEventKind.MouseEnter,
        "event kind 10 is MouseEnter",
    );
    t.assert_true(
        raven::gfx_event_kind_from_u32(11) == raven::GfxEventKind.MouseLeave,
        "event kind 11 is MouseLeave",
    );
    t.assert_true(
        raven::gfx_event_kind_from_u32(12) == raven::GfxEventKind.FocusGained,
        "event kind 12 is FocusGained",
    );
    t.assert_true(
        raven::gfx_event_kind_from_u32(13) == raven::GfxEventKind.FocusLost,
        "event kind 13 is FocusLost",
    );

    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_vsync:         true,
        disable_render_thread: true,
    };
    if raven::gfx_init(cfg) != raven::GfxError.Ok {
        lit::skip(t, "Raven shared library unavailable for v0.7.0 null tests");
        return;
    }
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window("Interactivity v0.7.0", 320, 240);
    t.assert_true(werr == raven::GfxError.Ok, "create null canvas window");
    defer raven::destroy_window(win);

    // Extra Raven-supported cursors.
    raven::set_cursor(win, raven::GfxCursor.Crosshair);
    raven::set_cursor(win, raven::GfxCursor.ResizeNWSE);
    raven::set_cursor(win, raven::GfxCursor.ResizeNESW);
    raven::set_cursor(win, raven::GfxCursor.Move);
    raven::set_cursor(win, raven::GfxCursor.NotAllowed);
    raven::set_cursor(win, raven::GfxCursor.None);
    raven::set_cursor(win, raven::GfxCursor.Arrow);

    // Vsync, timing, continuous redraw, refresh hz, wake-up.
    raven::gfx_set_vsync(false);
    t.assert_true(!raven::gfx_vsync(), "gfx_set_vsync(false) reflected");
    raven::gfx_set_vsync(true);
    t.assert_true(raven::gfx_vsync(), "gfx_set_vsync(true) reflected");
    raven::window_set_continuous_redraw(win, true);
    raven::window_set_continuous_redraw(win, false);
    raven::gfx_wake_up();
    t.assert_true(raven::gfx_time_s() >= 0.0, "gfx_time_s non-negative");
    t.assert_true(raven::gfx_delta_time_s() >= 0.0, "gfx_delta_time_s non-negative");
    t.assert_true(raven::window_refresh_hz(win) >= 0.0, "window_refresh_hz non-negative");
    let _ = raven::window_is_active(win);

    // Scroll offset validation.
    let nan = binary::f32_of_bits(0x7FC00000);
    t.assert_true(
        raven::window_set_scroll_offset(win, nan, 0.0) == raven::GfxError.InvalidArg,
        "NaN scroll_x rejected",
    );
    t.assert_true(
        raven::window_set_scroll_offset(win, 0.0, nan) == raven::GfxError.InvalidArg,
        "NaN scroll_y rejected",
    );
    t.assert_true(
        raven::window_set_scroll_offset(dummy, 0.0, 0.0) == raven::GfxError.InvalidArg,
        "invalid handle scroll rejected",
    );
    t.assert_true(
        raven::window_set_scroll_offset(win, 0.0, -24.0) == raven::GfxError.Ok,
        "valid scroll offset ok",
    );

    // Drain any initial events before testing touch and gesture injection.
    t.assert_true(raven::gfx_draw_frame(), "initial frame ok");
    while raven::poll_touch_event(tev) {}
    while raven::poll_gesture_event(gev) {}

    let raw_win = raven::window_raw_id(win);
    raven::window_set_touch_events(win, true, true);
    raven::Rwindow_inject_touch(raw_win, 7, raven::R_TOUCH_DOWN, 40.0, 60.0);
    raven::Rwindow_inject_touch(raw_win, 7, raven::R_TOUCH_MOVE, 52.0, 76.0);
    raven::Rwindow_inject_touch(raw_win, 7, raven::R_TOUCH_UP, 52.0, 76.0);
    t.assert_true(raven::gfx_draw_frame(), "touch frame ok");

    var touch_seen = 0;
    var touch_down_ok = false;
    var touch_up_ok = false;
    while raven::poll_touch_event(tev) {
        touch_seen += 1;
        if tev.phase == raven::TouchPhase.Down && tev.finger_id == 7 {
            touch_down_ok = tev.x >= 39.5 && tev.x <= 40.5 && tev.y >= 59.5 && tev.y <= 60.5;
        }
        if tev.phase == raven::TouchPhase.Up && tev.finger_id == 7 {
            touch_up_ok = true;
        }
    }
    t.assert_true(touch_seen >= 3 && touch_down_ok && touch_up_ok, "touch down/move/up delivered");

    // Disable touch callbacks and confirm no further touch events arrive.
    raven::window_set_touch_events(win, false);
    raven::Rwindow_inject_touch(raw_win, 8, raven::R_TOUCH_DOWN, 20.0, 20.0);
    raven::Rwindow_inject_touch(raw_win, 8, raven::R_TOUCH_UP, 20.0, 20.0);
    t.assert_true(raven::gfx_draw_frame(), "touch disabled frame ok");
    t.assert_true(!raven::poll_touch_event(tev), "disabled touch emits nothing");

    // Trackpad pinch gesture delivery.
    raven::window_set_gesture_events(win, true, true);
    raven::Rwindow_inject_trackpad_gesture(
        raw_win, raven::R_GESTURE_PINCH, raven::R_GESTURE_BEGIN, 100.0, 80.0, 1.0, 0.0, 0.0, 0.0, 2,
    );
    raven::Rwindow_inject_trackpad_gesture(
        raw_win, raven::R_GESTURE_PINCH, raven::R_GESTURE_UPDATE, 100.0, 80.0, 1.25, 5.0, 4.0, -3.0, 2,
    );
    raven::Rwindow_inject_trackpad_gesture(
        raw_win, raven::R_GESTURE_PINCH, raven::R_GESTURE_END, 100.0, 80.0, 1.0, 0.0, 0.0, 0.0, 2,
    );
    t.assert_true(raven::gfx_draw_frame(), "gesture frame ok");

    var g_seen = 0;
    var g_upd_ok = false;
    while raven::poll_gesture_event(gev) {
        g_seen += 1;
        if gev.phase == raven::GesturePhase.Update {
            g_upd_ok = gev.kind == raven::GestureKind.Pinch
                && gev.device == raven::GestureDevice.Trackpad
                && gev.scale_delta >= 1.2 && gev.scale_delta <= 1.3
                && gev.pan_x >= 3.5 && gev.pan_x <= 4.5
                && gev.pan_y <= -2.5 && gev.pan_y >= -3.5
                && gev.fingers == 2;
        }
    }
    t.assert_true(g_seen >= 3 && g_upd_ok, "trackpad pinch begin/update/end delivered");
}

fn test_v070_retained_scroll_offset_pixels(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Vulkan,
        headless:              false,
        disable_vsync:         true,
        disable_render_thread: true,
    };
    if raven::gfx_init(cfg) != raven::GfxError.Ok {
        lit::skip(t, "Vulkan backend unavailable for retained scroll pixel test");
        return;
    }
    defer raven::gfx_shutdown();

    var win, werr = raven::create_canvas_window_ex("Scroll Offset Test", 160, 160, raven::WIN_FLAG_HIDDEN);
    if werr != raven::GfxError.Ok {
        lit::skip(t, "Hidden Vulkan window unavailable for retained scroll pixel test");
        return;
    }
    defer raven::destroy_window(win);

    // Blue background (fixed), green content square at y=[60..100], red chrome bar at y=[0..20] (fixed).
    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    let _ = raven::dl_push_cmd(dl, raven::DisplayCmd {
        kind:  raven::CMD_RECT,
        flags: raven::DL_FLAG_FIXED,
        x:     0.0, y: 0.0, w: 160.0, h: 160.0,
        rgba:  0x0000FFFF,
    });
    let _ = raven::dl_push_rect(dl, 40.0, 60.0, 40.0, 40.0, 0.0, 0x00FF00FF);
    let _ = raven::dl_push_cmd(dl, raven::DisplayCmd {
        kind:  raven::CMD_RECT,
        flags: raven::DL_FLAG_FIXED,
        x:     0.0, y: 0.0, w: 160.0, h: 20.0,
        rgba:  0xFF0000FF,
    });
    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "submit scroll DL ok");
    t.assert_true(raven::gfx_draw_frame(), "initial scroll frame ok");

    // Shift non-fixed content by (+20, +40) without resubmitting the DisplayList.
    t.assert_true(raven::window_set_scroll_offset(win, 20.0, 40.0) == raven::GfxError.Ok, "set scroll offset ok");
    t.assert_true(raven::gfx_draw_frame(), "shifted scroll frame ok");

    var cap: u8[>..] = [];
    let cw, ch, cok = raven::capture_window_rgba(win, cap);
    if !cok || cw < 150 || ch < 150 {
        lit::skip(t, "Scroll offset Vulkan capture unavailable");
        return;
    }
    let eff = cw / 160.0;
    let rr, rg, rb, _ = px_at(cap[..], cw, (10.0 * eff) as! i32, (10.0 * eff) as! i32);
    let or_, og_, ob_, _ = px_at(cap[..], cw, (50.0 * eff) as! i32, (70.0 * eff) as! i32);
    let nr, ng, nb, _ = px_at(cap[..], cw, (80.0 * eff) as! i32, (120.0 * eff) as! i32);
    t.assert_true(rr > 200 && rg < 30 && rb < 30, "DL_FLAG_FIXED header stays at y=10");
    t.assert_true(ob_ > 200 && or_ < 30 && og_ < 30, "original green slot is now blue after shift");
    t.assert_true(ng > 200 && nr < 30 && nb < 30, "non-fixed rect shifted to (80, 120)");

    // Resubmitting DisplayList resets retained scroll offset to (0, 0).
    t.assert_true(raven::submit_display_list(win, dl) == raven::GfxError.Ok, "resubmit scroll DL ok");
    t.assert_true(raven::gfx_draw_frame(), "reset scroll frame ok");
    let cw2, ch2, cok2 = raven::capture_window_rgba(win, cap);
    if !cok2 || cw2 < 150 || ch2 < 150 {
        lit::skip(t, "Scroll reset Vulkan capture unavailable");
        return;
    }
    let eff2 = cw2 / 160.0;
    let xr, xg, xb, _ = px_at(cap[..], cw2, (50.0 * eff2) as! i32, (70.0 * eff2) as! i32);
    t.assert_true(xg > 200 && xr < 30 && xb < 30, "resubmit resets scroll offset back to (0, 0)");
}

fn main() {
    var runner = lit::new_runner("goose-raven Standalone Bridge Suite", lit::Verbosity.Verbose);
    lit::run_case(runner, "1. DisplayList Primitives & Clear", test_display_list_primitives);
    lit::run_case(runner, "2. Clip Balance & RavenLimits Ceilings", test_clip_balance_and_limits);
    lit::run_case(runner, "3. TextMetrics Fallback & RGBA Bounds", test_text_metrics_fallback_and_rgba_bounds);
    lit::run_case(runner, "4. Uninitialized & Missing-Library Safety", test_uninit_and_missing_library_safety);
    lit::run_case(runner, "5. Headless Null-Backend Batch & Events", test_headless_null_backend_batch_and_events);
    lit::run_case(runner, "6. Raw Batch Submit & Blurred Shadow Cache", test_raw_submit_and_blurred_shadows);
    lit::run_case(runner, "7. v0.3.0 Compositor Builders & Limits", test_v030_compositor_builders_and_limits);
    lit::run_case(runner, "8. v0.3.0 Transform & Layer Limits", test_v030_transform_and_layer_limits);
    lit::run_case(runner, "9. v0.3.0 Null Runtime & Hardening", test_v030_compositor_null_runtime_and_hardening);
    lit::run_case(runner, "10. v0.3.0 Vulkan Pixel Verification", test_v030_vulkan_pixel_verification);
    lit::run_case(runner, "11. v0.4.0 Elliptical & Filter Builders", test_v040_elliptical_and_filter_builders);
    lit::run_case(runner, "12. v0.4.0 Vulkan Pixel Verification", test_v040_vulkan_pixel_verification);
    lit::run_case(runner, "13. v0.5.0 Builders & Limits (32 Stops, Drop-Shadow)", test_v050_builders_and_limits);
    lit::run_case(runner, "14. v0.5.0 Vulkan GPU Shaders & Pixel Verification", test_v050_vulkan_and_null_verification);
    lit::run_case(runner, "15. v0.5.1 Gradient Hard-Stop & Repeating Seam AA", test_v051_gradient_hardstop_aa);
    lit::run_case(runner, "16. v0.6.0 Builders & Limits (Conic, ClipPath, Blend, Mask)", test_v060_builders_and_limits);
    lit::run_case(runner, "17. v0.6.0 Vulkan Pixel Verification (Conic, ClipPath, Blend, Mask)", test_v060_vulkan_and_null_verification);
    lit::run_case(runner, "18. Tall Viewport-Clipped & Opacity=1.0 Crisp Layers", test_tall_viewport_clipped_and_noop_layers);
    lit::run_case(runner, "19. HiDPI 2x Layer Crispness", test_hidpi_layer_crispness);
    lit::run_case(runner, "20. SVG ClipPath Transparency & Scale", test_svg_clip_path_transparency_and_scale);
    lit::run_case(runner, "21. SVG Rotated & ClipPath Software Fallback", test_svg_rotated_and_clip_path_software_fallback);
    lit::run_case(runner, "22. v0.7.0 Interactivity, Cursors, Touch & Gestures", test_v070_interactivity_uninit_and_null_events);
    lit::run_case(runner, "23. v0.7.0 Retained Scroll Offset & DL_FLAG_FIXED", test_v070_retained_scroll_offset_pixels);
    let ok = lit::finish(runner);
    assert(ok);
}
