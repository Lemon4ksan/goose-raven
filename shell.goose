// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Window creation (canvas and custom header), DisplayList submission,
// framebuffer capture, Sans-IO event/action/timer/error polling, clipboard,
// cursor, and deterministic input injection.
namespace raven;

import std;
import .display_list;

const WINDOW_HANDLE_NONE:     u32 = 0xFFFFFFFF;
const WIN_FLAG_CUSTOM_HEADER: u32 = 1;
const WIN_FLAG_HIDDEN:        u32 = 2;

const MOD_SHIFT: u32 = 1;
const MOD_CTRL:  u32 = 2;
const MOD_ALT:   u32 = 4;
const MOD_SUPER: u32 = 8;

const KEY_ESCAPE:    u32 = 256;
const KEY_ENTER:     u32 = 257;
const KEY_TAB:       u32 = 258;
const KEY_BACKSPACE: u32 = 259;
const KEY_DELETE:    u32 = 261;
const KEY_RIGHT:     u32 = 262;
const KEY_LEFT:      u32 = 263;
const KEY_DOWN:      u32 = 264;
const KEY_UP:        u32 = 265;
const KEY_HOME:      u32 = 268;
const KEY_END:       u32 = 269;
const KEY_F5:        u32 = 277;
const KEY_F12:       u32 = 284;

enum GfxCursor {
    Arrow,
    IBeam,
    Hand,
    ResizeH,
    ResizeV,
    Crosshair,
    ResizeNWSE,
    ResizeNESW,
    Move,
    NotAllowed,
    None,
}

enum GfxEventKind {
    None,
    Close,
    Resize,
    MouseMove,
    MouseDown,
    MouseUp,
    MouseWheel,
    KeyDown,
    KeyUp,
    TextInput,
    MouseEnter,
    MouseLeave,
    FocusGained,
    FocusLost,
}

enum TouchPhase {
    None,
    Down,
    Move,
    Up,
    Cancel,
}

enum GesturePhase {
    None,
    Begin,
    Update,
    End,
}

enum GestureKind {
    None,
    Pinch,
    Swipe,
}

enum GestureDevice {
    None,
    Touchscreen,
    Trackpad,
}

struct GfxTouchEvent {
    phase:         TouchPhase = TouchPhase.None,
    window_handle: u32        = WINDOW_HANDLE_NONE,
    finger_id:     i32        = 0,
    x:             f32        = 0.0,
    y:             f32        = 0.0,
    pressure:      f32        = 0.0,
    width:         f32        = 0.0,
    height:        f32        = 0.0,
    count:         i32        = 0,
    modifiers:     u32        = 0,
}

// Exact 40-byte C-ABI struct matching `GrGfxTouchEvent` in `shim/raven_bridge.c`.
struct RawGfxTouchEvent {
    phase:         u32 = 0,
    window_handle: u32 = 0,
    finger_id:     i32 = 0,
    x:             f32 = 0.0,
    y:             f32 = 0.0,
    pressure:      f32 = 0.0,
    width:         f32 = 0.0,
    height:        f32 = 0.0,
    count:         i32 = 0,
    modifiers:     u32 = 0,
}

struct GfxGestureEvent {
    phase:          GesturePhase  = GesturePhase.None,
    kind:           GestureKind   = GestureKind.None,
    device:         GestureDevice = GestureDevice.None,
    window_handle:  u32           = WINDOW_HANDLE_NONE,
    x:              f32           = 0.0,
    y:              f32           = 0.0,
    scale:          f32           = 1.0,
    scale_delta:    f32           = 1.0,
    pan_x:          f32           = 0.0,
    pan_y:          f32           = 0.0,
    total_x:        f32           = 0.0,
    total_y:        f32           = 0.0,
    rotation:       f32           = 0.0,
    rotation_delta: f32           = 0.0,
    fingers:        i32           = 0,
    cancelled:      bool          = false,
}

// Exact 64-byte C-ABI struct matching `GrGfxGestureEvent` in `shim/raven_bridge.c`.
struct RawGfxGestureEvent {
    phase:          u32 = 0,
    kind:           u32 = 0,
    device:         u32 = 0,
    window_handle:  u32 = 0,
    x:              f32 = 0.0,
    y:              f32 = 0.0,
    scale:          f32 = 0.0,
    scale_delta:    f32 = 0.0,
    pan_x:          f32 = 0.0,
    pan_y:          f32 = 0.0,
    total_x:        f32 = 0.0,
    total_y:        f32 = 0.0,
    rotation:       f32 = 0.0,
    rotation_delta: f32 = 0.0,
    fingers:        i32 = 0,
    cancelled:      i32 = 0,
}

