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

fn main() {
    var runner = lit::new_runner("goose-raven Standalone Bridge Suite", lit::Verbosity.Verbose);
    lit::run_case(runner, "1. DisplayList Primitives & Clear", test_display_list_primitives);
    lit::run_case(runner, "2. Clip Balance & RavenLimits Ceilings", test_clip_balance_and_limits);
    lit::run_case(runner, "3. TextMetrics Fallback & RGBA Bounds", test_text_metrics_fallback_and_rgba_bounds);
    lit::run_case(runner, "4. Uninitialized & Missing-Library Safety", test_uninit_and_missing_library_safety);
    lit::run_case(runner, "5. Headless Null-Backend Batch & Events", test_headless_null_backend_batch_and_events);
    lit::run_case(runner, "6. Raw Batch Submit & Blurred Shadow Cache", test_raw_submit_and_blurred_shadows);
    let ok = lit::finish(runner);
    assert(ok);
}