struct GfxWindow {
    handle: u32 = WINDOW_HANDLE_NONE,
}

struct GfxEvent {
    kind:            GfxEventKind = GfxEventKind.None,
    window_handle:   u32          = WINDOW_HANDLE_NONE,
    x:               f32          = 0.0,
    y:               f32          = 0.0,
    dx:              f32          = 0.0,
    dy:              f32          = 0.0,
    key_or_button:   u32          = 0,
    modifiers:       u32          = 0,
    codepoint:       u32          = 0,
    clicks_or_flags: i32          = 0,
}

// Exact 40-byte C-ABI struct matching `GrGfxEvent` in `shim/raven_bridge.c`.
struct RawGfxEvent {
    kind:            u32 = 0,
    window_handle:   u32 = 0,
    x:               f32 = 0.0,
    y:               f32 = 0.0,
    dx:              f32 = 0.0,
    dy:              f32 = 0.0,
    key_or_button:   u32 = 0,
    modifiers:       u32 = 0,
    codepoint:       u32 = 0,
    clicks_or_flags: i32 = 0,
}

extern fn native_raven_create_canvas_window(
    title:      const u8[:],
    width:      i32,
    height:     i32,
    out_handle: u32&,
) -> i32 = "goose_raven_create_canvas_window";
extern fn native_raven_create_canvas_window_ex(
    title:      const u8[:],
    width:      i32,
    height:     i32,
    win_flags:  u32,
    out_handle: u32&,
) -> i32 = "goose_raven_create_canvas_window_ex";
extern fn native_raven_window_raw_id(handle: u32) -> u32 = "goose_raven_window_raw_id";
extern fn native_raven_canvas_raw_id(handle: u32) -> u32 = "goose_raven_canvas_raw_id";
extern fn native_raven_destroy_window(handle: u32) = "goose_raven_destroy_window";
extern fn native_raven_window_minimize(handle: u32) = "goose_raven_window_minimize";
extern fn native_raven_window_maximize(handle: u32) = "goose_raven_window_maximize";
extern fn native_raven_window_restore(handle: u32) = "goose_raven_window_restore";
extern fn native_raven_window_is_maximized(handle: u32) -> i32 = "goose_raven_window_is_maximized";
extern fn native_raven_window_begin_move(handle: u32) = "goose_raven_window_begin_move";
extern fn native_raven_window_set_capture(handle: u32, capture: i32) = "goose_raven_window_set_capture";
extern fn native_raven_window_get_pointer(
    handle:  u32,
    out_x:   f32&,
    out_y:   f32&,
    out_lmb: i32&,
) -> i32 = "goose_raven_window_get_pointer";
extern fn native_raven_window_set_min_size(handle: u32, w: i32, h: i32) = "goose_raven_window_set_min_size";
extern fn native_raven_window_set_tab_navigation(
    handle:  u32,
    enabled: i32,
) = "goose_raven_window_set_tab_navigation";
extern fn native_raven_set_cursor(handle: u32, cursor_kind: i32) = "goose_raven_set_cursor";
extern fn native_raven_window_refresh_hz(handle: u32) -> f32 = "goose_raven_window_refresh_hz";
extern fn native_raven_set_scroll_offset(
    handle: u32,
    dx:     f32,
    dy:     f32,
) -> i32 = "goose_raven_set_scroll_offset";
extern fn native_raven_set_touch_events(
    handle:  u32,
    enabled: i32,
    consume: i32,
) = "goose_raven_set_touch_events";
extern fn native_raven_set_gesture_events(
    handle:  u32,
    enabled: i32,
    consume: i32,
) = "goose_raven_set_gesture_events";
extern fn native_raven_clipboard_set(text: const u8[:]) = "goose_raven_clipboard_set";
extern fn native_raven_clipboard_get(dst: u8[:]) -> i32 = "goose_raven_clipboard_get";
extern fn native_raven_set_window_title(handle: u32, title: const u8[:]) = "goose_raven_set_window_title";
extern fn native_raven_set_window_clear_color(handle: u32, rgba: u32) = "goose_raven_set_window_clear_color";
extern fn native_raven_window_size(handle: u32, out_w: i32&, out_h: i32&) -> i32 = "goose_raven_window_size";
extern fn native_raven_window_scale(handle: u32) -> f32 = "goose_raven_window_scale";
extern fn native_raven_canvas_rect(
    handle: u32,
    out_x:  f32&,
    out_y:  f32&,
    out_w:  f32&,
    out_h:  f32&,
) -> i32 = "goose_raven_canvas_rect";
extern fn native_raven_submit_display_list(
    handle:         u32,
    cmds:           const DisplayCmd[:],
    text_buf:       const u8[:],
    max_cmds:       u32,
    max_text_bytes: u32,
) -> i32 = "goose_raven_submit_display_list";
extern fn native_raven_submit_display_list_bytes(
    handle:         u32,
    cmd_bytes:      const u8[:],
    text_buf:       const u8[:],
    max_cmds:       u32,
    max_text_bytes: u32,
) -> i32 = "goose_raven_submit_display_list_bytes";
extern fn native_raven_capture_begin(handle: u32, out_w: i32&, out_h: i32&) -> i32 = "goose_raven_capture_begin";
extern fn native_raven_capture_finish(dst: u8[:]) -> i32 = "goose_raven_capture_finish";
extern fn native_raven_capture_discard() = "goose_raven_capture_discard";
extern fn native_raven_poll_event(ev_out: RawGfxEvent&) -> i32 = "goose_raven_poll_event";
extern fn native_raven_poll_touch_event(ev_out: RawGfxTouchEvent&) -> i32 = "goose_raven_poll_touch_event";
extern fn native_raven_poll_gesture_event(ev_out: RawGfxGestureEvent&) -> i32 = "goose_raven_poll_gesture_event";
extern fn native_raven_action_bind(name: const u8[:]) -> i32 = "goose_raven_action_bind";
extern fn native_raven_poll_action(
    out_sender:   u32&,
    out_name:     u8[:],
    out_name_len: i64&,
) -> i32 = "goose_raven_poll_action";
extern fn native_raven_timer_create(seconds: f64, repeat: i32) -> u32 = "goose_raven_timer_create";
extern fn native_raven_timer_destroy(timer_id: u32) = "goose_raven_timer_destroy";
extern fn native_raven_poll_timer(out_timer: u32&) -> i32 = "goose_raven_poll_timer";
extern fn native_raven_error_capture_enable(enabled: i32) = "goose_raven_error_capture_enable";
extern fn native_raven_poll_error(
    out_code:       i32&,
    out_severity:   i32&,
    out_detail:     u8[:],
    out_detail_len: i64&,
) -> i32 = "goose_raven_poll_error";
extern fn native_raven_inject_mouse_move(handle: u32, x: f32, y: f32) = "goose_raven_inject_mouse_move";
extern fn native_raven_inject_mouse_button(
    handle:  u32,
    button:  i32,
    pressed: i32,
) = "goose_raven_inject_mouse_button";
extern fn native_raven_inject_mouse_wheel(handle: u32, wx: f32, wy: f32) = "goose_raven_inject_mouse_wheel";
extern fn native_raven_inject_key(
    handle:  u32,
    key:     i32,
    pressed: i32,
    mods:    u32,
) = "goose_raven_inject_key";
extern fn native_raven_inject_text(handle: u32, text: const u8[:]) = "goose_raven_inject_text";

fn gfx_event_kind_from_u32(k: u32) -> GfxEventKind {
    if k == 1 { return GfxEventKind.Close; }
    if k == 2 { return GfxEventKind.Resize; }
    if k == 3 { return GfxEventKind.MouseMove; }
    if k == 4 { return GfxEventKind.MouseDown; }
    if k == 5 { return GfxEventKind.MouseUp; }
    if k == 6 { return GfxEventKind.MouseWheel; }
    if k == 7 { return GfxEventKind.KeyDown; }
    if k == 8 { return GfxEventKind.KeyUp; }
    if k == 9 { return GfxEventKind.TextInput; }
    if k == 10 { return GfxEventKind.MouseEnter; }
    if k == 11 { return GfxEventKind.MouseLeave; }
    if k == 12 { return GfxEventKind.FocusGained; }
    if k == 13 { return GfxEventKind.FocusLost; }
    return GfxEventKind.None;
}

fn touch_phase_from_u32(p: u32) -> TouchPhase {
    if p == 1 { return TouchPhase.Down; }
    if p == 2 { return TouchPhase.Move; }
    if p == 3 { return TouchPhase.Up; }
    if p == 4 { return TouchPhase.Cancel; }
    return TouchPhase.None;
}

fn gesture_phase_from_u32(p: u32) -> GesturePhase {
    if p == 1 { return GesturePhase.Begin; }
    if p == 2 { return GesturePhase.Update; }
    if p == 3 { return GesturePhase.End; }
    return GesturePhase.None;
}

fn gesture_kind_from_u32(k: u32) -> GestureKind {
    if k == 1 { return GestureKind.Pinch; }
    if k == 2 { return GestureKind.Swipe; }
    return GestureKind.None;
}

fn gesture_device_from_u32(d: u32) -> GestureDevice {
    if d == 1 { return GestureDevice.Touchscreen; }
    if d == 2 { return GestureDevice.Trackpad; }
    return GestureDevice.None;
}

fn create_canvas_window(title: const u8[:], width: i32, height: i32) -> GfxWindow, GfxError {
    var h: u32 = WINDOW_HANDLE_NONE;
    let code = native_raven_create_canvas_window(title, width, height, h);
    let err = gfx_error_from_code(code);
    guard err == GfxError.Ok else {
        return GfxWindow { .. }, err;
    }
    return GfxWindow { handle: h }, GfxError.Ok;
}

fn create_canvas_window_ex(
    title:     const u8[:],
    width:     i32,
    height:    i32,
    win_flags: u32,
) -> GfxWindow, GfxError {
    var h: u32 = WINDOW_HANDLE_NONE;
    let code = native_raven_create_canvas_window_ex(title, width, height, win_flags, h);
    let err = gfx_error_from_code(code);
    guard err == GfxError.Ok else {
        return GfxWindow { .. }, err;
    }
    return GfxWindow { handle: h }, GfxError.Ok;
}

fn window_raw_id(win: GfxWindow) -> u32 {
    return native_raven_window_raw_id(win.handle);
}

fn canvas_raw_id(win: GfxWindow) -> u32 {
    return native_raven_canvas_raw_id(win.handle);
}

fn window_minimize(win: GfxWindow) {
    native_raven_window_minimize(win.handle);
}

fn window_maximize(win: GfxWindow) {
    native_raven_window_maximize(win.handle);
}

fn window_restore(win: GfxWindow) {
    native_raven_window_restore(win.handle);
}

fn window_is_maximized(win: GfxWindow) -> bool {
    return native_raven_window_is_maximized(win.handle) != 0;
}

fn window_toggle_maximize(win: GfxWindow) {
    if window_is_maximized(win) {
        window_restore(win);
    } else {
        window_maximize(win);
    }
}

fn window_begin_move(win: GfxWindow) {
    native_raven_window_begin_move(win.handle);
}

fn window_set_capture(win: GfxWindow, capture: bool) {
    native_raven_window_set_capture(win.handle, if capture { 1 } else { 0 });
}

fn window_get_pointer(win: GfxWindow) -> f32, f32, bool, bool {
    var x:   f32 = 0.0;
    var y:   f32 = 0.0;
    var lmb: i32 = 0;
    let ok = native_raven_window_get_pointer(win.handle, x, y, lmb) != 0;
    return x, y, lmb != 0, ok;
}

fn window_set_min_size(win: GfxWindow, width: i32, height: i32) {
    native_raven_window_set_min_size(win.handle, width, height);
}

fn window_set_tab_navigation(win: GfxWindow, enabled: bool) {
    native_raven_window_set_tab_navigation(win.handle, if enabled { 1 } else { 0 });
}

fn set_cursor(win: GfxWindow, cursor: GfxCursor) {
    let code: i32 = match cursor {
        Arrow => 0,
        IBeam => 1,
        Hand => 2,
        ResizeH => 3,
        ResizeV => 4,
        Crosshair => 5,
        ResizeNWSE => 6,
        ResizeNESW => 7,
        Move => 8,
        NotAllowed => 9,
        None => 10,
    };
    native_raven_set_cursor(win.handle, code);
}

fn window_refresh_hz(win: GfxWindow) -> f32 {
    return native_raven_window_refresh_hz(win.handle);
}

fn window_set_scroll_offset(win: GfxWindow, dx: f32, dy: f32) -> GfxError {
    let code = native_raven_set_scroll_offset(win.handle, dx, dy);
    return gfx_error_from_code(code);
}

fn window_set_touch_events(win: GfxWindow, enabled: bool, consume: bool = false) {
    native_raven_set_touch_events(
        win.handle,
        if enabled { 1 } else { 0 },
        if consume { 1 } else { 0 },
    );
}

fn window_set_gesture_events(win: GfxWindow, enabled: bool, consume: bool = false) {
    native_raven_set_gesture_events(
        win.handle,
        if enabled { 1 } else { 0 },
        if consume { 1 } else { 0 },
    );
}

fn clipboard_set(text: const u8[:]) {
    native_raven_clipboard_set(text);
}

fn clipboard_get(out: u8[>..]&) -> bool {
    if out.len > 0 { out.clear(); }
    var buf: u8[4096] = [0; 4096];
    let n = native_raven_clipboard_get(buf[..]);
    guard n > 0 && n <= 4096 else { return false; }
    out.append(buf[0..n]);
    return true;
}

fn destroy_window(win: GfxWindow&) {
    if win.handle == WINDOW_HANDLE_NONE { return; }
    native_raven_destroy_window(win.handle);
    win.handle = WINDOW_HANDLE_NONE;
}

fn set_window_title(win: GfxWindow, title: const u8[:]) {
    native_raven_set_window_title(win.handle, title);
}

fn set_window_clear_color(win: GfxWindow, rgba: u32) {
    native_raven_set_window_clear_color(win.handle, rgba);
}

fn window_size(win: GfxWindow) -> i32, i32, bool {
    var w: i32 = 0;
    var h: i32 = 0;
    let ok = native_raven_window_size(win.handle, w, h) != 0;
    return w, h, ok;
}

fn window_scale(win: GfxWindow) -> f32 {
    return native_raven_window_scale(win.handle);
}

fn canvas_rect(win: GfxWindow) -> f32, f32, f32, f32, bool {
    var x: f32 = 0.0;
    var y: f32 = 0.0;
    var w: f32 = 0.0;
    var h: f32 = 0.0;
    let ok = native_raven_canvas_rect(win.handle, x, y, w, h) != 0;
    return x, y, w, h, ok;
}

fn canvas_size(win: GfxWindow) -> f32, f32, bool {
    let _, _, w, h, ok = canvas_rect(win);
    return w, h, ok;
}

fn submit_display_list(win: GfxWindow, dl: const DisplayList&) -> GfxError {
    let code = native_raven_submit_display_list(
        win.handle,
        dl.cmds[..],
        dl.text_buf[..],
        dl.limits.max_display_cmds,
        dl.limits.max_display_text_bytes,
    );
    return gfx_error_from_code(code);
}

fn submit_display_cmds(
    win:      GfxWindow,
    cmds:     const DisplayCmd[:],
    text_buf: const u8[:],
    limits:   RavenLimits = RavenLimits { .. },
) -> GfxError {
    let code = native_raven_submit_display_list(
        win.handle,
        cmds,
        text_buf,
        limits.max_display_cmds,
        limits.max_display_text_bytes,
    );
    return gfx_error_from_code(code);
}

fn submit_display_list_bytes(
    win:       GfxWindow,
    cmd_bytes: const u8[:],
    text_buf:  const u8[:],
    limits:    RavenLimits = RavenLimits { .. },
) -> GfxError {
    let code = native_raven_submit_display_list_bytes(
        win.handle,
        cmd_bytes,
        text_buf,
        limits.max_display_cmds,
        limits.max_display_text_bytes,
    );
    return gfx_error_from_code(code);
}

fn capture_window_rgba(win: GfxWindow, out_rgba: u8[>..]&) -> i32, i32, bool {
    if out_rgba.len > 0 { out_rgba.clear(); }
    var w: i32 = 0;
    var h: i32 = 0;
    let bcode = native_raven_capture_begin(win.handle, w, h);
    guard bcode == 0 && w > 0 && h > 0 else { return 0, 0, false; }

    var committed = false;
    defer if !committed {
        native_raven_capture_discard();
    };

    let total: i64 = (w as i64) * h * 4;
    guard total > 0 && total <= MAX_RGBA_BYTES else { return 0, 0, false; }

    var zeros: u8[1024] = [0; 1024];
    var rem = total;
    while rem >= 1024 {
        out_rgba.append(zeros[..]);
        rem -= 1024;
    }
    if rem > 0 {
        out_rgba.append(zeros[0..rem]);
    }

    let fcode = native_raven_capture_finish(out_rgba[..]);
    guard fcode == 0 else {
        out_rgba.clear();
        return 0, 0, false;
    }
    committed = true;
    return w, h, true;
}

fn poll_event(ev: GfxEvent&) -> bool {
    var raw = RawGfxEvent { .. };
    let got = native_raven_poll_event(raw);
    guard got != 0 else { return false; }

    ev = GfxEvent {
        kind:            gfx_event_kind_from_u32(raw.kind),
        window_handle:   raw.window_handle,
        x:               raw.x,
        y:               raw.y,
        dx:              raw.dx,
        dy:              raw.dy,
        key_or_button:   raw.key_or_button,
        modifiers:       raw.modifiers,
        codepoint:       raw.codepoint,
        clicks_or_flags: raw.clicks_or_flags,
    };
    return true;
}

fn poll_touch_event(ev: GfxTouchEvent&) -> bool {
    var raw = RawGfxTouchEvent { .. };
    let got = native_raven_poll_touch_event(raw);
    guard got != 0 else { return false; }

    ev = GfxTouchEvent {
        phase:         touch_phase_from_u32(raw.phase),
        window_handle: raw.window_handle,
        finger_id:     raw.finger_id,
        x:             raw.x,
        y:             raw.y,
        pressure:      raw.pressure,
        width:         raw.width,
        height:        raw.height,
        count:         raw.count,
        modifiers:     raw.modifiers,
    };
    return true;
}

fn poll_gesture_event(ev: GfxGestureEvent&) -> bool {
    var raw = RawGfxGestureEvent { .. };
    let got = native_raven_poll_gesture_event(raw);
    guard got != 0 else { return false; }

    ev = GfxGestureEvent {
        phase:          gesture_phase_from_u32(raw.phase),
        kind:           gesture_kind_from_u32(raw.kind),
        device:         gesture_device_from_u32(raw.device),
        window_handle:  raw.window_handle,
        x:              raw.x,
        y:              raw.y,
        scale:          raw.scale,
        scale_delta:    raw.scale_delta,
        pan_x:          raw.pan_x,
        pan_y:          raw.pan_y,
        total_x:        raw.total_x,
        total_y:        raw.total_y,
        rotation:       raw.rotation,
        rotation_delta: raw.rotation_delta,
        fingers:        raw.fingers,
        cancelled:      raw.cancelled != 0,
    };
    return true;
}

fn action_bind(name: const u8[:]) -> bool {
    return native_raven_action_bind(name) != 0;
}

fn poll_action(out_sender: u32&, out_name: u8[:]) -> i64, bool {
    var n: i64 = 0;
    let ok = native_raven_poll_action(out_sender, out_name, n) != 0;
    return n, ok;
}

fn timer_create(seconds: f64, repeat: bool = false) -> u32 {
    return native_raven_timer_create(seconds, if repeat { 1 } else { 0 });
}

fn timer_destroy(timer_id: u32) {
    native_raven_timer_destroy(timer_id);
}

fn poll_timer(out_timer: u32&) -> bool {
    return native_raven_poll_timer(out_timer) != 0;
}

fn error_capture_enable(enabled: bool) {
    native_raven_error_capture_enable(if enabled { 1 } else { 0 });
}

fn poll_error(out_code: i32&, out_severity: i32&, out_detail: u8[:]) -> i64, bool {
    var n: i64 = 0;
    let ok = native_raven_poll_error(out_code, out_severity, out_detail, n) != 0;
    return n, ok;
}

fn inject_mouse_move(win: GfxWindow, x: f32, y: f32) {
    native_raven_inject_mouse_move(win.handle, x, y);
}

fn inject_mouse_button(win: GfxWindow, button: i32, pressed: bool) {
    native_raven_inject_mouse_button(win.handle, button, if pressed { 1 } else { 0 });
}

fn inject_mouse_wheel(win: GfxWindow, wx: f32, wy: f32) {
    native_raven_inject_mouse_wheel(win.handle, wx, wy);
}

fn inject_key(win: GfxWindow, key: i32, pressed: bool, modifiers: u32) {
    native_raven_inject_key(win.handle, key, if pressed { 1 } else { 0 }, modifiers);
}

fn inject_text(win: GfxWindow, text: const u8[:]) {
    native_raven_inject_text(win.handle, text);
}
