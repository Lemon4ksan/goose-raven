// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Auto-generated Raven v0.3 raw C API bindings (1206 functions).
// Backed by dynamic runtime symbol resolution in shim/raven_raw_gen.c.
// Do not edit manually; regenerate with `python tools/gen_bindings.py`.
namespace raven;

import .constants;

// ---- raven_core.h ----
extern fn Rinit(backend: i32) -> i32 = "goose_raven_raw_Rinit";
extern fn Rshutdown() = "goose_raven_raw_Rshutdown";
extern fn Ris_initialized() -> i32 = "goose_raven_raw_Ris_initialized";
extern fn Rget_version(dst: u8[:]) -> i64 = "goose_raven_raw_Rget_version";
extern fn Rmemory_get_stats(stats: RMemoryStats&) = "goose_raven_raw_Rmemory_get_stats";
extern fn Rmemory_check() -> i32 = "goose_raven_raw_Rmemory_check";
extern fn Rmemory_trim() = "goose_raven_raw_Rmemory_trim";
extern fn Rdraw_frame() -> i32 = "goose_raven_raw_Rdraw_frame";
extern fn Rwait_frame(timeout_seconds: f64) -> i32 = "goose_raven_raw_Rwait_frame";
extern fn Rquit(exit_code: i32) = "goose_raven_raw_Rquit";
extern fn Rget_exit_code() -> i32 = "goose_raven_raw_Rget_exit_code";
extern fn Ris_running() -> i32 = "goose_raven_raw_Ris_running";
extern fn Rpoll_events() = "goose_raven_raw_Rpoll_events";
extern fn Rwait_events(timeout_seconds: f64) = "goose_raven_raw_Rwait_events";
extern fn Rget_delta_time() -> f64 = "goose_raven_raw_Rget_delta_time";
extern fn Rget_time() -> f64 = "goose_raven_raw_Rget_time";
extern fn Ris_app_paused() -> i32 = "goose_raven_raw_Ris_app_paused";
extern fn Rinject_app_event(event: i32) = "goose_raven_raw_Rinject_app_event";
extern fn Rset_ui_scale(scale: f32) = "goose_raven_raw_Rset_ui_scale";
extern fn Rset_vsync(enabled: i32) = "goose_raven_raw_Rset_vsync";
extern fn Rget_vsync() -> i32 = "goose_raven_raw_Rget_vsync";
extern fn Rget_ui_scale() -> f32 = "goose_raven_raw_Rget_ui_scale";
extern fn Rset_animations_enabled(enabled: i32) = "goose_raven_raw_Rset_animations_enabled";
extern fn Rget_animations_enabled() -> i32 = "goose_raven_raw_Rget_animations_enabled";
extern fn Rset_animation_speed(speed: f32) = "goose_raven_raw_Rset_animation_speed";
extern fn Rget_animation_speed() -> f32 = "goose_raven_raw_Rget_animation_speed";
extern fn Rset_animation_time_step(seconds: f64) = "goose_raven_raw_Rset_animation_time_step";
extern fn Rwake_up() = "goose_raven_raw_Rwake_up";
extern fn Rget_worker_thread_count() -> i32 = "goose_raven_raw_Rget_worker_thread_count";
extern fn Ris_ui_thread() -> i32 = "goose_raven_raw_Ris_ui_thread";
extern fn Rtimer_destroy(timer: u32) = "goose_raven_raw_Rtimer_destroy";
extern fn Rtimer_is_valid(timer: u32) -> i32 = "goose_raven_raw_Rtimer_is_valid";
extern fn Raction_unbind(name: const u8[:]) = "goose_raven_raw_Raction_unbind";
extern fn Raction_fire(name: const u8[:], sender: u32) = "goose_raven_raw_Raction_fire";
extern fn Raction_get_sender(context: u64) -> u32 = "goose_raven_raw_Raction_get_sender";
extern fn Raction_get_name(context: u64, dst: u8[:]) -> i64 = "goose_raven_raw_Raction_get_name";
extern fn Raction_get_argument_count(
    context: u64,
) -> i32 = "goose_raven_raw_Raction_get_argument_count";
extern fn Raction_get_number(
    context: u64,
    index:   i32,
) -> f64 = "goose_raven_raw_Raction_get_number";
extern fn Raction_get_string(
    context: u64,
    index:   i32,
    dst:     u8[:],
) -> i64 = "goose_raven_raw_Raction_get_string";
extern fn Raction_get_bool(context: u64, index: i32) -> i32 = "goose_raven_raw_Raction_get_bool";
extern fn Raction_return_number(context: u64, value: f64) = "goose_raven_raw_Raction_return_number";
extern fn Raction_return_string(
    context: u64,
    value:   const u8[:],
) = "goose_raven_raw_Raction_return_string";
extern fn Raction_return_bool(context: u64, value: i32) = "goose_raven_raw_Raction_return_bool";
extern fn Raction_fail(context: u64, message: const u8[:]) = "goose_raven_raw_Raction_fail";
extern fn Raction_set_builtins(enabled: i32) = "goose_raven_raw_Raction_set_builtins";
extern fn Raction_is_builtin(name: const u8[:]) -> i32 = "goose_raven_raw_Raction_is_builtin";
extern fn Ropen_url(url: const u8[:]) -> i32 = "goose_raven_raw_Ropen_url";
extern fn Rclipboard_set_text(text: const u8[:]) = "goose_raven_raw_Rclipboard_set_text";
extern fn Rclipboard_set_html(
    text: const u8[:],
    html: const u8[:],
) = "goose_raven_raw_Rclipboard_set_html";
extern fn Rclipboard_get_text(dst: u8[:]) -> i64 = "goose_raven_raw_Rclipboard_get_text";
extern fn Rerror_to_string(error: i32, dst: u8[:]) -> i64 = "goose_raven_raw_Rerror_to_string";
extern fn Rseverity_to_string(
    severity: i32,
    dst:      u8[:],
) -> i64 = "goose_raven_raw_Rseverity_to_string";
extern fn Rwindow_get_frame_stats(
    window: u32,
    stats:  RFrameStats&,
) = "goose_raven_raw_Rwindow_get_frame_stats";

// ---- raven_window.h ----
extern fn Rwindow_create(
    title:  const u8[:],
    width:  i32,
    height: i32,
    flags:  u32,
) -> u32 = "goose_raven_raw_Rwindow_create";
extern fn Rwindow_destroy(window: u32) = "goose_raven_raw_Rwindow_destroy";
extern fn Rwindow_is_valid(window: u32) -> i32 = "goose_raven_raw_Rwindow_is_valid";
extern fn Rwindow_set_content(window: u32, widget: u32) = "goose_raven_raw_Rwindow_set_content";
extern fn Rwindow_get_content(window: u32) -> u32 = "goose_raven_raw_Rwindow_get_content";
extern fn Rwindow_set_title(window: u32, title: const u8[:]) = "goose_raven_raw_Rwindow_set_title";
extern fn Rwindow_get_title(window: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rwindow_get_title";
extern fn Rwindow_set_size(
    window: u32,
    width:  i32,
    height: i32,
) = "goose_raven_raw_Rwindow_set_size";
extern fn Rwindow_get_size(
    window: u32,
    width:  i32&,
    height: i32&,
) = "goose_raven_raw_Rwindow_get_size";
extern fn Rwindow_get_safe_area(
    window: u32,
    insets: RInsets&,
) = "goose_raven_raw_Rwindow_get_safe_area";
extern fn Rwindow_get_keyboard_area(
    window: u32,
    insets: RInsets&,
) = "goose_raven_raw_Rwindow_get_keyboard_area";
extern fn Rwindow_clear_focus(window: u32) = "goose_raven_raw_Rwindow_clear_focus";
extern fn Rwindow_set_back_enabled(
    window:  u32,
    enabled: i32,
) = "goose_raven_raw_Rwindow_set_back_enabled";
extern fn Rwindow_wants_back(window: u32) -> i32 = "goose_raven_raw_Rwindow_wants_back";
extern fn Rwindow_set_min_size(
    window: u32,
    width:  i32,
    height: i32,
) = "goose_raven_raw_Rwindow_set_min_size";
extern fn Rwindow_set_position(
    window: u32,
    x:      i32,
    y:      i32,
) = "goose_raven_raw_Rwindow_set_position";
extern fn Rwindow_get_position(
    window: u32,
    x:      i32&,
    y:      i32&,
) = "goose_raven_raw_Rwindow_get_position";
extern fn Rwindow_get_framebuffer_size(
    window: u32,
    width:  i32&,
    height: i32&,
) = "goose_raven_raw_Rwindow_get_framebuffer_size";
extern fn Rwindow_get_scale(window: u32) -> f32 = "goose_raven_raw_Rwindow_get_scale";
extern fn Rwindow_show(window: u32) = "goose_raven_raw_Rwindow_show";
extern fn Rwindow_hide(window: u32) = "goose_raven_raw_Rwindow_hide";
extern fn Rwindow_focus(window: u32) = "goose_raven_raw_Rwindow_focus";
extern fn Rwindow_maximize(window: u32) = "goose_raven_raw_Rwindow_maximize";
extern fn Rwindow_minimize(window: u32) = "goose_raven_raw_Rwindow_minimize";
extern fn Rwindow_restore(window: u32) = "goose_raven_raw_Rwindow_restore";
extern fn Rwindow_is_maximized(window: u32) -> i32 = "goose_raven_raw_Rwindow_is_maximized";
extern fn Rwindow_is_minimized(window: u32) -> i32 = "goose_raven_raw_Rwindow_is_minimized";
extern fn Rwindow_is_active(window: u32) -> i32 = "goose_raven_raw_Rwindow_is_active";
extern fn Rwindow_close(window: u32) = "goose_raven_raw_Rwindow_close";
extern fn Rwindow_begin_move(window: u32) = "goose_raven_raw_Rwindow_begin_move";
extern fn Rwindow_begin_resize(window: u32, edge: i32) = "goose_raven_raw_Rwindow_begin_resize";
extern fn Rwindow_set_icon(
    window: u32,
    rgba:   const u8[:],
    width:  i32,
    height: i32,
) = "goose_raven_raw_Rwindow_set_icon";
extern fn Rwindow_set_clear_color(
    window: u32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rwindow_set_clear_color";
extern fn Rwindow_set_background(
    window:  u32,
    texture: u32,
) = "goose_raven_raw_Rwindow_set_background";
extern fn Rwindow_set_backdrop(
    window:   u32,
    backdrop: i32,
) -> i32 = "goose_raven_raw_Rwindow_set_backdrop";
extern fn Rwindow_get_backdrop(window: u32) -> i32 = "goose_raven_raw_Rwindow_get_backdrop";
extern fn Rwindow_set_theme(
    window: u32,
    name:   const u8[:],
) -> i32 = "goose_raven_raw_Rwindow_set_theme";
extern fn Rwindow_get_theme(window: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rwindow_get_theme";
extern fn Rwindow_has_own_theme(window: u32) -> i32 = "goose_raven_raw_Rwindow_has_own_theme";
extern fn Rwindow_set_opacity(
    window:  u32,
    opacity: f32,
) -> i32 = "goose_raven_raw_Rwindow_set_opacity";
extern fn Rwindow_get_opacity(window: u32) -> f32 = "goose_raven_raw_Rwindow_get_opacity";
extern fn Rwindow_set_topmost(
    window:  u32,
    topmost: i32,
) -> i32 = "goose_raven_raw_Rwindow_set_topmost";
extern fn Rwindow_set_owner(window: u32, owner: u32) -> i32 = "goose_raven_raw_Rwindow_set_owner";
extern fn Rwindow_get_owner(window: u32) -> u32 = "goose_raven_raw_Rwindow_get_owner";
extern fn Rwindow_set_picture_in_picture(
    window:  u32,
    enabled: i32,
) -> i32 = "goose_raven_raw_Rwindow_set_picture_in_picture";
extern fn Rwindow_is_picture_in_picture(
    window: u32,
) -> i32 = "goose_raven_raw_Rwindow_is_picture_in_picture";
extern fn Rwindow_set_picture_in_picture_layout(
    window: u32,
    width:  i32,
    height: i32,
    corner: i32,
) = "goose_raven_raw_Rwindow_set_picture_in_picture_layout";
extern fn Rwindow_center(window: u32) = "goose_raven_raw_Rwindow_center";
extern fn Rwindow_set_inspector(window: u32, shown: i32) = "goose_raven_raw_Rwindow_set_inspector";
extern fn Rwindow_is_inspector_shown(
    window: u32,
) -> i32 = "goose_raven_raw_Rwindow_is_inspector_shown";
extern fn Rwindow_get_inspector(window: u32) -> u32 = "goose_raven_raw_Rwindow_get_inspector";
extern fn Rwindow_is_splash_screen(window: u32) -> i32 = "goose_raven_raw_Rwindow_is_splash_screen";
extern fn Rwindow_request_redraw(window: u32) = "goose_raven_raw_Rwindow_request_redraw";
extern fn Rwindow_set_continuous_redraw(
    window:  u32,
    enabled: i32,
) = "goose_raven_raw_Rwindow_set_continuous_redraw";
extern fn Rdrop_set_highlight_rect(
    x:      f32,
    y:      f32,
    width:  f32,
    height: f32,
) = "goose_raven_raw_Rdrop_set_highlight_rect";
extern fn Rwindow_get_focused_widget(
    window: u32,
) -> u32 = "goose_raven_raw_Rwindow_get_focused_widget";
extern fn Rwindow_get_hovered_widget(
    window: u32,
) -> u32 = "goose_raven_raw_Rwindow_get_hovered_widget";
extern fn Rwindow_get_mouse_position(
    window: u32,
    x:      f32&,
    y:      f32&,
) = "goose_raven_raw_Rwindow_get_mouse_position";
extern fn Rwindow_inject_mouse_move(
    window: u32,
    x:      f32,
    y:      f32,
) = "goose_raven_raw_Rwindow_inject_mouse_move";
extern fn Rwindow_inject_mouse_button(
    window:  u32,
    button:  i32,
    pressed: i32,
) = "goose_raven_raw_Rwindow_inject_mouse_button";
extern fn Rwindow_inject_mouse_wheel(
    window:  u32,
    wheel_x: f32,
    wheel_y: f32,
) = "goose_raven_raw_Rwindow_inject_mouse_wheel";
extern fn Rwindow_inject_key(
    window:    u32,
    key:       i32,
    pressed:   i32,
    modifiers: u32,
) = "goose_raven_raw_Rwindow_inject_key";
extern fn Rwindow_inject_text(
    window: u32,
    text:   const u8[:],
) = "goose_raven_raw_Rwindow_inject_text";
extern fn Rwindow_inject_drag(
    window: u32,
    x:      f32,
    y:      f32,
    inside: i32,
) -> i32 = "goose_raven_raw_Rwindow_inject_drag";
extern fn Rwindow_inject_back(window: u32) -> i32 = "goose_raven_raw_Rwindow_inject_back";
extern fn Rwindow_is_key_down(window: u32, key: i32) -> i32 = "goose_raven_raw_Rwindow_is_key_down";
extern fn Rwindow_is_mouse_button_down(
    window: u32,
    button: i32,
) -> i32 = "goose_raven_raw_Rwindow_is_mouse_button_down";
extern fn Rwindow_get_modifiers(window: u32) -> u32 = "goose_raven_raw_Rwindow_get_modifiers";
extern fn Rwindow_is_mouse_inside(window: u32) -> i32 = "goose_raven_raw_Rwindow_is_mouse_inside";
extern fn Rwindow_wants_text_input(window: u32) -> i32 = "goose_raven_raw_Rwindow_wants_text_input";
extern fn Rwindow_get_text_input_info(
    window: u32,
    info:   RTextInputInfo&,
) -> i32 = "goose_raven_raw_Rwindow_get_text_input_info";
extern fn Rwindow_get_text_input_text(
    window: u32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rwindow_get_text_input_text";
extern fn Rwindow_get_text_input_selection(
    window: u32,
    start:  i32&,
    end:    i32&,
) -> i32 = "goose_raven_raw_Rwindow_get_text_input_selection";
extern fn Rwindow_set_text_input_selection(
    window: u32,
    start:  i32,
    end:    i32,
) -> i32 = "goose_raven_raw_Rwindow_set_text_input_selection";
extern fn Rwindow_replace_text_input(
    window: u32,
    start:  i32,
    end:    i32,
    text:   const u8[:],
) -> i32 = "goose_raven_raw_Rwindow_replace_text_input";
extern fn Rwindow_has_popup(window: u32) -> i32 = "goose_raven_raw_Rwindow_has_popup";
extern fn Rwindow_get_text_input_rect(
    window: u32,
    x:      i32&,
    y:      i32&,
    width:  i32&,
    height: i32&,
) -> i32 = "goose_raven_raw_Rwindow_get_text_input_rect";
extern fn Rwindow_get_popup_count(window: u32) -> i32 = "goose_raven_raw_Rwindow_get_popup_count";
extern fn Rwindow_get_popup(window: u32, index: i32) -> u32 = "goose_raven_raw_Rwindow_get_popup";
extern fn Rwindow_set_tab_navigation(
    window:  u32,
    enabled: i32,
) = "goose_raven_raw_Rwindow_set_tab_navigation";
extern fn Rdrag_begin(
    source: u32,
    type_:  const u8[:],
    data:   const u8[:],
    label:  const u8[:],
) -> i32 = "goose_raven_raw_Rdrag_begin";
extern fn Rdrag_is_active(window: u32) -> i32 = "goose_raven_raw_Rdrag_is_active";
extern fn Rdrag_get_type(window: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rdrag_get_type";
extern fn Rdrag_get_data(window: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rdrag_get_data";
extern fn Rdrag_cancel(window: u32) = "goose_raven_raw_Rdrag_cancel";
extern fn Rwindow_register_shortcut(
    window:    u32,
    key:       i32,
    modifiers: u32,
    action:    const u8[:],
) = "goose_raven_raw_Rwindow_register_shortcut";
extern fn Rwindow_unregister_shortcut(
    window:    u32,
    key:       i32,
    modifiers: u32,
) = "goose_raven_raw_Rwindow_unregister_shortcut";

// ---- raven_touch.h ----
extern fn Rtouch_get_settings(settings: RTouchSettings&) = "goose_raven_raw_Rtouch_get_settings";
extern fn Rtouch_set_settings(settings: RTouchSettings&) = "goose_raven_raw_Rtouch_set_settings";
extern fn Rtouch_get_default_settings(
    settings: RTouchSettings&,
) = "goose_raven_raw_Rtouch_get_default_settings";
extern fn Rwindow_set_touch_settings(
    window:   u32,
    settings: RTouchSettings&,
) = "goose_raven_raw_Rwindow_set_touch_settings";
extern fn Rwindow_get_touch_settings(
    window:   u32,
    settings: RTouchSettings&,
) = "goose_raven_raw_Rwindow_get_touch_settings";
extern fn Rwidget_set_touch_mode(widget: u32, mode: i32) = "goose_raven_raw_Rwidget_set_touch_mode";
extern fn Rwidget_get_touch_mode(widget: u32) -> i32 = "goose_raven_raw_Rwidget_get_touch_mode";
extern fn Rwidget_set_touch_gestures(
    widget:  u32,
    enabled: i32,
) = "goose_raven_raw_Rwidget_set_touch_gestures";
extern fn Rwidget_get_touch_gestures(
    widget: u32,
) -> i32 = "goose_raven_raw_Rwidget_get_touch_gestures";
extern fn Rwidget_set_pen_mouse(
    widget:  u32,
    enabled: i32,
) = "goose_raven_raw_Rwidget_set_pen_mouse";
extern fn Rwidget_get_pen_mouse(widget: u32) -> i32 = "goose_raven_raw_Rwidget_get_pen_mouse";
extern fn Rwindow_get_touch_count(window: u32) -> i32 = "goose_raven_raw_Rwindow_get_touch_count";
extern fn Rwindow_is_pen_in_range(window: u32) -> i32 = "goose_raven_raw_Rwindow_is_pen_in_range";
extern fn Rwindow_is_touch_active(window: u32) -> i32 = "goose_raven_raw_Rwindow_is_touch_active";
extern fn Rwindow_inject_touch(
    window: u32,
    id:     i32,
    phase:  i32,
    x:      f32,
    y:      f32,
) = "goose_raven_raw_Rwindow_inject_touch";
extern fn Rwindow_inject_pen(
    window:   u32,
    phase:    i32,
    x:        f32,
    y:        f32,
    pressure: f32,
    tilt_x:   f32,
    tilt_y:   f32,
    buttons:  u32,
    eraser:   i32,
) = "goose_raven_raw_Rwindow_inject_pen";
extern fn Rwindow_inject_trackpad_gesture(
    window:         u32,
    kind:           i32,
    phase:          i32,
    x:              f32,
    y:              f32,
    scale_delta:    f32,
    rotation_delta: f32,
    pan_x:          f32,
    pan_y:          f32,
    fingers:        i32,
) = "goose_raven_raw_Rwindow_inject_trackpad_gesture";
extern fn Rwindow_inject_trackpad_scroll(
    window: u32,
    dx:     f32,
    dy:     f32,
) = "goose_raven_raw_Rwindow_inject_trackpad_scroll";
extern fn Rwindow_inject_trackpad_scroll_end(
    window: u32,
) = "goose_raven_raw_Rwindow_inject_trackpad_scroll_end";
extern fn Rwindow_advance_touch(
    window:  u32,
    seconds: f64,
) = "goose_raven_raw_Rwindow_advance_touch";

// ---- raven_style.h ----
extern fn Rlook_set(look: i32) = "goose_raven_raw_Rlook_set";
extern fn Rlook_get() -> i32 = "goose_raven_raw_Rlook_get";
extern fn Rtheme_apply(theme: i32) = "goose_raven_raw_Rtheme_apply";
extern fn Rtheme_set_color(
    role: i32,
    r:    f32,
    g:    f32,
    b:    f32,
    a:    f32,
) = "goose_raven_raw_Rtheme_set_color";
extern fn Rtheme_get_color(
    role: i32,
    r:    f32&,
    g:    f32&,
    b:    f32&,
    a:    f32&,
) = "goose_raven_raw_Rtheme_get_color";
extern fn Rtheme_set_metric(metric: i32, value: f32) = "goose_raven_raw_Rtheme_set_metric";
extern fn Rtheme_get_metric(metric: i32) -> f32 = "goose_raven_raw_Rtheme_get_metric";
extern fn Rtheme_set_material(material: i32) = "goose_raven_raw_Rtheme_set_material";
extern fn Rtheme_get_material() -> i32 = "goose_raven_raw_Rtheme_get_material";
extern fn Rtheme_set_font(font: u32) = "goose_raven_raw_Rtheme_set_font";
extern fn Rtheme_get_font() -> u32 = "goose_raven_raw_Rtheme_get_font";
extern fn Rtheme_set_accent(r: f32, g: f32, b: f32) = "goose_raven_raw_Rtheme_set_accent";
extern fn Rtheme_set_dark(dark: i32) = "goose_raven_raw_Rtheme_set_dark";
extern fn Rtheme_get_system_dark() -> i32 = "goose_raven_raw_Rtheme_get_system_dark";
extern fn Rtheme_follow_system(enabled: i32) = "goose_raven_raw_Rtheme_follow_system";
extern fn Rtheme_is_dark() -> i32 = "goose_raven_raw_Rtheme_is_dark";
extern fn Rtheme_set_wallpaper(texture: u32) = "goose_raven_raw_Rtheme_set_wallpaper";
extern fn Rtheme_get_wallpaper() -> u32 = "goose_raven_raw_Rtheme_get_wallpaper";
extern fn Rtheme_set_style_color(
    widget:      const u8[:],
    style_class: const u8[:],
    role:        i32,
    r:           f32,
    g:           f32,
    b:           f32,
    a:           f32,
) = "goose_raven_raw_Rtheme_set_style_color";
extern fn Rtheme_set_style_metric(
    widget:      const u8[:],
    style_class: const u8[:],
    metric:      i32,
    value:       f32,
) = "goose_raven_raw_Rtheme_set_style_metric";
extern fn Rtheme_set_style_material(
    widget:      const u8[:],
    style_class: const u8[:],
    material:    i32,
) = "goose_raven_raw_Rtheme_set_style_material";
extern fn Rtheme_clear_styles() = "goose_raven_raw_Rtheme_clear_styles";
extern fn Rtheme_load(path: const u8[:], dst: u8[:]) -> i64 = "goose_raven_raw_Rtheme_load";
extern fn Rtheme_load_from_memory(
    xml: const u8[:],
    dst: u8[:],
) -> i64 = "goose_raven_raw_Rtheme_load_from_memory";
extern fn Rtheme_use(name: const u8[:]) -> i32 = "goose_raven_raw_Rtheme_use";
extern fn Rtheme_get_name(dst: u8[:]) -> i64 = "goose_raven_raw_Rtheme_get_name";
extern fn Rtheme_get_count() -> i32 = "goose_raven_raw_Rtheme_get_count";
extern fn Rtheme_get_name_at(index: i32, dst: u8[:]) -> i64 = "goose_raven_raw_Rtheme_get_name_at";
extern fn Rtheme_save(path: const u8[:], name: const u8[:]) -> i32 = "goose_raven_raw_Rtheme_save";

// ---- raven_resources.h ----
extern fn Rfont_create(data: const u8[:]) -> u32 = "goose_raven_raw_Rfont_create";
extern fn Rfont_create_from_file(
    path: const u8[:],
) -> u32 = "goose_raven_raw_Rfont_create_from_file";
extern fn Rfont_destroy(font: u32) = "goose_raven_raw_Rfont_destroy";
extern fn Rfont_is_valid(font: u32) -> i32 = "goose_raven_raw_Rfont_is_valid";
extern fn Rfont_get_default() -> u32 = "goose_raven_raw_Rfont_get_default";
extern fn Rfont_get_monospace() -> u32 = "goose_raven_raw_Rfont_get_monospace";
extern fn Rfont_set_fallback(font: u32, fallback: u32) = "goose_raven_raw_Rfont_set_fallback";
extern fn Rfont_set_variant(
    font:    u32,
    style:   i32,
    variant: u32,
) = "goose_raven_raw_Rfont_set_variant";
extern fn Rfont_get_variant(font: u32, style: i32) -> u32 = "goose_raven_raw_Rfont_get_variant";
extern fn Rfont_measure_text(
    font:   u32,
    size:   f32,
    text:   const u8[:],
    width:  f32&,
    height: f32&,
) = "goose_raven_raw_Rfont_measure_text";
extern fn Rtexture_create(data: const u8[:]) -> u32 = "goose_raven_raw_Rtexture_create";
extern fn Rtexture_create_async(data: const u8[:]) -> u32 = "goose_raven_raw_Rtexture_create_async";
extern fn Rtexture_create_from_svg(
    svg:   const u8[:],
    scale: f32,
) -> u32 = "goose_raven_raw_Rtexture_create_from_svg";
extern fn Rtexture_get_density(texture: u32) -> f32 = "goose_raven_raw_Rtexture_get_density";
extern fn Rtexture_create_from_file(
    path: const u8[:],
) -> u32 = "goose_raven_raw_Rtexture_create_from_file";
extern fn Rtexture_create_from_file_async(
    path: const u8[:],
) -> u32 = "goose_raven_raw_Rtexture_create_from_file_async";
extern fn Rtexture_create_from_pixels(
    rgba:   const u8[:],
    width:  i32,
    height: i32,
) -> u32 = "goose_raven_raw_Rtexture_create_from_pixels";
extern fn Rtexture_update(
    texture: u32,
    rgba:    const u8[:],
    width:   i32,
    height:  i32,
) = "goose_raven_raw_Rtexture_update";
extern fn Rtexture_is_ready(texture: u32) -> i32 = "goose_raven_raw_Rtexture_is_ready";
extern fn Rtexture_wait(texture: u32) = "goose_raven_raw_Rtexture_wait";
extern fn Rtexture_destroy(texture: u32) = "goose_raven_raw_Rtexture_destroy";
extern fn Rtexture_is_valid(texture: u32) -> i32 = "goose_raven_raw_Rtexture_is_valid";
extern fn Rtexture_get_size(
    texture: u32,
    width:   i32&,
    height:  i32&,
) = "goose_raven_raw_Rtexture_get_size";
extern fn Rtexture_set_filter(texture: u32, filter: i32) = "goose_raven_raw_Rtexture_set_filter";

// ---- raven_widget.h ----
extern fn Rwidget_create(type_: i32) -> u32 = "goose_raven_raw_Rwidget_create";
extern fn Rwidget_destroy(widget: u32) = "goose_raven_raw_Rwidget_destroy";
extern fn Rwidget_is_valid(widget: u32) -> i32 = "goose_raven_raw_Rwidget_is_valid";
extern fn Rwidget_get_type(widget: u32) -> i32 = "goose_raven_raw_Rwidget_get_type";
extern fn Rwidget_add_child(parent: u32, child: u32) -> u32 = "goose_raven_raw_Rwidget_add_child";
extern fn Rwidget_insert_child(
    parent: u32,
    child:  u32,
    index:  i32,
) -> u32 = "goose_raven_raw_Rwidget_insert_child";
extern fn Rwidget_remove_child(parent: u32, child: u32) = "goose_raven_raw_Rwidget_remove_child";
extern fn Rwidget_clear_children(parent: u32) = "goose_raven_raw_Rwidget_clear_children";
extern fn Rwidget_get_parent(widget: u32) -> u32 = "goose_raven_raw_Rwidget_get_parent";
extern fn Rwidget_get_child_count(widget: u32) -> i32 = "goose_raven_raw_Rwidget_get_child_count";
extern fn Rwidget_get_child(widget: u32, index: i32) -> u32 = "goose_raven_raw_Rwidget_get_child";
extern fn Rwidget_get_window(widget: u32) -> u32 = "goose_raven_raw_Rwidget_get_window";
extern fn Rwidget_set_name(widget: u32, name: const u8[:]) = "goose_raven_raw_Rwidget_set_name";
extern fn Rwidget_get_name(widget: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rwidget_get_name";
extern fn Rwidget_find(scope: u32, name: const u8[:]) -> u32 = "goose_raven_raw_Rwidget_find";
extern fn Rslot_set_padding(
    child:  u32,
    left:   f32,
    top:    f32,
    right:  f32,
    bottom: f32,
) = "goose_raven_raw_Rslot_set_padding";
extern fn Rslot_set_halign(child: u32, align: i32) = "goose_raven_raw_Rslot_set_halign";
extern fn Rslot_set_valign(child: u32, align: i32) = "goose_raven_raw_Rslot_set_valign";
extern fn Rslot_set_auto(child: u32) = "goose_raven_raw_Rslot_set_auto";
extern fn Rslot_set_fill(child: u32, coefficient: f32) = "goose_raven_raw_Rslot_set_fill";
extern fn Rslot_set_max_size(child: u32, max_size: f32) = "goose_raven_raw_Rslot_set_max_size";
extern fn Rslot_set_grid(child: u32, column: i32, row: i32) = "goose_raven_raw_Rslot_set_grid";
extern fn Rslot_set_grid_span(
    child:       u32,
    column_span: i32,
    row_span:    i32,
) = "goose_raven_raw_Rslot_set_grid_span";
extern fn Rslot_set_anchors(
    child: u32,
    min_x: f32,
    min_y: f32,
    max_x: f32,
    max_y: f32,
) = "goose_raven_raw_Rslot_set_anchors";
extern fn Rslot_set_position(child: u32, x: f32, y: f32) = "goose_raven_raw_Rslot_set_position";
extern fn Rslot_set_size(child: u32, width: f32, height: f32) = "goose_raven_raw_Rslot_set_size";
extern fn Rslot_set_alignment(child: u32, x: f32, y: f32) = "goose_raven_raw_Rslot_set_alignment";
extern fn Rslot_set_title(child: u32, title: const u8[:]) = "goose_raven_raw_Rslot_set_title";
extern fn Rwidget_set_visibility(
    widget:     u32,
    visibility: i32,
) = "goose_raven_raw_Rwidget_set_visibility";
extern fn Rwidget_get_visibility(widget: u32) -> i32 = "goose_raven_raw_Rwidget_get_visibility";
extern fn Rwidget_set_enabled(widget: u32, enabled: i32) = "goose_raven_raw_Rwidget_set_enabled";
extern fn Rwidget_is_enabled(widget: u32) -> i32 = "goose_raven_raw_Rwidget_is_enabled";
extern fn Rwidget_set_hit_testable(
    widget:       u32,
    hit_testable: i32,
) = "goose_raven_raw_Rwidget_set_hit_testable";
extern fn Rwidget_set_opacity(widget: u32, opacity: f32) = "goose_raven_raw_Rwidget_set_opacity";
extern fn Rwidget_set_transition(
    widget:        u32,
    transition:    i32,
    delay_seconds: f32,
) = "goose_raven_raw_Rwidget_set_transition";
extern fn Rwidget_play_transition(
    widget:        u32,
    transition:    i32,
    delay_seconds: f32,
) = "goose_raven_raw_Rwidget_play_transition";
extern fn Rwidget_set_clipping(widget: u32, clip: i32) = "goose_raven_raw_Rwidget_set_clipping";
extern fn Rwidget_set_tooltip(
    widget: u32,
    text:   const u8[:],
) = "goose_raven_raw_Rwidget_set_tooltip";
extern fn Rwidget_get_tooltip(
    widget: u32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rwidget_get_tooltip";
extern fn Rwidget_set_cursor(widget: u32, cursor: i32) = "goose_raven_raw_Rwidget_set_cursor";
extern fn Rwidget_set_size(
    widget: u32,
    width:  f32,
    height: f32,
) = "goose_raven_raw_Rwidget_set_size";
extern fn Rwidget_set_min_size(
    widget: u32,
    width:  f32,
    height: f32,
) = "goose_raven_raw_Rwidget_set_min_size";
extern fn Rwidget_set_max_size(
    widget: u32,
    width:  f32,
    height: f32,
) = "goose_raven_raw_Rwidget_set_max_size";
extern fn Rwidget_get_rect(
    widget: u32,
    x:      f32&,
    y:      f32&,
    width:  f32&,
    height: f32&,
) = "goose_raven_raw_Rwidget_get_rect";
extern fn Rwidget_get_desired_size(
    widget: u32,
    width:  f32&,
    height: f32&,
) = "goose_raven_raw_Rwidget_get_desired_size";
extern fn Rwidget_is_hovered(widget: u32) -> i32 = "goose_raven_raw_Rwidget_is_hovered";
extern fn Rwidget_set_focusable(
    widget:    u32,
    focusable: i32,
) = "goose_raven_raw_Rwidget_set_focusable";
extern fn Rwidget_focus(widget: u32) = "goose_raven_raw_Rwidget_focus";
extern fn Rwidget_is_focused(widget: u32) -> i32 = "goose_raven_raw_Rwidget_is_focused";
extern fn Rwidget_set_action(
    widget: u32,
    action: const u8[:],
) = "goose_raven_raw_Rwidget_set_action";
extern fn Rwidget_get_action(widget: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rwidget_get_action";
extern fn Rwidget_set_window_drag(
    widget:  u32,
    enabled: i32,
) = "goose_raven_raw_Rwidget_set_window_drag";
extern fn Rwidget_hit_test(root_: u32, x: f32, y: f32) -> u32 = "goose_raven_raw_Rwidget_hit_test";
extern fn Rwidget_pick(root_: u32, x: f32, y: f32) -> u32 = "goose_raven_raw_Rwidget_pick";
extern fn Rwidget_set_context_menu(
    widget: u32,
    menu:   u32,
) = "goose_raven_raw_Rwidget_set_context_menu";
extern fn Rwidget_invalidate(widget: u32) = "goose_raven_raw_Rwidget_invalidate";
extern fn Rwidget_set_color(
    widget: u32,
    role:   i32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rwidget_set_color";
extern fn Rwidget_clear_color(widget: u32, role: i32) = "goose_raven_raw_Rwidget_clear_color";
extern fn Rwidget_get_color(
    widget: u32,
    role:   i32,
    r:      f32&,
    g:      f32&,
    b:      f32&,
    a:      f32&,
) = "goose_raven_raw_Rwidget_get_color";
extern fn Rwidget_set_material(widget: u32, material: i32) = "goose_raven_raw_Rwidget_set_material";
extern fn Rwidget_get_material(widget: u32) -> i32 = "goose_raven_raw_Rwidget_get_material";
extern fn Rwidget_set_metric(
    widget: u32,
    metric: i32,
    value:  f32,
) = "goose_raven_raw_Rwidget_set_metric";
extern fn Rwidget_clear_metric(widget: u32, metric: i32) = "goose_raven_raw_Rwidget_clear_metric";
extern fn Rwidget_get_metric(
    widget: u32,
    metric: i32,
) -> f32 = "goose_raven_raw_Rwidget_get_metric";
extern fn Rwidget_set_class(
    widget:  u32,
    classes: const u8[:],
) = "goose_raven_raw_Rwidget_set_class";
extern fn Rwidget_get_class(widget: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rwidget_get_class";
extern fn Rwidget_add_class(
    widget:      u32,
    style_class: const u8[:],
) = "goose_raven_raw_Rwidget_add_class";
extern fn Rwidget_remove_class(
    widget:      u32,
    style_class: const u8[:],
) = "goose_raven_raw_Rwidget_remove_class";
extern fn Rwidget_has_class(
    widget:      u32,
    style_class: const u8[:],
) -> i32 = "goose_raven_raw_Rwidget_has_class";
extern fn Rwidget_set_theme(
    widget: u32,
    name:   const u8[:],
) -> i32 = "goose_raven_raw_Rwidget_set_theme";
extern fn Rwidget_get_theme(widget: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rwidget_get_theme";
extern fn Rwidget_set_font(widget: u32, font: u32) = "goose_raven_raw_Rwidget_set_font";
extern fn Rwidget_get_font(widget: u32) -> u32 = "goose_raven_raw_Rwidget_get_font";

// ---- raven_layout.h ----
extern fn Rpanel_set_spacing(panel: u32, spacing: f32) = "goose_raven_raw_Rpanel_set_spacing";
extern fn Rpanel_get_spacing(panel: u32) -> f32 = "goose_raven_raw_Rpanel_get_spacing";
extern fn Rgrid_set_column_fill(
    grid:        u32,
    column:      i32,
    coefficient: f32,
) = "goose_raven_raw_Rgrid_set_column_fill";
extern fn Rgrid_set_row_fill(
    grid:        u32,
    row:         i32,
    coefficient: f32,
) = "goose_raven_raw_Rgrid_set_row_fill";
extern fn Runiform_grid_set_columns(
    grid:    u32,
    columns: i32,
) = "goose_raven_raw_Runiform_grid_set_columns";
extern fn Runiform_grid_set_min_cell_size(
    grid:   u32,
    width:  f32,
    height: f32,
) = "goose_raven_raw_Runiform_grid_set_min_cell_size";
extern fn Rborder_set_padding(
    border: u32,
    left:   f32,
    top:    f32,
    right:  f32,
    bottom: f32,
) = "goose_raven_raw_Rborder_set_padding";
extern fn Rborder_set_background(
    border: u32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rborder_set_background";
extern fn Rborder_set_outline(
    border: u32,
    width:  f32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rborder_set_outline";
extern fn Rborder_set_corner_radius(
    border:       u32,
    top_left:     f32,
    top_right:    f32,
    bottom_right: f32,
    bottom_left:  f32,
) = "goose_raven_raw_Rborder_set_corner_radius";
extern fn Rborder_set_shadow(
    border:   u32,
    blur:     f32,
    offset_x: f32,
    offset_y: f32,
) = "goose_raven_raw_Rborder_set_shadow";
extern fn Rborder_set_material(border: u32, material: i32) = "goose_raven_raw_Rborder_set_material";
extern fn Rsize_box_set_aspect_ratio(
    size_box: u32,
    ratio:    f32,
) = "goose_raven_raw_Rsize_box_set_aspect_ratio";
extern fn Rspacer_set_size(
    spacer: u32,
    width:  f32,
    height: f32,
) = "goose_raven_raw_Rspacer_set_size";
extern fn Rscroll_box_set_orientation(
    scroll_box:  u32,
    orientation: i32,
) = "goose_raven_raw_Rscroll_box_set_orientation";
extern fn Rscroll_box_set_scroll_both(
    scroll_box: u32,
    enabled:    i32,
) = "goose_raven_raw_Rscroll_box_set_scroll_both";
extern fn Rscroll_box_set_offset(
    scroll_box: u32,
    x:          f32,
    y:          f32,
) = "goose_raven_raw_Rscroll_box_set_offset";
extern fn Rscroll_box_get_offset(
    scroll_box: u32,
    x:          f32&,
    y:          f32&,
) = "goose_raven_raw_Rscroll_box_get_offset";
extern fn Rscroll_box_scroll_to_end(scroll_box: u32) = "goose_raven_raw_Rscroll_box_scroll_to_end";
extern fn Rwidget_scroll_into_view(widget: u32) = "goose_raven_raw_Rwidget_scroll_into_view";
extern fn Rsplitter_set_orientation(
    splitter:    u32,
    orientation: i32,
) = "goose_raven_raw_Rsplitter_set_orientation";
extern fn Rsplitter_set_min_pane_size(
    splitter: u32,
    size:     f32,
) = "goose_raven_raw_Rsplitter_set_min_pane_size";
extern fn Rbackground_blur_create() -> u32 = "goose_raven_raw_Rbackground_blur_create";
extern fn Rbackground_blur_set_style(
    blur:  u32,
    style: i32,
) = "goose_raven_raw_Rbackground_blur_set_style";
extern fn Rbackground_blur_get_style(
    blur: u32,
) -> i32 = "goose_raven_raw_Rbackground_blur_get_style";
extern fn Rbackground_blur_set_radius(
    blur:   u32,
    radius: f32,
) = "goose_raven_raw_Rbackground_blur_set_radius";
extern fn Rbackground_blur_get_radius(
    blur: u32,
) -> f32 = "goose_raven_raw_Rbackground_blur_get_radius";
extern fn Rbackground_blur_set_tint(
    blur: u32,
    r:    f32,
    g:    f32,
    b:    f32,
    a:    f32,
) = "goose_raven_raw_Rbackground_blur_set_tint";
extern fn Rbackground_blur_clear_tint(blur: u32) = "goose_raven_raw_Rbackground_blur_clear_tint";
extern fn Rbackground_blur_set_saturation(
    blur:       u32,
    saturation: f32,
) = "goose_raven_raw_Rbackground_blur_set_saturation";
extern fn Rbackground_blur_set_grain(
    blur:  u32,
    grain: f32,
) = "goose_raven_raw_Rbackground_blur_set_grain";
extern fn Rbackground_blur_set_corner_radius(
    blur:         u32,
    top_left:     f32,
    top_right:    f32,
    bottom_right: f32,
    bottom_left:  f32,
) = "goose_raven_raw_Rbackground_blur_set_corner_radius";
extern fn Rbackground_blur_set_padding(
    blur:   u32,
    left:   f32,
    top:    f32,
    right:  f32,
    bottom: f32,
) = "goose_raven_raw_Rbackground_blur_set_padding";
extern fn Rbackground_blur_set_shadow(
    blur:        u32,
    shadow_blur: f32,
) = "goose_raven_raw_Rbackground_blur_set_shadow";
extern fn Rswitcher_set_index(switcher: u32, index: i32) = "goose_raven_raw_Rswitcher_set_index";
extern fn Rswitcher_get_index(switcher: u32) -> i32 = "goose_raven_raw_Rswitcher_get_index";
extern fn Rtab_view_add_tab(
    tab_view: u32,
    title:    const u8[:],
    content:  u32,
) -> i32 = "goose_raven_raw_Rtab_view_add_tab";
extern fn Rtab_view_set_active(tab_view: u32, index: i32) = "goose_raven_raw_Rtab_view_set_active";
extern fn Rtab_view_get_active(tab_view: u32) -> i32 = "goose_raven_raw_Rtab_view_get_active";
extern fn Rtab_view_set_documents(
    tab_view:  u32,
    documents: i32,
) = "goose_raven_raw_Rtab_view_set_documents";
extern fn Rtab_view_get_tab_count(tab_view: u32) -> i32 = "goose_raven_raw_Rtab_view_get_tab_count";
extern fn Rtab_view_get_tab(tab_view: u32, index: i32) -> u32 = "goose_raven_raw_Rtab_view_get_tab";
extern fn Rtab_view_find_tab(
    tab_view: u32,
    content:  u32,
) -> i32 = "goose_raven_raw_Rtab_view_find_tab";
extern fn Rtab_view_set_tab_title(
    tab_view: u32,
    content:  u32,
    title:    const u8[:],
) = "goose_raven_raw_Rtab_view_set_tab_title";
extern fn Rtab_view_set_tab_icon(
    tab_view: u32,
    content:  u32,
    texture:  u32,
    u0:       f32,
    v0:       f32,
    u1:       f32,
    v1:       f32,
    tint:     i32,
) = "goose_raven_raw_Rtab_view_set_tab_icon";
extern fn Rtab_view_set_tab_closable(
    tab_view: u32,
    content:  u32,
    closable: i32,
) = "goose_raven_raw_Rtab_view_set_tab_closable";
extern fn Rtab_view_show_tab(tab_view: u32, content: u32) = "goose_raven_raw_Rtab_view_show_tab";
extern fn Rexpander_set_title(
    expander: u32,
    title:    const u8[:],
) = "goose_raven_raw_Rexpander_set_title";
extern fn Rexpander_get_title(
    expander: u32,
    dst:      u8[:],
) -> i64 = "goose_raven_raw_Rexpander_get_title";
extern fn Rexpander_set_expanded(
    expander: u32,
    expanded: i32,
) = "goose_raven_raw_Rexpander_set_expanded";
extern fn Rexpander_is_expanded(expander: u32) -> i32 = "goose_raven_raw_Rexpander_is_expanded";
extern fn Rset_layout_direction(direction: i32) = "goose_raven_raw_Rset_layout_direction";
extern fn Rget_layout_direction() -> i32 = "goose_raven_raw_Rget_layout_direction";
extern fn Rwidget_set_direction(
    widget:    u32,
    direction: i32,
) = "goose_raven_raw_Rwidget_set_direction";
extern fn Rwidget_get_direction(widget: u32) -> i32 = "goose_raven_raw_Rwidget_get_direction";

// ---- raven_controls.h ----
extern fn Rlabel_create(text: const u8[:]) -> u32 = "goose_raven_raw_Rlabel_create";
extern fn Rlabel_set_text(label: u32, text: const u8[:]) = "goose_raven_raw_Rlabel_set_text";
extern fn Rlabel_get_text(label: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rlabel_get_text";
extern fn Rlabel_set_font(label: u32, font: u32) = "goose_raven_raw_Rlabel_set_font";
extern fn Rlabel_set_text_size(label: u32, size: f32) = "goose_raven_raw_Rlabel_set_text_size";
extern fn Rlabel_set_text_align(label: u32, align: i32) = "goose_raven_raw_Rlabel_set_text_align";
extern fn Rlabel_set_wrap(label: u32, wrap: i32) = "goose_raven_raw_Rlabel_set_wrap";
extern fn Rlabel_set_color(
    label: u32,
    r:     f32,
    g:     f32,
    b:     f32,
    a:     f32,
) = "goose_raven_raw_Rlabel_set_color";
extern fn Rlabel_set_markdown(label: u32, enabled: i32) = "goose_raven_raw_Rlabel_set_markdown";
extern fn Rlabel_get_markdown(label: u32) -> i32 = "goose_raven_raw_Rlabel_get_markdown";
extern fn Rlabel_get_plain_text(
    label: u32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rlabel_get_plain_text";
extern fn Rlabel_set_selectable(
    label:      u32,
    selectable: i32,
) = "goose_raven_raw_Rlabel_set_selectable";
extern fn Rlabel_get_selectable(label: u32) -> i32 = "goose_raven_raw_Rlabel_get_selectable";
extern fn Rlabel_get_selected_text(
    label: u32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rlabel_get_selected_text";
extern fn Rlabel_select_all(label: u32) = "goose_raven_raw_Rlabel_select_all";
extern fn Rlabel_clear_selection(label: u32) = "goose_raven_raw_Rlabel_clear_selection";
extern fn Rbutton_create(text: const u8[:]) -> u32 = "goose_raven_raw_Rbutton_create";
extern fn Rbutton_set_text(button: u32, text: const u8[:]) = "goose_raven_raw_Rbutton_set_text";
extern fn Rbutton_set_style(button: u32, style: i32) = "goose_raven_raw_Rbutton_set_style";
extern fn Rcheckbox_create(text: const u8[:]) -> u32 = "goose_raven_raw_Rcheckbox_create";
extern fn Rcheckbox_set_text(
    checkbox: u32,
    text:     const u8[:],
) = "goose_raven_raw_Rcheckbox_set_text";
extern fn Rcheckbox_get_text(
    checkbox: u32,
    dst:      u8[:],
) -> i64 = "goose_raven_raw_Rcheckbox_get_text";
extern fn Rcheckbox_set_checked(
    checkbox: u32,
    checked:  i32,
) = "goose_raven_raw_Rcheckbox_set_checked";
extern fn Rcheckbox_is_checked(checkbox: u32) -> i32 = "goose_raven_raw_Rcheckbox_is_checked";
extern fn Rcheckbox_set_style(checkbox: u32, style: i32) = "goose_raven_raw_Rcheckbox_set_style";
extern fn Rslider_set_range(
    slider:  u32,
    minimum: f32,
    maximum: f32,
) = "goose_raven_raw_Rslider_set_range";
extern fn Rslider_set_value(slider: u32, value: f32) = "goose_raven_raw_Rslider_set_value";
extern fn Rslider_get_value(slider: u32) -> f32 = "goose_raven_raw_Rslider_get_value";
extern fn Rslider_get_range(
    slider:  u32,
    minimum: f32&,
    maximum: f32&,
    step:    f32&,
) = "goose_raven_raw_Rslider_get_range";
extern fn Rslider_set_step(slider: u32, step: f32) = "goose_raven_raw_Rslider_set_step";
extern fn Rslider_set_orientation(
    slider:      u32,
    orientation: i32,
) = "goose_raven_raw_Rslider_set_orientation";
extern fn Rprogress_bar_set_value(
    progress_bar: u32,
    value:        f32,
) = "goose_raven_raw_Rprogress_bar_set_value";
extern fn Rprogress_bar_get_value(
    progress_bar: u32,
) -> f32 = "goose_raven_raw_Rprogress_bar_get_value";
extern fn Rimage_set_texture(image: u32, texture: u32) = "goose_raven_raw_Rimage_set_texture";
extern fn Rimage_set_tint_color(
    image: u32,
    r:     f32,
    g:     f32,
    b:     f32,
    a:     f32,
) = "goose_raven_raw_Rimage_set_tint_color";
extern fn Rimage_set_tint_text(image: u32, enabled: i32) = "goose_raven_raw_Rimage_set_tint_text";
extern fn Rimage_set_stretch(image: u32, stretch: i32) = "goose_raven_raw_Rimage_set_stretch";
extern fn Rimage_set_region(
    image: u32,
    min_u: f32,
    min_v: f32,
    max_u: f32,
    max_v: f32,
) = "goose_raven_raw_Rimage_set_region";
extern fn Rimage_set_corner_radius(
    image:  u32,
    radius: f32,
) = "goose_raven_raw_Rimage_set_corner_radius";
extern fn Rtext_input_set_text(
    text_input: u32,
    text:       const u8[:],
) = "goose_raven_raw_Rtext_input_set_text";
extern fn Rtext_input_get_text(
    text_input: u32,
    dst:        u8[:],
) -> i64 = "goose_raven_raw_Rtext_input_get_text";
extern fn Rtext_input_set_placeholder(
    text_input: u32,
    text:       const u8[:],
) = "goose_raven_raw_Rtext_input_set_placeholder";
extern fn Rtext_input_set_password(
    text_input: u32,
    password:   i32,
) = "goose_raven_raw_Rtext_input_set_password";
extern fn Rtext_input_is_password(
    text_input: u32,
) -> i32 = "goose_raven_raw_Rtext_input_is_password";
extern fn Rtext_input_is_read_only(
    text_input: u32,
) -> i32 = "goose_raven_raw_Rtext_input_is_read_only";
extern fn Rtext_input_set_read_only(
    text_input: u32,
    read_only:  i32,
) = "goose_raven_raw_Rtext_input_set_read_only";
extern fn Rtext_input_set_max_length(
    text_input: u32,
    max_length: i32,
) = "goose_raven_raw_Rtext_input_set_max_length";
extern fn Rtext_input_select_all(text_input: u32) = "goose_raven_raw_Rtext_input_select_all";
extern fn Rtext_input_set_input_type(
    text_input: u32,
    type_:      i32,
) = "goose_raven_raw_Rtext_input_set_input_type";
extern fn Rtext_input_get_input_type(
    text_input: u32,
) -> i32 = "goose_raven_raw_Rtext_input_get_input_type";
extern fn Rtext_input_set_return_key(
    text_input: u32,
    key:        i32,
) = "goose_raven_raw_Rtext_input_set_return_key";
extern fn Rtext_input_get_return_key(
    text_input: u32,
) -> i32 = "goose_raven_raw_Rtext_input_get_return_key";
extern fn Rspin_box_set_range(
    spin_box: u32,
    minimum:  f64,
    maximum:  f64,
) = "goose_raven_raw_Rspin_box_set_range";
extern fn Rspin_box_set_value(spin_box: u32, value: f64) = "goose_raven_raw_Rspin_box_set_value";
extern fn Rspin_box_get_value(spin_box: u32) -> f64 = "goose_raven_raw_Rspin_box_get_value";
extern fn Rspin_box_get_range(
    spin_box: u32,
    minimum:  f64&,
    maximum:  f64&,
    step:     f64&,
) = "goose_raven_raw_Rspin_box_get_range";
extern fn Rspin_box_set_step(spin_box: u32, step: f64) = "goose_raven_raw_Rspin_box_set_step";
extern fn Rspin_box_set_decimals(
    spin_box: u32,
    decimals: i32,
) = "goose_raven_raw_Rspin_box_set_decimals";
extern fn Rspin_box_set_buttons(
    spin_box: u32,
    buttons:  i32,
) = "goose_raven_raw_Rspin_box_set_buttons";
extern fn Rspin_box_get_buttons(spin_box: u32) -> i32 = "goose_raven_raw_Rspin_box_get_buttons";
extern fn Rcombo_box_add_item(
    combo_box: u32,
    text:      const u8[:],
) -> i32 = "goose_raven_raw_Rcombo_box_add_item";
extern fn Rcombo_box_clear_items(combo_box: u32) = "goose_raven_raw_Rcombo_box_clear_items";
extern fn Rcombo_box_get_item_count(
    combo_box: u32,
) -> i32 = "goose_raven_raw_Rcombo_box_get_item_count";
extern fn Rcombo_box_get_item_text(
    combo_box: u32,
    index:     i32,
    dst:       u8[:],
) -> i64 = "goose_raven_raw_Rcombo_box_get_item_text";
extern fn Rcombo_box_set_selected(
    combo_box: u32,
    index:     i32,
) = "goose_raven_raw_Rcombo_box_set_selected";
extern fn Rcombo_box_get_selected(
    combo_box: u32,
) -> i32 = "goose_raven_raw_Rcombo_box_get_selected";
extern fn Rseparator_set_orientation(
    separator:   u32,
    orientation: i32,
) = "goose_raven_raw_Rseparator_set_orientation";
extern fn Rlist_view_add_item(
    list_view: u32,
    text:      const u8[:],
) -> i32 = "goose_raven_raw_Rlist_view_add_item";
extern fn Rlist_view_set_item_text(
    list_view: u32,
    index:     i32,
    text:      const u8[:],
) = "goose_raven_raw_Rlist_view_set_item_text";
extern fn Rlist_view_get_item_text(
    list_view: u32,
    index:     i32,
    dst:       u8[:],
) -> i64 = "goose_raven_raw_Rlist_view_get_item_text";
extern fn Rlist_view_remove_item(
    list_view: u32,
    index:     i32,
) = "goose_raven_raw_Rlist_view_remove_item";
extern fn Rlist_view_clear_items(list_view: u32) = "goose_raven_raw_Rlist_view_clear_items";
extern fn Rlist_view_get_item_count(
    list_view: u32,
) -> i32 = "goose_raven_raw_Rlist_view_get_item_count";
extern fn Rlist_view_set_selected(
    list_view: u32,
    index:     i32,
) = "goose_raven_raw_Rlist_view_set_selected";
extern fn Rlist_view_get_selected(
    list_view: u32,
) -> i32 = "goose_raven_raw_Rlist_view_get_selected";
extern fn Rlist_view_scroll_to_item(
    list_view: u32,
    index:     i32,
) = "goose_raven_raw_Rlist_view_scroll_to_item";
extern fn Rtree_view_add_item(
    tree_view:   u32,
    parent_item: u32,
    text:        const u8[:],
) -> u32 = "goose_raven_raw_Rtree_view_add_item";
extern fn Rtree_item_destroy(item: u32) = "goose_raven_raw_Rtree_item_destroy";
extern fn Rtree_view_clear_items(tree_view: u32) = "goose_raven_raw_Rtree_view_clear_items";
extern fn Rtree_item_is_valid(item: u32) -> i32 = "goose_raven_raw_Rtree_item_is_valid";
extern fn Rtree_item_set_text(item: u32, text: const u8[:]) = "goose_raven_raw_Rtree_item_set_text";
extern fn Rtree_item_get_text(item: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rtree_item_get_text";
extern fn Rtree_item_set_expanded(
    item:     u32,
    expanded: i32,
) = "goose_raven_raw_Rtree_item_set_expanded";
extern fn Rtree_item_is_expanded(item: u32) -> i32 = "goose_raven_raw_Rtree_item_is_expanded";
extern fn Rtree_view_get_item_count(
    tree_view: u32,
) -> i32 = "goose_raven_raw_Rtree_view_get_item_count";
extern fn Rtree_view_get_item(
    tree_view: u32,
    index:     i32,
) -> u32 = "goose_raven_raw_Rtree_view_get_item";
extern fn Rtree_item_get_parent(item: u32) -> u32 = "goose_raven_raw_Rtree_item_get_parent";
extern fn Rtree_item_get_child_count(
    item: u32,
) -> i32 = "goose_raven_raw_Rtree_item_get_child_count";
extern fn Rtree_item_get_child(
    item:  u32,
    index: i32,
) -> u32 = "goose_raven_raw_Rtree_item_get_child";
extern fn Rtree_view_set_selected_item(
    tree_view: u32,
    item:      u32,
) = "goose_raven_raw_Rtree_view_set_selected_item";
extern fn Rtree_view_get_selected_item(
    tree_view: u32,
) -> u32 = "goose_raven_raw_Rtree_view_get_selected_item";
extern fn Rtree_item_set_icon(
    item:    u32,
    texture: u32,
    u0:      f32,
    v0:      f32,
    u1:      f32,
    v1:      f32,
) = "goose_raven_raw_Rtree_item_set_icon";
extern fn Rtree_item_set_text_color(
    item: u32,
    r:    f32,
    g:    f32,
    b:    f32,
    a:    f32,
) = "goose_raven_raw_Rtree_item_set_text_color";
extern fn Rtree_view_set_multi_select(
    tree_view: u32,
    enabled:   i32,
) = "goose_raven_raw_Rtree_view_set_multi_select";
extern fn Rtree_item_set_selected(
    item:     u32,
    selected: i32,
) = "goose_raven_raw_Rtree_item_set_selected";
extern fn Rtree_item_is_selected(item: u32) -> i32 = "goose_raven_raw_Rtree_item_is_selected";
extern fn Rtree_view_clear_selection(tree_view: u32) = "goose_raven_raw_Rtree_view_clear_selection";
extern fn Rtree_view_get_selection_count(
    tree_view: u32,
) -> i32 = "goose_raven_raw_Rtree_view_get_selection_count";
extern fn Rtree_view_get_selection(
    tree_view: u32,
    index:     i32,
) -> u32 = "goose_raven_raw_Rtree_view_get_selection";
extern fn Rtree_view_scroll_to_item(
    tree_view: u32,
    item:      u32,
) = "goose_raven_raw_Rtree_view_scroll_to_item";
extern fn Rtree_view_set_drag_type(
    tree_view: u32,
    type_:     const u8[:],
) = "goose_raven_raw_Rtree_view_set_drag_type";
extern fn Rtree_view_get_item_at(
    tree_view: u32,
    local_x:   f32,
    local_y:   f32,
) -> u32 = "goose_raven_raw_Rtree_view_get_item_at";
extern fn Rtree_view_set_drop_highlight(
    tree_view:  u32,
    item:       u32,
    whole_tree: i32,
) = "goose_raven_raw_Rtree_view_set_drop_highlight";
extern fn Rmenu_bar_set_native(menu_bar: u32, native: i32) = "goose_raven_raw_Rmenu_bar_set_native";
extern fn Rmenu_bar_is_native(menu_bar: u32) -> i32 = "goose_raven_raw_Rmenu_bar_is_native";
extern fn Rmenu_add_menu(
    menu_bar_or_menu: u32,
    title:            const u8[:],
) -> u32 = "goose_raven_raw_Rmenu_add_menu";
extern fn Rmenu_set_title(menu: u32, title: const u8[:]) = "goose_raven_raw_Rmenu_set_title";
extern fn Rmenu_add_item(menu: u32, text: const u8[:]) -> u32 = "goose_raven_raw_Rmenu_add_item";
extern fn Rmenu_add_separator(menu: u32) -> u32 = "goose_raven_raw_Rmenu_add_separator";
extern fn Rmenu_add_header(
    menu: u32,
    text: const u8[:],
) -> u32 = "goose_raven_raw_Rmenu_add_header";
extern fn Rmenu_bar_add_divider(menu_bar: u32) -> u32 = "goose_raven_raw_Rmenu_bar_add_divider";
extern fn Rmenu_set_title_color(
    menu: u32,
    r:    f32,
    g:    f32,
    b:    f32,
    a:    f32,
) = "goose_raven_raw_Rmenu_set_title_color";
extern fn Rmenu_item_set_text(item: u32, text: const u8[:]) = "goose_raven_raw_Rmenu_item_set_text";
extern fn Rmenu_item_get_text(item: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rmenu_item_get_text";
extern fn Rmenu_item_set_shortcut(
    item:      u32,
    key:       i32,
    modifiers: u32,
) = "goose_raven_raw_Rmenu_item_set_shortcut";
extern fn Rmenu_item_set_shortcut_text(
    item: u32,
    text: const u8[:],
) = "goose_raven_raw_Rmenu_item_set_shortcut_text";
extern fn Rmenu_item_set_checkable(
    item:      u32,
    checkable: i32,
) = "goose_raven_raw_Rmenu_item_set_checkable";
extern fn Rmenu_item_set_checked(
    item:    u32,
    checked: i32,
) = "goose_raven_raw_Rmenu_item_set_checked";
extern fn Rmenu_item_set_icon(
    item:    u32,
    texture: u32,
    u0:      f32,
    v0:      f32,
    u1:      f32,
    v1:      f32,
    tint:    i32,
) = "goose_raven_raw_Rmenu_item_set_icon";
extern fn Rmenu_item_is_checked(item: u32) -> i32 = "goose_raven_raw_Rmenu_item_is_checked";
extern fn Rmenu_open(menu: u32, window: u32, x: f32, y: f32) = "goose_raven_raw_Rmenu_open";
extern fn Rwindow_close_popups(window: u32) = "goose_raven_raw_Rwindow_close_popups";
extern fn Rtile_view_refresh(tile_view: u32) = "goose_raven_raw_Rtile_view_refresh";
extern fn Rtile_view_get_count(tile_view: u32) -> i32 = "goose_raven_raw_Rtile_view_get_count";
extern fn Rtile_view_set_tile_size(
    tile_view: u32,
    width:     f32,
    height:    f32,
    icon_size: f32,
) = "goose_raven_raw_Rtile_view_set_tile_size";
extern fn Rtile_view_set_empty_text(
    tile_view: u32,
    text:      const u8[:],
) = "goose_raven_raw_Rtile_view_set_empty_text";
extern fn Rtile_view_set_icon_width(
    tile_view: u32,
    width:     f32,
) = "goose_raven_raw_Rtile_view_set_icon_width";
extern fn Rtile_view_get_section_count(
    tile_view: u32,
) -> i32 = "goose_raven_raw_Rtile_view_get_section_count";
extern fn Rtile_view_get_section_of(
    tile_view: u32,
    index:     i32,
) -> i32 = "goose_raven_raw_Rtile_view_get_section_of";
extern fn Rtile_view_set_section_folded(
    tile_view: u32,
    section:   i32,
    folded:    i32,
) = "goose_raven_raw_Rtile_view_set_section_folded";
extern fn Rtile_view_is_section_folded(
    tile_view: u32,
    section:   i32,
) -> i32 = "goose_raven_raw_Rtile_view_is_section_folded";
extern fn Rtile_view_get_section_at(
    tile_view: u32,
    local_x:   f32,
    local_y:   f32,
) -> i32 = "goose_raven_raw_Rtile_view_get_section_at";
extern fn Rtile_view_set_selected(
    tile_view: u32,
    index:     i32,
    selected:  i32,
) = "goose_raven_raw_Rtile_view_set_selected";
extern fn Rtile_view_is_selected(
    tile_view: u32,
    index:     i32,
) -> i32 = "goose_raven_raw_Rtile_view_is_selected";
extern fn Rtile_view_clear_selection(tile_view: u32) = "goose_raven_raw_Rtile_view_clear_selection";
extern fn Rtile_view_select_only(
    tile_view: u32,
    index:     i32,
) = "goose_raven_raw_Rtile_view_select_only";
extern fn Rtile_view_get_current(tile_view: u32) -> i32 = "goose_raven_raw_Rtile_view_get_current";
extern fn Rtile_view_get_selection_count(
    tile_view: u32,
) -> i32 = "goose_raven_raw_Rtile_view_get_selection_count";
extern fn Rtile_view_get_selection(
    tile_view: u32,
    nth:       i32,
) -> i32 = "goose_raven_raw_Rtile_view_get_selection";
extern fn Rtile_view_scroll_to(tile_view: u32, index: i32) = "goose_raven_raw_Rtile_view_scroll_to";
extern fn Rtile_view_get_item_at(
    tile_view: u32,
    local_x:   f32,
    local_y:   f32,
) -> i32 = "goose_raven_raw_Rtile_view_get_item_at";
extern fn Rtile_view_set_drop_highlight(
    tile_view: u32,
    index:     i32,
) = "goose_raven_raw_Rtile_view_set_drop_highlight";
extern fn Rtile_view_set_drag_type(
    tile_view: u32,
    type_:     const u8[:],
) = "goose_raven_raw_Rtile_view_set_drag_type";
extern fn Rtable_add_column(
    table:  u32,
    header: const u8[:],
    width:  f32,
) -> i32 = "goose_raven_raw_Rtable_add_column";
extern fn Rtable_get_column_count(table: u32) -> i32 = "goose_raven_raw_Rtable_get_column_count";
extern fn Rtable_clear_columns(table: u32) = "goose_raven_raw_Rtable_clear_columns";
extern fn Rtable_set_column_header(
    table:  u32,
    column: i32,
    header: const u8[:],
) = "goose_raven_raw_Rtable_set_column_header";
extern fn Rtable_get_column_header(
    table:  u32,
    column: i32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rtable_get_column_header";
extern fn Rtable_set_column_width(
    table:  u32,
    column: i32,
    width:  f32,
) = "goose_raven_raw_Rtable_set_column_width";
extern fn Rtable_get_column_width(
    table:  u32,
    column: i32,
) -> f32 = "goose_raven_raw_Rtable_get_column_width";
extern fn Rtable_set_column_fill(
    table:  u32,
    column: i32,
    fill:   f32,
) = "goose_raven_raw_Rtable_set_column_fill";
extern fn Rtable_set_column_sortable(
    table:    u32,
    column:   i32,
    sortable: i32,
) = "goose_raven_raw_Rtable_set_column_sortable";
extern fn Rtable_set_column_align(
    table:  u32,
    column: i32,
    align:  f32,
) = "goose_raven_raw_Rtable_set_column_align";
extern fn Rtable_add_row(table: u32, cells: const u8[:]) -> i32 = "goose_raven_raw_Rtable_add_row";
extern fn Rtable_set_cell(
    table:  u32,
    row:    i32,
    column: i32,
    text:   const u8[:],
) = "goose_raven_raw_Rtable_set_cell";
extern fn Rtable_get_cell(
    table:  u32,
    row:    i32,
    column: i32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rtable_get_cell";
extern fn Rtable_remove_row(table: u32, row: i32) = "goose_raven_raw_Rtable_remove_row";
extern fn Rtable_clear_rows(table: u32) = "goose_raven_raw_Rtable_clear_rows";
extern fn Rtable_get_row_count(table: u32) -> i32 = "goose_raven_raw_Rtable_get_row_count";
extern fn Rtable_set_cell_text_color(
    table:  u32,
    row:    i32,
    column: i32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rtable_set_cell_text_color";
extern fn Rtable_set_multi_select(
    table:   u32,
    enabled: i32,
) = "goose_raven_raw_Rtable_set_multi_select";
extern fn Rtable_set_row_selected(
    table:    u32,
    row:      i32,
    selected: i32,
) = "goose_raven_raw_Rtable_set_row_selected";
extern fn Rtable_is_row_selected(
    table: u32,
    row:   i32,
) -> i32 = "goose_raven_raw_Rtable_is_row_selected";
extern fn Rtable_clear_selection(table: u32) = "goose_raven_raw_Rtable_clear_selection";
extern fn Rtable_get_selection_count(
    table: u32,
) -> i32 = "goose_raven_raw_Rtable_get_selection_count";
extern fn Rtable_get_selection(
    table: u32,
    index: i32,
) -> i32 = "goose_raven_raw_Rtable_get_selection";
extern fn Rtable_set_selected(table: u32, row: i32) = "goose_raven_raw_Rtable_set_selected";
extern fn Rtable_get_selected(table: u32) -> i32 = "goose_raven_raw_Rtable_get_selected";
extern fn Rtable_scroll_to_row(table: u32, row: i32) = "goose_raven_raw_Rtable_scroll_to_row";
extern fn Rtable_sort(table: u32, column: i32, descending: i32) = "goose_raven_raw_Rtable_sort";
extern fn Rtable_get_sort_column(table: u32) -> i32 = "goose_raven_raw_Rtable_get_sort_column";
extern fn Rtable_is_sort_descending(
    table: u32,
) -> i32 = "goose_raven_raw_Rtable_is_sort_descending";
extern fn Rtable_set_header_visible(
    table:   u32,
    visible: i32,
) = "goose_raven_raw_Rtable_set_header_visible";
extern fn Rtable_set_grid_lines(table: u32, visible: i32) = "goose_raven_raw_Rtable_set_grid_lines";
extern fn Rtable_set_striped(table: u32, striped: i32) = "goose_raven_raw_Rtable_set_striped";
extern fn Rdate_picker_set_date(
    date_picker: u32,
    year:        i32,
    month:       i32,
    day:         i32,
) = "goose_raven_raw_Rdate_picker_set_date";
extern fn Rdate_picker_get_date(
    date_picker: u32,
    year:        i32&,
    month:       i32&,
    day:         i32&,
) = "goose_raven_raw_Rdate_picker_get_date";
extern fn Rdate_picker_set_range(
    date_picker: u32,
    min_year:    i32,
    min_month:   i32,
    min_day:     i32,
    max_year:    i32,
    max_month:   i32,
    max_day:     i32,
) = "goose_raven_raw_Rdate_picker_set_range";
extern fn Rdate_picker_set_first_day_of_week(
    date_picker: u32,
    day:         i32,
) = "goose_raven_raw_Rdate_picker_set_first_day_of_week";
extern fn Rdate_picker_set_format(
    date_picker: u32,
    format:      const u8[:],
) = "goose_raven_raw_Rdate_picker_set_format";
extern fn Rdate_picker_get_text(
    date_picker: u32,
    dst:         u8[:],
) -> i64 = "goose_raven_raw_Rdate_picker_get_text";
extern fn Rdate_picker_set_open(
    date_picker: u32,
    open:        i32,
) = "goose_raven_raw_Rdate_picker_set_open";
extern fn Rdate_picker_is_open(date_picker: u32) -> i32 = "goose_raven_raw_Rdate_picker_is_open";
extern fn Rtime_picker_set_time(
    time_picker: u32,
    hour:        i32,
    minute:      i32,
    second:      i32,
) = "goose_raven_raw_Rtime_picker_set_time";
extern fn Rtime_picker_get_time(
    time_picker: u32,
    hour:        i32&,
    minute:      i32&,
    second:      i32&,
) = "goose_raven_raw_Rtime_picker_get_time";
extern fn Rtime_picker_set_seconds_visible(
    time_picker: u32,
    visible:     i32,
) = "goose_raven_raw_Rtime_picker_set_seconds_visible";
extern fn Rtime_picker_set_minute_step(
    time_picker: u32,
    step:        i32,
) = "goose_raven_raw_Rtime_picker_set_minute_step";
extern fn Rtoast_show(toast: u32, text: const u8[:], seconds: f64) = "goose_raven_raw_Rtoast_show";
extern fn Rtoast_show_kind(
    toast:   u32,
    text:    const u8[:],
    kind:    i32,
    seconds: f64,
) = "goose_raven_raw_Rtoast_show_kind";
extern fn Rtoast_hide(toast: u32) = "goose_raven_raw_Rtoast_hide";
extern fn Rtoast_clear(toast: u32) = "goose_raven_raw_Rtoast_clear";
extern fn Rtoast_is_shown(toast: u32) -> i32 = "goose_raven_raw_Rtoast_is_shown";
extern fn Rtoast_get_count(toast: u32) -> i32 = "goose_raven_raw_Rtoast_get_count";
extern fn Rtoast_get_text(toast: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rtoast_get_text";
extern fn Rtoast_set_queue(toast: u32, queue: i32) = "goose_raven_raw_Rtoast_set_queue";
extern fn Rtoast_get_queue(toast: u32) -> i32 = "goose_raven_raw_Rtoast_get_queue";
extern fn Rtoast_set_max_visible(toast: u32, count: i32) = "goose_raven_raw_Rtoast_set_max_visible";
extern fn Rtoast_set_kind(toast: u32, kind: i32) = "goose_raven_raw_Rtoast_set_kind";
extern fn Rtoast_set_action_text(
    toast: u32,
    text:  const u8[:],
) = "goose_raven_raw_Rtoast_set_action_text";
extern fn Rbreadcrumb_set_items(
    breadcrumb: u32,
    items:      const u8[:],
) = "goose_raven_raw_Rbreadcrumb_set_items";
extern fn Rbreadcrumb_add_item(
    breadcrumb: u32,
    text:       const u8[:],
) -> i32 = "goose_raven_raw_Rbreadcrumb_add_item";
extern fn Rbreadcrumb_truncate(
    breadcrumb: u32,
    count:      i32,
) = "goose_raven_raw_Rbreadcrumb_truncate";
extern fn Rbreadcrumb_get_item_count(
    breadcrumb: u32,
) -> i32 = "goose_raven_raw_Rbreadcrumb_get_item_count";
extern fn Rbreadcrumb_get_item_text(
    breadcrumb: u32,
    index:      i32,
    dst:        u8[:],
) -> i64 = "goose_raven_raw_Rbreadcrumb_get_item_text";
extern fn Rrating_set_value(rating: u32, value: f32) = "goose_raven_raw_Rrating_set_value";
extern fn Rrating_get_value(rating: u32) -> f32 = "goose_raven_raw_Rrating_get_value";
extern fn Rrating_set_max(rating: u32, max: i32) = "goose_raven_raw_Rrating_set_max";
extern fn Rrating_get_max(rating: u32) -> i32 = "goose_raven_raw_Rrating_get_max";
extern fn Rrating_set_allow_half(
    rating: u32,
    allow:  i32,
) = "goose_raven_raw_Rrating_set_allow_half";
extern fn Rrating_set_read_only(
    rating:    u32,
    read_only: i32,
) = "goose_raven_raw_Rrating_set_read_only";
extern fn Rrating_set_star_size(rating: u32, size: f32) = "goose_raven_raw_Rrating_set_star_size";
extern fn Rpagination_set_page_count(
    pagination: u32,
    count:      i32,
) = "goose_raven_raw_Rpagination_set_page_count";
extern fn Rpagination_get_page_count(
    pagination: u32,
) -> i32 = "goose_raven_raw_Rpagination_get_page_count";
extern fn Rpagination_set_page(pagination: u32, page: i32) = "goose_raven_raw_Rpagination_set_page";
extern fn Rpagination_get_page(pagination: u32) -> i32 = "goose_raven_raw_Rpagination_get_page";
extern fn Rpagination_set_siblings(
    pagination: u32,
    siblings:   i32,
) = "goose_raven_raw_Rpagination_set_siblings";
extern fn Rplot_set_title(plot: u32, title: const u8[:]) = "goose_raven_raw_Rplot_set_title";
extern fn Rplot_get_title(plot: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rplot_get_title";
extern fn Rplot_add_series(
    plot: u32,
    name: const u8[:],
) -> i32 = "goose_raven_raw_Rplot_add_series";
extern fn Rplot_remove_series(plot: u32, series: i32) = "goose_raven_raw_Rplot_remove_series";
extern fn Rplot_clear(plot: u32) = "goose_raven_raw_Rplot_clear";
extern fn Rplot_get_series_count(plot: u32) -> i32 = "goose_raven_raw_Rplot_get_series_count";
extern fn Rplot_set_series_name(
    plot:   u32,
    series: i32,
    name:   const u8[:],
) = "goose_raven_raw_Rplot_set_series_name";
extern fn Rplot_get_series_name(
    plot:   u32,
    series: i32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rplot_get_series_name";
extern fn Rplot_set_series_data(
    plot:   u32,
    series: i32,
    x:      const f64[:],
    y:      const f64[:],
    count:  i32,
) = "goose_raven_raw_Rplot_set_series_data";
extern fn Rplot_append_series_data(
    plot:   u32,
    series: i32,
    x:      const f64[:],
    y:      const f64[:],
    count:  i32,
) = "goose_raven_raw_Rplot_append_series_data";
extern fn Rplot_add_point(
    plot:   u32,
    series: i32,
    x:      f64,
    y:      f64,
) = "goose_raven_raw_Rplot_add_point";
extern fn Rplot_clear_series_data(
    plot:   u32,
    series: i32,
) = "goose_raven_raw_Rplot_clear_series_data";
extern fn Rplot_get_point_count(
    plot:   u32,
    series: i32,
) -> i32 = "goose_raven_raw_Rplot_get_point_count";
extern fn Rplot_get_point(
    plot:   u32,
    series: i32,
    index:  i32,
    x:      f64&,
    y:      f64&,
) -> i32 = "goose_raven_raw_Rplot_get_point";
extern fn Rplot_set_series_max_points(
    plot:   u32,
    series: i32,
    max:    i32,
) = "goose_raven_raw_Rplot_set_series_max_points";
extern fn Rplot_set_series_color(
    plot:   u32,
    series: i32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rplot_set_series_color";
extern fn Rplot_set_series_line(
    plot:   u32,
    series: i32,
    line:   i32,
    width:  f32,
) = "goose_raven_raw_Rplot_set_series_line";
extern fn Rplot_set_series_marker(
    plot:   u32,
    series: i32,
    marker: i32,
    size:   f32,
) = "goose_raven_raw_Rplot_set_series_marker";
extern fn Rplot_set_series_marker_filled(
    plot:   u32,
    series: i32,
    filled: i32,
) = "goose_raven_raw_Rplot_set_series_marker_filled";
extern fn Rplot_set_series_step(
    plot:   u32,
    series: i32,
    step:   i32,
) = "goose_raven_raw_Rplot_set_series_step";
extern fn Rplot_set_series_fill(
    plot:    u32,
    series:  i32,
    opacity: f32,
) = "goose_raven_raw_Rplot_set_series_fill";
extern fn Rplot_set_series_axes(
    plot:   u32,
    series: i32,
    x_axis: i32,
    y_axis: i32,
) = "goose_raven_raw_Rplot_set_series_axes";
extern fn Rplot_set_series_visible(
    plot:    u32,
    series:  i32,
    visible: i32,
) = "goose_raven_raw_Rplot_set_series_visible";
extern fn Rplot_is_series_visible(
    plot:   u32,
    series: i32,
) -> i32 = "goose_raven_raw_Rplot_is_series_visible";
extern fn Rplot_set_axis_label(
    plot:  u32,
    axis:  i32,
    label: const u8[:],
) = "goose_raven_raw_Rplot_set_axis_label";
extern fn Rplot_get_axis_label(
    plot: u32,
    axis: i32,
    dst:  u8[:],
) -> i64 = "goose_raven_raw_Rplot_get_axis_label";
extern fn Rplot_set_axis_scale(
    plot:  u32,
    axis:  i32,
    scale: i32,
) = "goose_raven_raw_Rplot_set_axis_scale";
extern fn Rplot_get_axis_scale(
    plot: u32,
    axis: i32,
) -> i32 = "goose_raven_raw_Rplot_get_axis_scale";
extern fn Rplot_set_axis_linear_threshold(
    plot:      u32,
    axis:      i32,
    threshold: f64,
) = "goose_raven_raw_Rplot_set_axis_linear_threshold";
extern fn Rplot_set_axis_range(
    plot: u32,
    axis: i32,
    min:  f64,
    max:  f64,
) = "goose_raven_raw_Rplot_set_axis_range";
extern fn Rplot_get_axis_range(
    plot: u32,
    axis: i32,
    min:  f64&,
    max:  f64&,
) = "goose_raven_raw_Rplot_get_axis_range";
extern fn Rplot_set_axis_auto_fit(
    plot:     u32,
    axis:     i32,
    auto_fit: i32,
) = "goose_raven_raw_Rplot_set_axis_auto_fit";
extern fn Rplot_is_axis_auto_fit(
    plot: u32,
    axis: i32,
) -> i32 = "goose_raven_raw_Rplot_is_axis_auto_fit";
extern fn Rplot_set_axis_format(
    plot:   u32,
    axis:   i32,
    format: const u8[:],
) = "goose_raven_raw_Rplot_set_axis_format";
extern fn Rplot_set_axis_visible(
    plot:    u32,
    axis:    i32,
    visible: i32,
) = "goose_raven_raw_Rplot_set_axis_visible";
extern fn Rplot_set_axis_grid(
    plot: u32,
    axis: i32,
    grid: i32,
) = "goose_raven_raw_Rplot_set_axis_grid";
extern fn Rplot_set_axis_inverted(
    plot:     u32,
    axis:     i32,
    inverted: i32,
) = "goose_raven_raw_Rplot_set_axis_inverted";
extern fn Rplot_set_axis_locked(
    plot:   u32,
    axis:   i32,
    locked: i32,
) = "goose_raven_raw_Rplot_set_axis_locked";
extern fn Rplot_fit(plot: u32) = "goose_raven_raw_Rplot_fit";
extern fn Rplot_set_legend(plot: u32, legend: i32) = "goose_raven_raw_Rplot_set_legend";
extern fn Rplot_set_crosshair(plot: u32, crosshair: i32) = "goose_raven_raw_Rplot_set_crosshair";
extern fn Rplot_set_mouse_text(plot: u32, shown: i32) = "goose_raven_raw_Rplot_set_mouse_text";
extern fn Rplot_set_tooltips(plot: u32, shown: i32) = "goose_raven_raw_Rplot_set_tooltips";
extern fn Rplot_get_mouse_position(
    plot: u32,
    x:    f64&,
    y:    f64&,
) -> i32 = "goose_raven_raw_Rplot_get_mouse_position";
extern fn Rplot_data_to_point(
    plot:    u32,
    x:       f64,
    y:       f64,
    point_x: f32&,
    point_y: f32&,
) = "goose_raven_raw_Rplot_data_to_point";
extern fn Rplot_point_to_data(
    plot:    u32,
    point_x: f32,
    point_y: f32,
    x:       f64&,
    y:       f64&,
) = "goose_raven_raw_Rplot_point_to_data";
extern fn Rplot_add_drag_line(
    plot:  u32,
    axis:  i32,
    value: f64,
    label: const u8[:],
) -> i32 = "goose_raven_raw_Rplot_add_drag_line";
extern fn Rplot_remove_drag_line(plot: u32, line: i32) = "goose_raven_raw_Rplot_remove_drag_line";
extern fn Rplot_get_drag_line_count(plot: u32) -> i32 = "goose_raven_raw_Rplot_get_drag_line_count";
extern fn Rplot_set_drag_line_value(
    plot:  u32,
    line:  i32,
    value: f64,
) = "goose_raven_raw_Rplot_set_drag_line_value";
extern fn Rplot_get_drag_line_value(
    plot: u32,
    line: i32,
) -> f64 = "goose_raven_raw_Rplot_get_drag_line_value";
extern fn Rplot_set_drag_line_color(
    plot: u32,
    line: i32,
    r:    f32,
    g:    f32,
    b:    f32,
    a:    f32,
) = "goose_raven_raw_Rplot_set_drag_line_color";
extern fn Rchart_create(kind: i32) -> u32 = "goose_raven_raw_Rchart_create";
extern fn Rchart_set_kind(chart: u32, kind: i32) = "goose_raven_raw_Rchart_set_kind";
extern fn Rchart_get_kind(chart: u32) -> i32 = "goose_raven_raw_Rchart_get_kind";
extern fn Rchart_set_title(chart: u32, title: const u8[:]) = "goose_raven_raw_Rchart_set_title";
extern fn Rchart_get_title(chart: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rchart_get_title";
extern fn Rchart_set_format(chart: u32, format: const u8[:]) = "goose_raven_raw_Rchart_set_format";
extern fn Rchart_set_color(
    chart: u32,
    r:     f32,
    g:     f32,
    b:     f32,
    a:     f32,
) = "goose_raven_raw_Rchart_set_color";
extern fn Rchart_set_legend(chart: u32, shown: i32) = "goose_raven_raw_Rchart_set_legend";
extern fn Rchart_clear(chart: u32) = "goose_raven_raw_Rchart_clear";
extern fn Rchart_get_hovered(chart: u32) -> i32 = "goose_raven_raw_Rchart_get_hovered";
extern fn Rchart_add_slice(
    chart: u32,
    label: const u8[:],
    value: f64,
) -> i32 = "goose_raven_raw_Rchart_add_slice";
extern fn Rchart_remove_slice(chart: u32, slice: i32) = "goose_raven_raw_Rchart_remove_slice";
extern fn Rchart_get_slice_count(chart: u32) -> i32 = "goose_raven_raw_Rchart_get_slice_count";
extern fn Rchart_set_slice_value(
    chart: u32,
    slice: i32,
    value: f64,
) = "goose_raven_raw_Rchart_set_slice_value";
extern fn Rchart_get_slice_value(
    chart: u32,
    slice: i32,
) -> f64 = "goose_raven_raw_Rchart_get_slice_value";
extern fn Rchart_set_slice_label(
    chart: u32,
    slice: i32,
    label: const u8[:],
) = "goose_raven_raw_Rchart_set_slice_label";
extern fn Rchart_get_slice_label(
    chart: u32,
    slice: i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rchart_get_slice_label";
extern fn Rchart_set_slice_color(
    chart: u32,
    slice: i32,
    r:     f32,
    g:     f32,
    b:     f32,
    a:     f32,
) = "goose_raven_raw_Rchart_set_slice_color";
extern fn Rchart_get_total(chart: u32) -> f64 = "goose_raven_raw_Rchart_get_total";
extern fn Rchart_set_selected(chart: u32, slice: i32) = "goose_raven_raw_Rchart_set_selected";
extern fn Rchart_get_selected(chart: u32) -> i32 = "goose_raven_raw_Rchart_get_selected";
extern fn Rchart_set_hole(chart: u32, ratio: f32) = "goose_raven_raw_Rchart_set_hole";
extern fn Rchart_set_center_text(
    chart:   u32,
    text:    const u8[:],
    caption: const u8[:],
) = "goose_raven_raw_Rchart_set_center_text";
extern fn Rchart_set_range(chart: u32, min: f64, max: f64) = "goose_raven_raw_Rchart_set_range";
extern fn Rchart_get_range(chart: u32, min: f64&, max: f64&) = "goose_raven_raw_Rchart_get_range";
extern fn Rchart_set_value(chart: u32, value: f64) = "goose_raven_raw_Rchart_set_value";
extern fn Rchart_get_value(chart: u32) -> f64 = "goose_raven_raw_Rchart_get_value";
extern fn Rchart_add_band(
    chart: u32,
    from_: f64,
    to:    f64,
    r:     f32,
    g:     f32,
    b:     f32,
    a:     f32,
) -> i32 = "goose_raven_raw_Rchart_add_band";
extern fn Rchart_clear_bands(chart: u32) = "goose_raven_raw_Rchart_clear_bands";
extern fn Rchart_get_band_count(chart: u32) -> i32 = "goose_raven_raw_Rchart_get_band_count";
extern fn Rchart_set_grid(
    chart:   u32,
    rows:    i32,
    columns: i32,
    values:  const f32[:],
) = "goose_raven_raw_Rchart_set_grid";
extern fn Rchart_get_row_count(chart: u32) -> i32 = "goose_raven_raw_Rchart_get_row_count";
extern fn Rchart_get_column_count(chart: u32) -> i32 = "goose_raven_raw_Rchart_get_column_count";
extern fn Rchart_set_cell(
    chart:  u32,
    row:    i32,
    column: i32,
    value:  f32,
) = "goose_raven_raw_Rchart_set_cell";
extern fn Rchart_get_cell(
    chart:  u32,
    row:    i32,
    column: i32,
) -> f32 = "goose_raven_raw_Rchart_get_cell";
extern fn Rchart_set_row_labels(
    chart:  u32,
    labels: const u8[:],
) = "goose_raven_raw_Rchart_set_row_labels";
extern fn Rchart_set_column_labels(
    chart:  u32,
    labels: const u8[:],
) = "goose_raven_raw_Rchart_set_column_labels";
extern fn Rchart_get_row_label(
    chart: u32,
    row:   i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rchart_get_row_label";
extern fn Rchart_get_column_label(
    chart:  u32,
    column: i32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rchart_get_column_label";
extern fn Rchart_set_color_scale(
    chart:  u32,
    low_r:  f32,
    low_g:  f32,
    low_b:  f32,
    low_a:  f32,
    high_r: f32,
    high_g: f32,
    high_b: f32,
    high_a: f32,
) = "goose_raven_raw_Rchart_set_color_scale";
extern fn Rchart_set_values(
    chart:  u32,
    values: const f32[:],
    count:  i32,
) = "goose_raven_raw_Rchart_set_values";
extern fn Rchart_push_value(
    chart:     u32,
    value:     f32,
    max_count: i32,
) = "goose_raven_raw_Rchart_push_value";
extern fn Rchart_get_value_count(chart: u32) -> i32 = "goose_raven_raw_Rchart_get_value_count";
extern fn Rchart_get_value_at(
    chart: u32,
    index: i32,
) -> f32 = "goose_raven_raw_Rchart_get_value_at";
extern fn Rchart_set_fill(chart: u32, fill: i32) = "goose_raven_raw_Rchart_set_fill";
extern fn Rchart_set_marker(chart: u32, shown: i32) = "goose_raven_raw_Rchart_set_marker";
extern fn Rpdf_is_available() -> i32 = "goose_raven_raw_Rpdf_is_available";
extern fn Rpdf_view_load_file(
    view:     u32,
    path:     const u8[:],
    password: const u8[:],
) -> i32 = "goose_raven_raw_Rpdf_view_load_file";
extern fn Rpdf_view_load_memory(
    view:     u32,
    data:     const u8[:],
    password: const u8[:],
) -> i32 = "goose_raven_raw_Rpdf_view_load_memory";
extern fn Rpdf_view_close(view: u32) = "goose_raven_raw_Rpdf_view_close";
extern fn Rpdf_view_get_status(view: u32) -> i32 = "goose_raven_raw_Rpdf_view_get_status";
extern fn Rpdf_view_get_page_count(view: u32) -> i32 = "goose_raven_raw_Rpdf_view_get_page_count";
extern fn Rpdf_view_get_page_size(
    view:   u32,
    page:   i32,
    width:  f32&,
    height: f32&,
) = "goose_raven_raw_Rpdf_view_get_page_size";
extern fn Rpdf_view_set_page(view: u32, page: i32) = "goose_raven_raw_Rpdf_view_set_page";
extern fn Rpdf_view_get_page(view: u32) -> i32 = "goose_raven_raw_Rpdf_view_get_page";
extern fn Rpdf_view_set_zoom(view: u32, zoom: f32) = "goose_raven_raw_Rpdf_view_set_zoom";
extern fn Rpdf_view_get_zoom(view: u32) -> f32 = "goose_raven_raw_Rpdf_view_get_zoom";
extern fn Rpdf_view_set_fit(view: u32, fit: i32) = "goose_raven_raw_Rpdf_view_set_fit";
extern fn Rpdf_view_get_fit(view: u32) -> i32 = "goose_raven_raw_Rpdf_view_get_fit";
extern fn Rpdf_view_get_title(view: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rpdf_view_get_title";
extern fn Rpdf_view_get_page_text(
    view: u32,
    page: i32,
    dst:  u8[:],
) -> i64 = "goose_raven_raw_Rpdf_view_get_page_text";
extern fn Rcarousel_create() -> u32 = "goose_raven_raw_Rcarousel_create";
extern fn Rcarousel_set_page(
    carousel: u32,
    page:     i32,
    animated: i32,
) = "goose_raven_raw_Rcarousel_set_page";
extern fn Rcarousel_get_page(carousel: u32) -> i32 = "goose_raven_raw_Rcarousel_get_page";
extern fn Rcarousel_get_page_count(
    carousel: u32,
) -> i32 = "goose_raven_raw_Rcarousel_get_page_count";
extern fn Rcarousel_next(carousel: u32) = "goose_raven_raw_Rcarousel_next";
extern fn Rcarousel_prev(carousel: u32) = "goose_raven_raw_Rcarousel_prev";
extern fn Rcarousel_set_loop(carousel: u32, loop_: i32) = "goose_raven_raw_Rcarousel_set_loop";
extern fn Rcarousel_get_loop(carousel: u32) -> i32 = "goose_raven_raw_Rcarousel_get_loop";
extern fn Rcarousel_set_autoplay(
    carousel: u32,
    seconds:  f64,
) = "goose_raven_raw_Rcarousel_set_autoplay";
extern fn Rcarousel_get_autoplay(carousel: u32) -> f64 = "goose_raven_raw_Rcarousel_get_autoplay";
extern fn Rcarousel_set_indicators_visible(
    carousel: u32,
    visible:  i32,
) = "goose_raven_raw_Rcarousel_set_indicators_visible";
extern fn Rcarousel_get_indicators_visible(
    carousel: u32,
) -> i32 = "goose_raven_raw_Rcarousel_get_indicators_visible";
extern fn Rcarousel_set_arrows_visible(
    carousel: u32,
    visible:  i32,
) = "goose_raven_raw_Rcarousel_set_arrows_visible";
extern fn Rcarousel_get_arrows_visible(
    carousel: u32,
) -> i32 = "goose_raven_raw_Rcarousel_get_arrows_visible";
extern fn Rcarousel_set_orientation(
    carousel:    u32,
    orientation: i32,
) = "goose_raven_raw_Rcarousel_set_orientation";
extern fn Rcarousel_get_orientation(
    carousel: u32,
) -> i32 = "goose_raven_raw_Rcarousel_get_orientation";
extern fn Rmap_view_create() -> u32 = "goose_raven_raw_Rmap_view_create";
extern fn Rmap_view_set_center(
    map:       u32,
    latitude:  f64,
    longitude: f64,
) = "goose_raven_raw_Rmap_view_set_center";
extern fn Rmap_view_get_center(
    map:       u32,
    latitude:  f64&,
    longitude: f64&,
) = "goose_raven_raw_Rmap_view_get_center";
extern fn Rmap_view_set_zoom(map: u32, zoom: f64) = "goose_raven_raw_Rmap_view_set_zoom";
extern fn Rmap_view_get_zoom(map: u32) -> f64 = "goose_raven_raw_Rmap_view_get_zoom";
extern fn Rmap_view_set_zoom_range(
    map:      u32,
    min_zoom: f64,
    max_zoom: f64,
) = "goose_raven_raw_Rmap_view_set_zoom_range";
extern fn Rmap_view_get_zoom_range(
    map:      u32,
    min_zoom: f64&,
    max_zoom: f64&,
) = "goose_raven_raw_Rmap_view_get_zoom_range";
extern fn Rmap_view_animate_to(
    map:       u32,
    latitude:  f64,
    longitude: f64,
    zoom:      f64,
) = "goose_raven_raw_Rmap_view_animate_to";
extern fn Rmap_view_screen_to_latlon(
    map:       u32,
    x:         f32,
    y:         f32,
    latitude:  f64&,
    longitude: f64&,
) = "goose_raven_raw_Rmap_view_screen_to_latlon";
extern fn Rmap_view_latlon_to_screen(
    map:       u32,
    latitude:  f64,
    longitude: f64,
    x:         f32&,
    y:         f32&,
) = "goose_raven_raw_Rmap_view_latlon_to_screen";
extern fn Rmap_view_set_tile(
    map:    u32,
    z:      i32,
    x:      i32,
    y:      i32,
    rgba:   const u8[:],
    width:  i32,
    height: i32,
) = "goose_raven_raw_Rmap_view_set_tile";
extern fn Rmap_view_set_tile_data(
    map:  u32,
    z:    i32,
    x:    i32,
    y:    i32,
    data: const u8[:],
) = "goose_raven_raw_Rmap_view_set_tile_data";
extern fn Rmap_view_set_tile_failed(
    map: u32,
    z:   i32,
    x:   i32,
    y:   i32,
) = "goose_raven_raw_Rmap_view_set_tile_failed";
extern fn Rmap_view_set_tile_path(
    map:           u32,
    path_template: const u8[:],
) = "goose_raven_raw_Rmap_view_set_tile_path";
extern fn Rmap_view_get_tile_path(
    map: u32,
    dst: u8[:],
) -> i64 = "goose_raven_raw_Rmap_view_get_tile_path";
extern fn Rmap_view_set_tile_size(map: u32, size: i32) = "goose_raven_raw_Rmap_view_set_tile_size";
extern fn Rmap_view_get_tile_size(map: u32) -> i32 = "goose_raven_raw_Rmap_view_get_tile_size";
extern fn Rmap_view_set_cache_size(
    map:   u32,
    bytes: u64,
) = "goose_raven_raw_Rmap_view_set_cache_size";
extern fn Rmap_view_get_cache_usage(map: u32) -> u64 = "goose_raven_raw_Rmap_view_get_cache_usage";
extern fn Rmap_view_clear_tiles(map: u32) = "goose_raven_raw_Rmap_view_clear_tiles";
extern fn Rmap_view_get_tile_state(
    map: u32,
    z:   i32,
    x:   i32,
    y:   i32,
) -> i32 = "goose_raven_raw_Rmap_view_get_tile_state";
extern fn Rmap_view_add_marker(
    map:       u32,
    latitude:  f64,
    longitude: f64,
    label:     const u8[:],
) -> i32 = "goose_raven_raw_Rmap_view_add_marker";
extern fn Rmap_view_remove_marker(
    map:    u32,
    marker: i32,
) = "goose_raven_raw_Rmap_view_remove_marker";
extern fn Rmap_view_clear_markers(map: u32) = "goose_raven_raw_Rmap_view_clear_markers";
extern fn Rmap_view_get_marker_count(
    map: u32,
) -> i32 = "goose_raven_raw_Rmap_view_get_marker_count";
extern fn Rmap_view_set_marker_position(
    map:       u32,
    marker:    i32,
    latitude:  f64,
    longitude: f64,
) = "goose_raven_raw_Rmap_view_set_marker_position";
extern fn Rmap_view_set_marker_label(
    map:    u32,
    marker: i32,
    label:  const u8[:],
) = "goose_raven_raw_Rmap_view_set_marker_label";
extern fn Rmap_view_set_marker_color(
    map:    u32,
    marker: i32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rmap_view_set_marker_color";
extern fn Rmap_view_set_attribution(
    map:  u32,
    text: const u8[:],
) = "goose_raven_raw_Rmap_view_set_attribution";
extern fn Rmap_view_get_attribution(
    map: u32,
    dst: u8[:],
) -> i64 = "goose_raven_raw_Rmap_view_get_attribution";
extern fn Rpdf_document_create() -> u32 = "goose_raven_raw_Rpdf_document_create";
extern fn Rpdf_document_delete(document: u32) = "goose_raven_raw_Rpdf_document_delete";
extern fn Rpdf_document_set_title(
    document: u32,
    title:    const u8[:],
) = "goose_raven_raw_Rpdf_document_set_title";
extern fn Rpdf_document_set_author(
    document: u32,
    author:   const u8[:],
) = "goose_raven_raw_Rpdf_document_set_author";
extern fn Rpdf_document_set_subject(
    document: u32,
    subject:  const u8[:],
) = "goose_raven_raw_Rpdf_document_set_subject";
extern fn Rpdf_document_add_page(
    document: u32,
    width:    f32,
    height:   f32,
) -> i32 = "goose_raven_raw_Rpdf_document_add_page";
extern fn Rpdf_document_get_page_count(
    document: u32,
) -> i32 = "goose_raven_raw_Rpdf_document_get_page_count";
extern fn Rpdf_document_set_fill_color(
    document: u32,
    r:        f32,
    g:        f32,
    b:        f32,
    a:        f32,
) = "goose_raven_raw_Rpdf_document_set_fill_color";
extern fn Rpdf_document_set_stroke_color(
    document: u32,
    r:        f32,
    g:        f32,
    b:        f32,
    a:        f32,
) = "goose_raven_raw_Rpdf_document_set_stroke_color";
extern fn Rpdf_document_set_line_width(
    document: u32,
    width:    f32,
) = "goose_raven_raw_Rpdf_document_set_line_width";
extern fn Rpdf_document_draw_rect(
    document: u32,
    x:        f32,
    y:        f32,
    width:    f32,
    height:   f32,
    radius:   f32,
    paint:    u32,
) = "goose_raven_raw_Rpdf_document_draw_rect";
extern fn Rpdf_document_draw_ellipse(
    document: u32,
    x:        f32,
    y:        f32,
    width:    f32,
    height:   f32,
    paint:    u32,
) = "goose_raven_raw_Rpdf_document_draw_ellipse";
extern fn Rpdf_document_draw_line(
    document: u32,
    x1:       f32,
    y1:       f32,
    x2:       f32,
    y2:       f32,
) = "goose_raven_raw_Rpdf_document_draw_line";
extern fn Rpdf_document_add_font(
    document: u32,
    data:     const u8[:],
) -> i32 = "goose_raven_raw_Rpdf_document_add_font";
extern fn Rpdf_document_add_font_from_file(
    document: u32,
    path:     const u8[:],
) -> i32 = "goose_raven_raw_Rpdf_document_add_font_from_file";
extern fn Rpdf_document_set_font(
    document: u32,
    font:     i32,
    size:     f32,
    style:    u32,
) = "goose_raven_raw_Rpdf_document_set_font";
extern fn Rpdf_document_get_line_height(
    document: u32,
) -> f32 = "goose_raven_raw_Rpdf_document_get_line_height";
extern fn Rpdf_document_measure_text(
    document: u32,
    text:     const u8[:],
) -> f32 = "goose_raven_raw_Rpdf_document_measure_text";
extern fn Rpdf_document_draw_text(
    document: u32,
    x:        f32,
    y:        f32,
    text:     const u8[:],
) -> f32 = "goose_raven_raw_Rpdf_document_draw_text";
extern fn Rpdf_document_draw_paragraph(
    document: u32,
    x:        f32,
    y:        f32,
    width:    f32,
    text:     const u8[:],
    align:    i32,
) -> f32 = "goose_raven_raw_Rpdf_document_draw_paragraph";
extern fn Rpdf_document_draw_image(
    document:      u32,
    x:             f32,
    y:             f32,
    width:         f32,
    height:        f32,
    rgba:          const u8[:],
    pixels_width:  i32,
    pixels_height: i32,
) = "goose_raven_raw_Rpdf_document_draw_image";
extern fn Rpdf_document_draw_window(
    document: u32,
    window:   u32,
    x:        f32,
    y:        f32,
    width:    f32,
    height:   f32,
) -> i32 = "goose_raven_raw_Rpdf_document_draw_window";
extern fn Rpdf_document_save(
    document: u32,
    path:     const u8[:],
) -> i32 = "goose_raven_raw_Rpdf_document_save";
extern fn Rpdf_document_save_memory(
    document: u32,
    size:     u64&,
    dst:      u8[:],
) -> i64 = "goose_raven_raw_Rpdf_document_save_memory";

// ---- raven_text_editor.h ----
extern fn Rtext_editor_create(text: const u8[:]) -> u32 = "goose_raven_raw_Rtext_editor_create";
extern fn Rtext_editor_set_text(
    editor: u32,
    text:   const u8[:],
) = "goose_raven_raw_Rtext_editor_set_text";
extern fn Rtext_editor_get_text(
    editor: u32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rtext_editor_get_text";
extern fn Rtext_editor_get_length(editor: u32) -> i32 = "goose_raven_raw_Rtext_editor_get_length";
extern fn Rtext_editor_get_line_count(
    editor: u32,
) -> i32 = "goose_raven_raw_Rtext_editor_get_line_count";
extern fn Rtext_editor_get_line(
    editor: u32,
    line:   i32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rtext_editor_get_line";
extern fn Rtext_editor_insert_text(
    editor: u32,
    text:   const u8[:],
) = "goose_raven_raw_Rtext_editor_insert_text";
extern fn Rtext_editor_set_cursor(
    editor: u32,
    line:   i32,
    column: i32,
) = "goose_raven_raw_Rtext_editor_set_cursor";
extern fn Rtext_editor_get_cursor(
    editor: u32,
    line:   i32&,
    column: i32&,
) = "goose_raven_raw_Rtext_editor_get_cursor";
extern fn Rtext_editor_select(
    editor:      u32,
    from_line:   i32,
    from_column: i32,
    to_line:     i32,
    to_column:   i32,
) = "goose_raven_raw_Rtext_editor_select";
extern fn Rtext_editor_select_all(editor: u32) = "goose_raven_raw_Rtext_editor_select_all";
extern fn Rtext_editor_get_selection(
    editor:      u32,
    from_line:   i32&,
    from_column: i32&,
    to_line:     i32&,
    to_column:   i32&,
) -> i32 = "goose_raven_raw_Rtext_editor_get_selection";
extern fn Rtext_editor_get_selected_text(
    editor: u32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rtext_editor_get_selected_text";
extern fn Rtext_editor_scroll_to_line(
    editor: u32,
    line:   i32,
) = "goose_raven_raw_Rtext_editor_scroll_to_line";
extern fn Rtext_editor_undo(editor: u32) = "goose_raven_raw_Rtext_editor_undo";
extern fn Rtext_editor_redo(editor: u32) = "goose_raven_raw_Rtext_editor_redo";
extern fn Rtext_editor_can_undo(editor: u32) -> i32 = "goose_raven_raw_Rtext_editor_can_undo";
extern fn Rtext_editor_can_redo(editor: u32) -> i32 = "goose_raven_raw_Rtext_editor_can_redo";
extern fn Rtext_editor_set_read_only(
    editor:    u32,
    read_only: i32,
) = "goose_raven_raw_Rtext_editor_set_read_only";
extern fn Rtext_editor_set_word_wrap(
    editor:  u32,
    enabled: i32,
) = "goose_raven_raw_Rtext_editor_set_word_wrap";
extern fn Rtext_editor_set_line_numbers(
    editor:  u32,
    enabled: i32,
) = "goose_raven_raw_Rtext_editor_set_line_numbers";
extern fn Rtext_editor_set_tab_size(
    editor: u32,
    spaces: i32,
) = "goose_raven_raw_Rtext_editor_set_tab_size";
extern fn Rtext_editor_set_tab_inserts_spaces(
    editor:  u32,
    enabled: i32,
) = "goose_raven_raw_Rtext_editor_set_tab_inserts_spaces";
extern fn Rtext_editor_set_syntax(
    editor: u32,
    syntax: i32,
) = "goose_raven_raw_Rtext_editor_set_syntax";
extern fn Rtext_editor_set_font(
    editor: u32,
    font:   u32,
    size:   f32,
) = "goose_raven_raw_Rtext_editor_set_font";
extern fn Rtext_editor_set_placeholder(
    editor: u32,
    text:   const u8[:],
) = "goose_raven_raw_Rtext_editor_set_placeholder";
extern fn Rtext_editor_set_zoom(editor: u32, zoom: f32) = "goose_raven_raw_Rtext_editor_set_zoom";
extern fn Rtext_editor_get_zoom(editor: u32) -> f32 = "goose_raven_raw_Rtext_editor_get_zoom";
extern fn Rtext_editor_set_zoomable(
    editor:   u32,
    zoomable: i32,
) = "goose_raven_raw_Rtext_editor_set_zoomable";
extern fn Rlanguage_get_count() -> i32 = "goose_raven_raw_Rlanguage_get_count";
extern fn Rlanguage_get_name(index: i32, dst: u8[:]) -> i64 = "goose_raven_raw_Rlanguage_get_name";
extern fn Rlanguage_for_file(
    path: const u8[:],
    dst:  u8[:],
) -> i64 = "goose_raven_raw_Rlanguage_for_file";
extern fn Rtext_editor_set_language(
    editor: u32,
    name:   const u8[:],
) = "goose_raven_raw_Rtext_editor_set_language";
extern fn Rtext_editor_get_language(
    editor: u32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rtext_editor_get_language";
extern fn Rtext_editor_set_markdown(
    editor:  u32,
    enabled: i32,
) = "goose_raven_raw_Rtext_editor_set_markdown";
extern fn Rtext_editor_get_markdown(
    editor: u32,
) -> i32 = "goose_raven_raw_Rtext_editor_get_markdown";
extern fn Rtext_editor_get_token(
    editor: u32,
    line:   i32,
    column: i32,
) -> i32 = "goose_raven_raw_Rtext_editor_get_token";
extern fn Rtext_editor_set_completion(
    editor:  u32,
    enabled: i32,
) = "goose_raven_raw_Rtext_editor_set_completion";
extern fn Rtext_editor_show_completions(
    editor: u32,
) = "goose_raven_raw_Rtext_editor_show_completions";
extern fn Rtext_editor_is_completing(
    editor: u32,
) -> i32 = "goose_raven_raw_Rtext_editor_is_completing";
extern fn Rtext_editor_add_completion(
    editor: u32,
    text:   const u8[:],
    detail: const u8[:],
) = "goose_raven_raw_Rtext_editor_add_completion";
extern fn Rtext_editor_add_completion_insert(
    editor: u32,
    text:   const u8[:],
    detail: const u8[:],
    insert: const u8[:],
) = "goose_raven_raw_Rtext_editor_add_completion_insert";
extern fn Rtext_editor_set_completion_words(
    editor:  u32,
    enabled: i32,
) = "goose_raven_raw_Rtext_editor_set_completion_words";
extern fn Rtext_editor_set_auto_pairs(
    editor:  u32,
    enabled: i32,
) = "goose_raven_raw_Rtext_editor_set_auto_pairs";
extern fn Rtext_editor_add_marker(
    editor:      u32,
    line:        i32,
    from_column: i32,
    to_column:   i32,
    kind:        i32,
    message:     const u8[:],
) = "goose_raven_raw_Rtext_editor_add_marker";
extern fn Rtext_editor_clear_markers(editor: u32) = "goose_raven_raw_Rtext_editor_clear_markers";
extern fn Rtext_editor_get_marker_count(
    editor: u32,
) -> i32 = "goose_raven_raw_Rtext_editor_get_marker_count";
extern fn Rtheme_set_token_color(
    token: i32,
    r:     f32,
    g:     f32,
    b:     f32,
    a:     f32,
) = "goose_raven_raw_Rtheme_set_token_color";
extern fn Rtheme_get_token_color(
    token: i32,
    r:     f32&,
    g:     f32&,
    b:     f32&,
    a:     f32&,
) = "goose_raven_raw_Rtheme_get_token_color";
extern fn Rtheme_clear_token_colors() = "goose_raven_raw_Rtheme_clear_token_colors";

// ---- raven_shell.h ----
extern fn Rheader_bar_create(title: const u8[:]) -> u32 = "goose_raven_raw_Rheader_bar_create";
extern fn Rheader_bar_set_title(
    bar:   u32,
    title: const u8[:],
) = "goose_raven_raw_Rheader_bar_set_title";
extern fn Rheader_bar_set_buttons(
    bar:     u32,
    buttons: u32,
) = "goose_raven_raw_Rheader_bar_set_buttons";
extern fn Rheader_bar_set_button_side(
    bar:  u32,
    side: i32,
) = "goose_raven_raw_Rheader_bar_set_button_side";
extern fn Rheader_bar_set_title_align(
    bar:   u32,
    align: i32,
) = "goose_raven_raw_Rheader_bar_set_title_align";
extern fn Rheader_bar_set_title_notch(
    bar:   u32,
    notch: i32,
) = "goose_raven_raw_Rheader_bar_set_title_notch";
extern fn Rheader_bar_set_background(
    bar:     u32,
    enabled: i32,
) = "goose_raven_raw_Rheader_bar_set_background";
extern fn Rdock_area_create() -> u32 = "goose_raven_raw_Rdock_area_create";
extern fn Rdock_area_add_panel(
    area:     u32,
    panel:    u32,
    title:    const u8[:],
    side:     i32,
    relative: u32,
    size:     f32,
) = "goose_raven_raw_Rdock_area_add_panel";
extern fn Rdock_area_move_panel(
    area:     u32,
    panel:    u32,
    side:     i32,
    relative: u32,
    size:     f32,
) = "goose_raven_raw_Rdock_area_move_panel";
extern fn Rdock_area_close_panel(area: u32, panel: u32) = "goose_raven_raw_Rdock_area_close_panel";
extern fn Rdock_area_set_panel_title(
    area:  u32,
    panel: u32,
    title: const u8[:],
) = "goose_raven_raw_Rdock_area_set_panel_title";
extern fn Rdock_area_set_panel_icon(
    area:    u32,
    panel:   u32,
    texture: u32,
    u0:      f32,
    v0:      f32,
    u1:      f32,
    v1:      f32,
    tint:    i32,
) = "goose_raven_raw_Rdock_area_set_panel_icon";
extern fn Rdock_area_set_panel_closable(
    area:     u32,
    panel:    u32,
    closable: i32,
) = "goose_raven_raw_Rdock_area_set_panel_closable";
extern fn Rdock_area_hide_panel(area: u32, panel: u32) = "goose_raven_raw_Rdock_area_hide_panel";
extern fn Rdock_area_open_panel(area: u32, panel: u32) = "goose_raven_raw_Rdock_area_open_panel";
extern fn Rdock_area_is_panel_open(
    area:  u32,
    panel: u32,
) -> i32 = "goose_raven_raw_Rdock_area_is_panel_open";
extern fn Rdock_area_set_close_hides(
    area:  u32,
    hides: i32,
) = "goose_raven_raw_Rdock_area_set_close_hides";
extern fn Rdock_area_show_panel(area: u32, panel: u32) = "goose_raven_raw_Rdock_area_show_panel";
extern fn Rdock_area_is_panel_shown(
    area:  u32,
    panel: u32,
) -> i32 = "goose_raven_raw_Rdock_area_is_panel_shown";
extern fn Rdock_area_set_movable(
    area:    u32,
    movable: i32,
) = "goose_raven_raw_Rdock_area_set_movable";
extern fn Rdock_area_save_layout(
    area: u32,
    dst:  u8[:],
) -> i64 = "goose_raven_raw_Rdock_area_save_layout";
extern fn Rdock_area_load_layout(
    area:   u32,
    layout: const u8[:],
) -> i32 = "goose_raven_raw_Rdock_area_load_layout";
extern fn Rdock_area_set_tearable(
    area:     u32,
    tearable: i32,
) = "goose_raven_raw_Rdock_area_set_tearable";
extern fn Rdock_area_is_tearable(area: u32) -> i32 = "goose_raven_raw_Rdock_area_is_tearable";
extern fn Rdock_area_set_float_mode(
    area: u32,
    mode: i32,
) = "goose_raven_raw_Rdock_area_set_float_mode";
extern fn Rdock_area_float_panel(
    area:  u32,
    panel: u32,
    x:     i32,
    y:     i32,
) -> u32 = "goose_raven_raw_Rdock_area_float_panel";
extern fn Rdock_area_dock_panel(area: u32, panel: u32) = "goose_raven_raw_Rdock_area_dock_panel";
extern fn Rdock_area_get_panel_window(
    area:  u32,
    panel: u32,
) -> u32 = "goose_raven_raw_Rdock_area_get_panel_window";
extern fn Risland_create() -> u32 = "goose_raven_raw_Risland_create";
extern fn Risland_set_expanded(island: u32, expanded: i32) = "goose_raven_raw_Risland_set_expanded";
extern fn Risland_is_expanded(island: u32) -> i32 = "goose_raven_raw_Risland_is_expanded";
extern fn Risland_expand_for(island: u32, seconds: f64) = "goose_raven_raw_Risland_expand_for";
extern fn Risland_set_expand_on_hover(
    island:  u32,
    enabled: i32,
) = "goose_raven_raw_Risland_set_expand_on_hover";
extern fn Risland_set_expand_on_click(
    island:  u32,
    enabled: i32,
) = "goose_raven_raw_Risland_set_expand_on_click";
extern fn Risland_set_attached(island: u32, attached: i32) = "goose_raven_raw_Risland_set_attached";
extern fn Risland_set_notch(island: u32, enabled: i32) = "goose_raven_raw_Risland_set_notch";
extern fn Risland_get_notch(island: u32) -> i32 = "goose_raven_raw_Risland_get_notch";
extern fn Risland_is_in_notch(island: u32) -> i32 = "goose_raven_raw_Risland_is_in_notch";
extern fn Rwindow_set_island(window: u32, widget: u32) = "goose_raven_raw_Rwindow_set_island";
extern fn Rwindow_get_island(window: u32) -> u32 = "goose_raven_raw_Rwindow_get_island";
extern fn Rwindow_set_taskbar_progress(
    window: u32,
    state:  i32,
    value:  f32,
) -> i32 = "goose_raven_raw_Rwindow_set_taskbar_progress";
extern fn Rwindow_request_attention(
    window:   u32,
    critical: i32,
) -> i32 = "goose_raven_raw_Rwindow_request_attention";
extern fn Rtaskbar_set_badge(text: const u8[:]) -> i32 = "goose_raven_raw_Rtaskbar_set_badge";
extern fn Rtaskbar_set_menu(menu: u32) -> i32 = "goose_raven_raw_Rtaskbar_set_menu";
extern fn Rtray_is_supported() -> i32 = "goose_raven_raw_Rtray_is_supported";
extern fn Rtray_create() -> u32 = "goose_raven_raw_Rtray_create";
extern fn Rtray_destroy(tray: u32) = "goose_raven_raw_Rtray_destroy";
extern fn Rtray_is_valid(tray: u32) -> i32 = "goose_raven_raw_Rtray_is_valid";
extern fn Rtray_set_icon(
    tray:   u32,
    rgba:   const u8[:],
    width:  i32,
    height: i32,
) = "goose_raven_raw_Rtray_set_icon";
extern fn Rtray_set_tooltip(tray: u32, text: const u8[:]) = "goose_raven_raw_Rtray_set_tooltip";
extern fn Rtray_set_menu(tray: u32, menu: u32) = "goose_raven_raw_Rtray_set_menu";
extern fn Rtray_set_title(tray: u32, text: const u8[:]) = "goose_raven_raw_Rtray_set_title";
extern fn Rtray_get_rect(
    tray:   u32,
    x:      i32&,
    y:      i32&,
    width:  i32&,
    height: i32&,
) -> i32 = "goose_raven_raw_Rtray_get_rect";

// ---- raven_tools.h ----
extern fn Rcolor_picker_create() -> u32 = "goose_raven_raw_Rcolor_picker_create";
extern fn Rcolor_picker_set_color(
    picker: u32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rcolor_picker_set_color";
extern fn Rcolor_picker_get_color(
    picker: u32,
    r:      f32&,
    g:      f32&,
    b:      f32&,
    a:      f32&,
) = "goose_raven_raw_Rcolor_picker_get_color";
extern fn Rcolor_picker_set_hsv(
    picker:     u32,
    hue:        f32,
    saturation: f32,
    value:      f32,
) = "goose_raven_raw_Rcolor_picker_set_hsv";
extern fn Rcolor_picker_get_hsv(
    picker:     u32,
    hue:        f32&,
    saturation: f32&,
    value:      f32&,
) = "goose_raven_raw_Rcolor_picker_get_hsv";
extern fn Rcolor_picker_set_hex(
    picker: u32,
    text:   const u8[:],
) -> i32 = "goose_raven_raw_Rcolor_picker_set_hex";
extern fn Rcolor_picker_get_hex(
    picker: u32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rcolor_picker_get_hex";
extern fn Rcolor_picker_set_alpha_enabled(
    picker:  u32,
    enabled: i32,
) = "goose_raven_raw_Rcolor_picker_set_alpha_enabled";
extern fn Rcolor_picker_set_previous_color(
    picker: u32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rcolor_picker_set_previous_color";
extern fn Rcolor_picker_add_swatch(
    picker: u32,
    r:      f32,
    g:      f32,
    b:      f32,
    a:      f32,
) = "goose_raven_raw_Rcolor_picker_add_swatch";
extern fn Rcolor_picker_clear_swatches(
    picker: u32,
) = "goose_raven_raw_Rcolor_picker_clear_swatches";
extern fn Rcolor_picker_get_swatch_count(
    picker: u32,
) -> i32 = "goose_raven_raw_Rcolor_picker_get_swatch_count";
extern fn Rcolor_picker_set_popup(
    picker: u32,
    popup:  i32,
) = "goose_raven_raw_Rcolor_picker_set_popup";
extern fn Rcolor_picker_set_compact(
    picker:  u32,
    compact: i32,
) = "goose_raven_raw_Rcolor_picker_set_compact";
extern fn Rcolor_rgb_to_hsv(
    r:          f32,
    g:          f32,
    b:          f32,
    hue:        f32&,
    saturation: f32&,
    value:      f32&,
) = "goose_raven_raw_Rcolor_rgb_to_hsv";
extern fn Rcolor_hsv_to_rgb(
    hue:        f32,
    saturation: f32,
    value:      f32,
    r:          f32&,
    g:          f32&,
    b:          f32&,
) = "goose_raven_raw_Rcolor_hsv_to_rgb";
extern fn Rtimeline_create() -> u32 = "goose_raven_raw_Rtimeline_create";
extern fn Rtimeline_set_duration(
    timeline: u32,
    seconds:  f64,
) = "goose_raven_raw_Rtimeline_set_duration";
extern fn Rtimeline_get_duration(timeline: u32) -> f64 = "goose_raven_raw_Rtimeline_get_duration";
extern fn Rtimeline_set_time(timeline: u32, seconds: f64) = "goose_raven_raw_Rtimeline_set_time";
extern fn Rtimeline_get_time(timeline: u32) -> f64 = "goose_raven_raw_Rtimeline_get_time";
extern fn Rtimeline_set_frame_rate(
    timeline:          u32,
    frames_per_second: f64,
) = "goose_raven_raw_Rtimeline_set_frame_rate";
extern fn Rtimeline_get_frame_rate(
    timeline: u32,
) -> f64 = "goose_raven_raw_Rtimeline_get_frame_rate";
extern fn Rtimeline_set_snapping(
    timeline: u32,
    enabled:  i32,
) = "goose_raven_raw_Rtimeline_set_snapping";
extern fn Rtimeline_set_view(
    timeline: u32,
    start:    f64,
    end:      f64,
) = "goose_raven_raw_Rtimeline_set_view";
extern fn Rtimeline_get_view(
    timeline: u32,
    start:    f64&,
    end:      f64&,
) = "goose_raven_raw_Rtimeline_get_view";
extern fn Rtimeline_set_playing(
    timeline: u32,
    playing:  i32,
) = "goose_raven_raw_Rtimeline_set_playing";
extern fn Rtimeline_is_playing(timeline: u32) -> i32 = "goose_raven_raw_Rtimeline_is_playing";
extern fn Rtimeline_set_loop(timeline: u32, loop_: i32) = "goose_raven_raw_Rtimeline_set_loop";
extern fn Rtimeline_set_header_width(
    timeline: u32,
    width:    f32,
) = "goose_raven_raw_Rtimeline_set_header_width";
extern fn Rtimeline_get_header_width(
    timeline: u32,
) -> f32 = "goose_raven_raw_Rtimeline_get_header_width";
extern fn Rtimeline_set_ruler_height(
    timeline: u32,
    height:   f32,
) = "goose_raven_raw_Rtimeline_set_ruler_height";
extern fn Rtimeline_get_ruler_height(
    timeline: u32,
) -> f32 = "goose_raven_raw_Rtimeline_get_ruler_height";
extern fn Rtimeline_set_default_track_height(
    timeline: u32,
    height:   f32,
) = "goose_raven_raw_Rtimeline_set_default_track_height";
extern fn Rtimeline_get_default_track_height(
    timeline: u32,
) -> f32 = "goose_raven_raw_Rtimeline_get_default_track_height";
extern fn Rtimeline_add_track(
    timeline: u32,
    name:     const u8[:],
) -> i32 = "goose_raven_raw_Rtimeline_add_track";
extern fn Rtimeline_remove_track(
    timeline: u32,
    track:    i32,
) = "goose_raven_raw_Rtimeline_remove_track";
extern fn Rtimeline_get_track_count(
    timeline: u32,
) -> i32 = "goose_raven_raw_Rtimeline_get_track_count";
extern fn Rtimeline_get_track(
    timeline: u32,
    index:    i32,
) -> i32 = "goose_raven_raw_Rtimeline_get_track";
extern fn Rtimeline_set_track_name(
    timeline: u32,
    track:    i32,
    name:     const u8[:],
) = "goose_raven_raw_Rtimeline_set_track_name";
extern fn Rtimeline_get_track_name(
    timeline: u32,
    track:    i32,
    dst:      u8[:],
) -> i64 = "goose_raven_raw_Rtimeline_get_track_name";
extern fn Rtimeline_set_track_color(
    timeline: u32,
    track:    i32,
    r:        f32,
    g:        f32,
    b:        f32,
) = "goose_raven_raw_Rtimeline_set_track_color";
extern fn Rtimeline_set_track_height(
    timeline: u32,
    track:    i32,
    height:   f32,
) = "goose_raven_raw_Rtimeline_set_track_height";
extern fn Rtimeline_set_track_locked(
    timeline: u32,
    track:    i32,
    locked:   i32,
) = "goose_raven_raw_Rtimeline_set_track_locked";
extern fn Rtimeline_set_track_muted(
    timeline: u32,
    track:    i32,
    muted:    i32,
) = "goose_raven_raw_Rtimeline_set_track_muted";
extern fn Rtimeline_set_track_style(
    timeline: u32,
    track:    i32,
    property: const u8[:],
    value:    const u8[:],
) -> i32 = "goose_raven_raw_Rtimeline_set_track_style";
extern fn Rtimeline_is_track_muted(
    timeline: u32,
    track:    i32,
) -> i32 = "goose_raven_raw_Rtimeline_is_track_muted";
extern fn Rtimeline_add_clip(
    timeline: u32,
    track:    i32,
    start:    f64,
    length:   f64,
    label:    const u8[:],
) -> i32 = "goose_raven_raw_Rtimeline_add_clip";
extern fn Rtimeline_add_key(
    timeline: u32,
    track:    i32,
    time:     f64,
) -> i32 = "goose_raven_raw_Rtimeline_add_key";
extern fn Rtimeline_add_marker(
    timeline: u32,
    time:     f64,
    label:    const u8[:],
) -> i32 = "goose_raven_raw_Rtimeline_add_marker";
extern fn Rtimeline_remove_item(timeline: u32, item: i32) = "goose_raven_raw_Rtimeline_remove_item";
extern fn Rtimeline_clear(timeline: u32) = "goose_raven_raw_Rtimeline_clear";
extern fn Rtimeline_get_item_type(
    timeline: u32,
    item:     i32,
) -> i32 = "goose_raven_raw_Rtimeline_get_item_type";
extern fn Rtimeline_get_item_track(
    timeline: u32,
    item:     i32,
) -> i32 = "goose_raven_raw_Rtimeline_get_item_track";
extern fn Rtimeline_get_item_start(
    timeline: u32,
    item:     i32,
) -> f64 = "goose_raven_raw_Rtimeline_get_item_start";
extern fn Rtimeline_get_item_length(
    timeline: u32,
    item:     i32,
) -> f64 = "goose_raven_raw_Rtimeline_get_item_length";
extern fn Rtimeline_set_item(
    timeline: u32,
    item:     i32,
    track:    i32,
    start:    f64,
    length:   f64,
) = "goose_raven_raw_Rtimeline_set_item";
extern fn Rtimeline_set_item_label(
    timeline: u32,
    item:     i32,
    label:    const u8[:],
) = "goose_raven_raw_Rtimeline_set_item_label";
extern fn Rtimeline_get_item_label(
    timeline: u32,
    item:     i32,
    dst:      u8[:],
) -> i64 = "goose_raven_raw_Rtimeline_get_item_label";
extern fn Rtimeline_set_item_color(
    timeline: u32,
    item:     i32,
    r:        f32,
    g:        f32,
    b:        f32,
) = "goose_raven_raw_Rtimeline_set_item_color";
extern fn Rtimeline_set_item_style(
    timeline: u32,
    item:     i32,
    property: const u8[:],
    value:    const u8[:],
) -> i32 = "goose_raven_raw_Rtimeline_set_item_style";
extern fn Rtimeline_set_preset(timeline: u32, preset: i32) = "goose_raven_raw_Rtimeline_set_preset";
extern fn Rtimeline_get_preset(timeline: u32) -> i32 = "goose_raven_raw_Rtimeline_get_preset";
extern fn Rtimeline_get_item_count(
    timeline: u32,
) -> i32 = "goose_raven_raw_Rtimeline_get_item_count";
extern fn Rtimeline_get_item(
    timeline: u32,
    index:    i32,
) -> i32 = "goose_raven_raw_Rtimeline_get_item";
extern fn Rtimeline_select(timeline: u32, item: i32, add: i32) = "goose_raven_raw_Rtimeline_select";
extern fn Rtimeline_clear_selection(timeline: u32) = "goose_raven_raw_Rtimeline_clear_selection";
extern fn Rtimeline_is_selected(
    timeline: u32,
    item:     i32,
) -> i32 = "goose_raven_raw_Rtimeline_is_selected";
extern fn Rtimeline_get_selection_count(
    timeline: u32,
) -> i32 = "goose_raven_raw_Rtimeline_get_selection_count";
extern fn Rtimeline_get_selected(
    timeline: u32,
    index:    i32,
) -> i32 = "goose_raven_raw_Rtimeline_get_selected";
extern fn Rnode_graph_create() -> u32 = "goose_raven_raw_Rnode_graph_create";
extern fn Rnode_graph_add_node(
    graph: u32,
    title: const u8[:],
    x:     f32,
    y:     f32,
) -> i32 = "goose_raven_raw_Rnode_graph_add_node";
extern fn Rnode_graph_remove_node(
    graph: u32,
    node:  i32,
) = "goose_raven_raw_Rnode_graph_remove_node";
extern fn Rnode_graph_clear(graph: u32) = "goose_raven_raw_Rnode_graph_clear";
extern fn Rnode_graph_get_node_count(
    graph: u32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_node_count";
extern fn Rnode_graph_get_node(
    graph: u32,
    index: i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_node";
extern fn Rnode_graph_set_node_title(
    graph: u32,
    node:  i32,
    title: const u8[:],
) = "goose_raven_raw_Rnode_graph_set_node_title";
extern fn Rnode_graph_get_node_title(
    graph: u32,
    node:  i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rnode_graph_get_node_title";
extern fn Rnode_graph_set_node_position(
    graph: u32,
    node:  i32,
    x:     f32,
    y:     f32,
) = "goose_raven_raw_Rnode_graph_set_node_position";
extern fn Rnode_graph_get_node_position(
    graph: u32,
    node:  i32,
    x:     f32&,
    y:     f32&,
) = "goose_raven_raw_Rnode_graph_get_node_position";
extern fn Rnode_graph_get_node_size(
    graph:  u32,
    node:   i32,
    width:  f32&,
    height: f32&,
) = "goose_raven_raw_Rnode_graph_get_node_size";
extern fn Rnode_graph_set_node_color(
    graph: u32,
    node:  i32,
    r:     f32,
    g:     f32,
    b:     f32,
) = "goose_raven_raw_Rnode_graph_set_node_color";
extern fn Rnode_graph_set_node_style(
    graph:    u32,
    node:     i32,
    property: const u8[:],
    value:    const u8[:],
) -> i32 = "goose_raven_raw_Rnode_graph_set_node_style";
extern fn Rnode_graph_set_node_content(
    graph:  u32,
    node:   i32,
    widget: u32,
) = "goose_raven_raw_Rnode_graph_set_node_content";
extern fn Rnode_graph_get_node_content(
    graph: u32,
    node:  i32,
) -> u32 = "goose_raven_raw_Rnode_graph_get_node_content";
extern fn Rnode_graph_set_node_name(
    graph: u32,
    node:  i32,
    name:  const u8[:],
) = "goose_raven_raw_Rnode_graph_set_node_name";
extern fn Rnode_graph_get_node_name(
    graph: u32,
    node:  i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rnode_graph_get_node_name";
extern fn Rnode_graph_find_node(
    graph: u32,
    name:  const u8[:],
) -> i32 = "goose_raven_raw_Rnode_graph_find_node";
extern fn Rnode_graph_add_input(
    graph: u32,
    node:  i32,
    label: const u8[:],
    type_: const u8[:],
) -> i32 = "goose_raven_raw_Rnode_graph_add_input";
extern fn Rnode_graph_add_output(
    graph: u32,
    node:  i32,
    label: const u8[:],
    type_: const u8[:],
) -> i32 = "goose_raven_raw_Rnode_graph_add_output";
extern fn Rnode_graph_remove_pin(graph: u32, pin: i32) = "goose_raven_raw_Rnode_graph_remove_pin";
extern fn Rnode_graph_get_pin_node(
    graph: u32,
    pin:   i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_pin_node";
extern fn Rnode_graph_is_pin_output(
    graph: u32,
    pin:   i32,
) -> i32 = "goose_raven_raw_Rnode_graph_is_pin_output";
extern fn Rnode_graph_get_pin_label(
    graph: u32,
    pin:   i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rnode_graph_get_pin_label";
extern fn Rnode_graph_get_pin_type(
    graph: u32,
    pin:   i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rnode_graph_get_pin_type";
extern fn Rnode_graph_set_pin_name(
    graph: u32,
    pin:   i32,
    name:  const u8[:],
) = "goose_raven_raw_Rnode_graph_set_pin_name";
extern fn Rnode_graph_find_pin(
    graph: u32,
    node:  i32,
    name:  const u8[:],
) -> i32 = "goose_raven_raw_Rnode_graph_find_pin";
extern fn Rnode_graph_get_pin_position(
    graph: u32,
    pin:   i32,
    x:     f32&,
    y:     f32&,
) = "goose_raven_raw_Rnode_graph_get_pin_position";
extern fn Rnode_graph_get_input(
    graph: u32,
    node:  i32,
    index: i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_input";
extern fn Rnode_graph_get_output(
    graph: u32,
    node:  i32,
    index: i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_output";
extern fn Rnode_graph_set_type_color(
    graph: u32,
    type_: const u8[:],
    r:     f32,
    g:     f32,
    b:     f32,
) = "goose_raven_raw_Rnode_graph_set_type_color";
extern fn Rnode_graph_set_type_style(
    graph:    u32,
    type_:    const u8[:],
    property: const u8[:],
    value:    const u8[:],
) -> i32 = "goose_raven_raw_Rnode_graph_set_type_style";
extern fn Rnode_graph_set_pin_style(
    graph:    u32,
    pin:      i32,
    property: const u8[:],
    value:    const u8[:],
) -> i32 = "goose_raven_raw_Rnode_graph_set_pin_style";
extern fn Rnode_graph_connect(
    graph:      u32,
    output_pin: i32,
    input_pin:  i32,
) -> i32 = "goose_raven_raw_Rnode_graph_connect";
extern fn Rnode_graph_disconnect(graph: u32, link: i32) = "goose_raven_raw_Rnode_graph_disconnect";
extern fn Rnode_graph_get_link_count(
    graph: u32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_link_count";
extern fn Rnode_graph_get_link(
    graph: u32,
    index: i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_link";
extern fn Rnode_graph_get_link_output(
    graph: u32,
    link:  i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_link_output";
extern fn Rnode_graph_get_link_input(
    graph: u32,
    link:  i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_link_input";
extern fn Rnode_graph_get_input_link(
    graph:     u32,
    input_pin: i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_input_link";
extern fn Rnode_graph_set_view(
    graph:    u32,
    center_x: f32,
    center_y: f32,
    zoom:     f32,
) = "goose_raven_raw_Rnode_graph_set_view";
extern fn Rnode_graph_get_view(
    graph:    u32,
    center_x: f32&,
    center_y: f32&,
    zoom:     f32&,
) = "goose_raven_raw_Rnode_graph_get_view";
extern fn Rnode_graph_to_canvas(
    graph:    u32,
    x:        f32,
    y:        f32,
    canvas_x: f32&,
    canvas_y: f32&,
) = "goose_raven_raw_Rnode_graph_to_canvas";
extern fn Rnode_graph_from_canvas(
    graph:    u32,
    canvas_x: f32,
    canvas_y: f32,
    x:        f32&,
    y:        f32&,
) = "goose_raven_raw_Rnode_graph_from_canvas";
extern fn Rnode_graph_frame_all(graph: u32) = "goose_raven_raw_Rnode_graph_frame_all";
extern fn Rnode_graph_set_grid_visible(
    graph:   u32,
    visible: i32,
) = "goose_raven_raw_Rnode_graph_set_grid_visible";
extern fn Rnode_graph_set_flow_visible(
    graph:   u32,
    visible: i32,
) = "goose_raven_raw_Rnode_graph_set_flow_visible";
extern fn Rnode_graph_set_read_only(
    graph:     u32,
    read_only: i32,
) = "goose_raven_raw_Rnode_graph_set_read_only";
extern fn Rnode_graph_set_preset(
    graph:  u32,
    preset: i32,
) = "goose_raven_raw_Rnode_graph_set_preset";
extern fn Rnode_graph_get_preset(graph: u32) -> i32 = "goose_raven_raw_Rnode_graph_get_preset";
extern fn Rnode_graph_select_node(
    graph: u32,
    node:  i32,
    add:   i32,
) = "goose_raven_raw_Rnode_graph_select_node";
extern fn Rnode_graph_clear_selection(graph: u32) = "goose_raven_raw_Rnode_graph_clear_selection";
extern fn Rnode_graph_is_node_selected(
    graph: u32,
    node:  i32,
) -> i32 = "goose_raven_raw_Rnode_graph_is_node_selected";
extern fn Rnode_graph_get_selection_count(
    graph: u32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_selection_count";
extern fn Rnode_graph_get_selected_node(
    graph: u32,
    index: i32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_selected_node";
extern fn Rnode_graph_get_node_at(
    graph: u32,
    x:     f32,
    y:     f32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_node_at";
extern fn Rnode_graph_get_pin_at(
    graph: u32,
    x:     f32,
    y:     f32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_pin_at";
extern fn Rnode_graph_get_link_at(
    graph: u32,
    x:     f32,
    y:     f32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_link_at";
extern fn Rnode_graph_set_pin_multiple(
    graph:    u32,
    pin:      i32,
    multiple: i32,
) = "goose_raven_raw_Rnode_graph_set_pin_multiple";
extern fn Rnode_graph_set_node_active(
    graph:  u32,
    node:   i32,
    active: i32,
) = "goose_raven_raw_Rnode_graph_set_node_active";
extern fn Rnode_graph_set_node_active_color(
    graph: u32,
    node:  i32,
    r:     f32,
    g:     f32,
    b:     f32,
) = "goose_raven_raw_Rnode_graph_set_node_active_color";
extern fn Rnode_graph_set_node_deletable(
    graph:     u32,
    node:      i32,
    deletable: i32,
) = "goose_raven_raw_Rnode_graph_set_node_deletable";
extern fn Rnode_graph_set_node_shown(
    graph: u32,
    node:  i32,
) = "goose_raven_raw_Rnode_graph_set_node_shown";
extern fn Rnode_graph_set_link_shown(
    graph: u32,
    link:  i32,
) = "goose_raven_raw_Rnode_graph_set_link_shown";
extern fn Rnode_graph_set_node_icon(
    graph:   u32,
    node:    i32,
    texture: u32,
) = "goose_raven_raw_Rnode_graph_set_node_icon";
extern fn Rnode_graph_set_node_badge(
    graph: u32,
    node:  i32,
    text:  const u8[:],
) = "goose_raven_raw_Rnode_graph_set_node_badge";
extern fn Rnode_graph_set_pin_tag(
    graph: u32,
    pin:   i32,
    text:  const u8[:],
) = "goose_raven_raw_Rnode_graph_set_pin_tag";
extern fn Rnode_graph_set_link_hidden(
    graph:  u32,
    link:   i32,
    hidden: i32,
) = "goose_raven_raw_Rnode_graph_set_link_hidden";
extern fn Rnode_graph_set_pin_emphasis(
    graph:    u32,
    pin:      i32,
    emphasis: i32,
) = "goose_raven_raw_Rnode_graph_set_pin_emphasis";
extern fn Rnode_graph_get_tag_at(
    graph: u32,
    x:     f32,
    y:     f32,
) -> i32 = "goose_raven_raw_Rnode_graph_get_tag_at";
extern fn Rnode_graph_set_pin_tag_lit(
    graph: u32,
    pin:   i32,
    lit:   i32,
) = "goose_raven_raw_Rnode_graph_set_pin_tag_lit";
extern fn Rnode_graph_set_pin_label_width(
    graph: u32,
    width: f32,
) = "goose_raven_raw_Rnode_graph_set_pin_label_width";
extern fn Rnode_graph_get_pin_label_width(
    graph: u32,
) -> f32 = "goose_raven_raw_Rnode_graph_get_pin_label_width";
extern fn Rnode_graph_set_node_badge_color(
    graph: u32,
    node:  i32,
    r:     f32,
    g:     f32,
    b:     f32,
) = "goose_raven_raw_Rnode_graph_set_node_badge_color";
extern fn Rblock_editor_create() -> u32 = "goose_raven_raw_Rblock_editor_create";
extern fn Rblock_editor_add_kind(
    editor:   u32,
    name:     const u8[:],
    label:    const u8[:],
    shape:    i32,
    category: const u8[:],
) -> i32 = "goose_raven_raw_Rblock_editor_add_kind";
extern fn Rblock_editor_set_category_color(
    editor:   u32,
    category: const u8[:],
    r:        f32,
    g:        f32,
    b:        f32,
) = "goose_raven_raw_Rblock_editor_set_category_color";
extern fn Rblock_editor_set_palette_visible(
    editor:  u32,
    visible: i32,
) = "goose_raven_raw_Rblock_editor_set_palette_visible";
extern fn Rblock_editor_add_block(
    editor: u32,
    kind:   const u8[:],
    x:      f32,
    y:      f32,
) -> i32 = "goose_raven_raw_Rblock_editor_add_block";
extern fn Rblock_editor_remove_block(
    editor: u32,
    block_: i32,
) = "goose_raven_raw_Rblock_editor_remove_block";
extern fn Rblock_editor_clear(editor: u32) = "goose_raven_raw_Rblock_editor_clear";
extern fn Rblock_editor_attach(
    editor: u32,
    block_: i32,
    target: i32,
    place:  i32,
    index:  i32,
) -> i32 = "goose_raven_raw_Rblock_editor_attach";
extern fn Rblock_editor_detach(
    editor: u32,
    block_: i32,
    x:      f32,
    y:      f32,
) = "goose_raven_raw_Rblock_editor_detach";
extern fn Rblock_editor_get_script_count(
    editor: u32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_script_count";
extern fn Rblock_editor_get_script(
    editor: u32,
    index:  i32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_script";
extern fn Rblock_editor_get_kind(
    editor: u32,
    block_: i32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rblock_editor_get_kind";
extern fn Rblock_editor_get_next(
    editor: u32,
    block_: i32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_next";
extern fn Rblock_editor_get_mouth_count(
    editor: u32,
    block_: i32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_mouth_count";
extern fn Rblock_editor_get_body(
    editor: u32,
    block_: i32,
    mouth:  i32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_body";
extern fn Rblock_editor_get_slot_count(
    editor: u32,
    block_: i32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_slot_count";
extern fn Rblock_editor_get_input(
    editor: u32,
    block_: i32,
    slot:   i32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_input";
extern fn Rblock_editor_get_value(
    editor: u32,
    block_: i32,
    slot:   i32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rblock_editor_get_value";
extern fn Rblock_editor_set_value(
    editor: u32,
    block_: i32,
    slot:   i32,
    value:  const u8[:],
) = "goose_raven_raw_Rblock_editor_set_value";
extern fn Rblock_editor_get_parent(
    editor: u32,
    block_: i32,
    place:  i32&,
    index:  i32&,
) -> i32 = "goose_raven_raw_Rblock_editor_get_parent";
extern fn Rblock_editor_get_position(
    editor: u32,
    block_: i32,
    x:      f32&,
    y:      f32&,
) = "goose_raven_raw_Rblock_editor_get_position";
extern fn Rblock_editor_set_block_glow(
    editor: u32,
    block_: i32,
    glow:   i32,
) = "goose_raven_raw_Rblock_editor_set_block_glow";
extern fn Rblock_editor_save(editor: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rblock_editor_save";
extern fn Rblock_editor_load(
    editor: u32,
    text:   const u8[:],
) -> i32 = "goose_raven_raw_Rblock_editor_load";
extern fn Rblock_editor_set_slot_options(
    editor:  u32,
    kind:    const u8[:],
    slot:    i32,
    options: const u8[:],
) = "goose_raven_raw_Rblock_editor_set_slot_options";
extern fn Rblock_editor_set_kind_visible(
    editor:  u32,
    kind:    const u8[:],
    visible: i32,
) = "goose_raven_raw_Rblock_editor_set_kind_visible";
extern fn Rblock_editor_set_kind_label(
    editor: u32,
    kind:   const u8[:],
    label:  const u8[:],
) -> i32 = "goose_raven_raw_Rblock_editor_set_kind_label";
extern fn Rblock_editor_set_block_deletable(
    editor:    u32,
    block_:    i32,
    deletable: i32,
) = "goose_raven_raw_Rblock_editor_set_block_deletable";
extern fn Rblock_editor_get_selection_count(
    editor: u32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_selection_count";
extern fn Rblock_editor_get_selected(
    editor: u32,
    index:  i32,
) -> i32 = "goose_raven_raw_Rblock_editor_get_selected";
extern fn Rblock_editor_select(
    editor: u32,
    block_: i32,
    add:    i32,
) = "goose_raven_raw_Rblock_editor_select";
extern fn Rblock_editor_get_view(
    editor: u32,
    x:      f32&,
    y:      f32&,
    zoom:   f32&,
) = "goose_raven_raw_Rblock_editor_get_view";
extern fn Rblock_editor_set_view(
    editor: u32,
    x:      f32,
    y:      f32,
    zoom:   f32,
) = "goose_raven_raw_Rblock_editor_set_view";

// ---- raven_dialogs.h ----
extern fn Rdialog_close(widget: u32, result: i32) = "goose_raven_raw_Rdialog_close";
extern fn Rdialog_run(window: u32, content: u32) -> i32 = "goose_raven_raw_Rdialog_run";
extern fn Rpopup_close(widget: u32, result: i32) = "goose_raven_raw_Rpopup_close";
extern fn Rpopup_is_open(content: u32) -> i32 = "goose_raven_raw_Rpopup_is_open";
extern fn Rwindow_has_dialog(window: u32) -> i32 = "goose_raven_raw_Rwindow_has_dialog";
extern fn Rmessage_box(
    window:  u32,
    title:   const u8[:],
    text:    const u8[:],
    buttons: i32,
) -> i32 = "goose_raven_raw_Rmessage_box";
extern fn Rfile_dialog_get_result_count() -> i32 = "goose_raven_raw_Rfile_dialog_get_result_count";
extern fn Rfile_dialog_get_result(
    index: i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rfile_dialog_get_result";
extern fn Rfile_register_memory(
    path: const u8[:],
    data: const u8[:],
    copy: i32,
) -> i32 = "goose_raven_raw_Rfile_register_memory";
extern fn Rfile_unregister_memory(path: const u8[:]) = "goose_raven_raw_Rfile_unregister_memory";
extern fn Rfile_is_memory(path: const u8[:]) -> i32 = "goose_raven_raw_Rfile_is_memory";
extern fn Rfile_read(
    path: const u8[:],
    size: u64&,
    dst:  u8[:],
) -> i64 = "goose_raven_raw_Rfile_read";
extern fn Rfile_write(path: const u8[:], data: const u8[:]) -> i32 = "goose_raven_raw_Rfile_write";
extern fn Rfile_browser_create() -> u32 = "goose_raven_raw_Rfile_browser_create";
extern fn Rfile_browser_set_mode(
    browser: u32,
    mode:    i32,
) = "goose_raven_raw_Rfile_browser_set_mode";
extern fn Rfile_browser_set_directory(
    browser: u32,
    path:    const u8[:],
) -> i32 = "goose_raven_raw_Rfile_browser_set_directory";
extern fn Rfile_browser_get_directory(
    browser: u32,
    dst:     u8[:],
) -> i64 = "goose_raven_raw_Rfile_browser_get_directory";
extern fn Rfile_browser_refresh(browser: u32) = "goose_raven_raw_Rfile_browser_refresh";
extern fn Rfile_browser_set_show_hidden(
    browser: u32,
    show:    i32,
) = "goose_raven_raw_Rfile_browser_set_show_hidden";
extern fn Rfile_browser_set_multiple(
    browser:  u32,
    multiple: i32,
) = "goose_raven_raw_Rfile_browser_set_multiple";
extern fn Rfile_browser_set_controls_visible(
    browser: u32,
    visible: i32,
) = "goose_raven_raw_Rfile_browser_set_controls_visible";
extern fn Rfile_browser_set_places_visible(
    browser: u32,
    visible: i32,
) = "goose_raven_raw_Rfile_browser_set_places_visible";
extern fn Rfile_browser_set_file_name(
    browser: u32,
    name:    const u8[:],
) = "goose_raven_raw_Rfile_browser_set_file_name";
extern fn Rfile_browser_set_default_extension(
    browser:   u32,
    extension: const u8[:],
) = "goose_raven_raw_Rfile_browser_set_default_extension";
extern fn Rfile_browser_get_selection_count(
    browser: u32,
) -> i32 = "goose_raven_raw_Rfile_browser_get_selection_count";
extern fn Rfile_browser_get_selection(
    browser: u32,
    index:   i32,
    dst:     u8[:],
) -> i64 = "goose_raven_raw_Rfile_browser_get_selection";
extern fn Rfile_browser_select(
    browser: u32,
    name:    const u8[:],
) = "goose_raven_raw_Rfile_browser_select";
extern fn Rnotification_show(
    title:   const u8[:],
    body:    const u8[:],
    urgency: i32,
) -> i32 = "goose_raven_raw_Rnotification_show";
extern fn Rnotification_is_supported() -> i32 = "goose_raven_raw_Rnotification_is_supported";

// ---- raven_viewport.h ----
extern fn Rviewport_set_texture(
    viewport: u32,
    texture:  u32,
) = "goose_raven_raw_Rviewport_set_texture";
extern fn Rviewport_set_stretch(
    viewport: u32,
    stretch:  i32,
) = "goose_raven_raw_Rviewport_set_stretch";
extern fn Rviewport_set_flip_y(viewport: u32, flip: i32) = "goose_raven_raw_Rviewport_set_flip_y";
extern fn Rviewport_set_native(
    viewport: u32,
    enabled:  i32,
) -> i32 = "goose_raven_raw_Rviewport_set_native";
extern fn Rviewport_get_pixel_size(
    viewport: u32,
    width:    i32&,
    height:   i32&,
) = "goose_raven_raw_Rviewport_get_pixel_size";
extern fn Rviewport_set_realtime(
    viewport: u32,
    realtime: i32,
) = "goose_raven_raw_Rviewport_set_realtime";

// ---- raven_draw.h ----
extern fn Rdraw_rect(
    painter: u64,
    x:       f32,
    y:       f32,
    width:   f32,
    height:  f32,
    radius:  f32,
    r:       f32,
    g:       f32,
    b:       f32,
    a:       f32,
) = "goose_raven_raw_Rdraw_rect";
extern fn Rdraw_shadow(
    painter: u64,
    x:       f32,
    y:       f32,
    width:   f32,
    height:  f32,
    radius:  f32,
    blur:    f32,
    r:       f32,
    g:       f32,
    b:       f32,
    a:       f32,
) = "goose_raven_raw_Rdraw_shadow";
extern fn Rdraw_rect_outline(
    painter:   u64,
    x:         f32,
    y:         f32,
    width:     f32,
    height:    f32,
    radius:    f32,
    thickness: f32,
    r:         f32,
    g:         f32,
    b:         f32,
    a:         f32,
) = "goose_raven_raw_Rdraw_rect_outline";
extern fn Rdraw_circle(
    painter:  u64,
    center_x: f32,
    center_y: f32,
    radius:   f32,
    r:        f32,
    g:        f32,
    b:        f32,
    a:        f32,
) = "goose_raven_raw_Rdraw_circle";
extern fn Rdraw_line(
    painter:   u64,
    x0:        f32,
    y0:        f32,
    x1:        f32,
    y1:        f32,
    thickness: f32,
    r:         f32,
    g:         f32,
    b:         f32,
    a:         f32,
) = "goose_raven_raw_Rdraw_line";
extern fn Rdraw_curve(
    painter:   u64,
    x0:        f32,
    y0:        f32,
    cx0:       f32,
    cy0:       f32,
    cx1:       f32,
    cy1:       f32,
    x1:        f32,
    y1:        f32,
    thickness: f32,
    r:         f32,
    g:         f32,
    b:         f32,
    a:         f32,
) = "goose_raven_raw_Rdraw_curve";
extern fn Rdraw_triangle(
    painter: u64,
    x0:      f32,
    y0:      f32,
    x1:      f32,
    y1:      f32,
    x2:      f32,
    y2:      f32,
    r:       f32,
    g:       f32,
    b:       f32,
    a:       f32,
) = "goose_raven_raw_Rdraw_triangle";
extern fn Rdraw_image(
    painter: u64,
    texture: u32,
    x:       f32,
    y:       f32,
    width:   f32,
    height:  f32,
    r:       f32,
    g:       f32,
    b:       f32,
    a:       f32,
) = "goose_raven_raw_Rdraw_image";
extern fn Rdraw_text(
    painter: u64,
    font:    u32,
    size:    f32,
    x:       f32,
    y:       f32,
    text:    const u8[:],
    r:       f32,
    g:       f32,
    b:       f32,
    a:       f32,
) = "goose_raven_raw_Rdraw_text";
extern fn Rdraw_glass(
    painter: u64,
    x:       f32,
    y:       f32,
    width:   f32,
    height:  f32,
    radius:  f32,
    r:       f32,
    g:       f32,
    b:       f32,
    a:       f32,
) = "goose_raven_raw_Rdraw_glass";
extern fn Rdraw_spring(
    painter: u64,
    spring:  RSpring&,
    target:  f32,
    motion:  i32,
) -> f32 = "goose_raven_raw_Rdraw_spring";
extern fn Rspring_kick(spring: RSpring&, velocity: f32) = "goose_raven_raw_Rspring_kick";
extern fn Rspring_set(spring: RSpring&, value: f32) = "goose_raven_raw_Rspring_set";
extern fn Rdraw_push_clip_rect(
    painter: u64,
    x:       f32,
    y:       f32,
    width:   f32,
    height:  f32,
) = "goose_raven_raw_Rdraw_push_clip_rect";
extern fn Rdraw_pop_clip_rect(painter: u64) = "goose_raven_raw_Rdraw_pop_clip_rect";

// ---- raven_shader.h ----
extern fn Rshader_create(spirv: const u8[:], flags: u32) -> u32 = "goose_raven_raw_Rshader_create";
extern fn Rshader_create_from_file(
    path:  const u8[:],
    flags: u32,
) -> u32 = "goose_raven_raw_Rshader_create_from_file";
extern fn Rshader_destroy(shader: u32) = "goose_raven_raw_Rshader_destroy";
extern fn Rshader_is_valid(shader: u32) -> i32 = "goose_raven_raw_Rshader_is_valid";
extern fn Rshader_get_flags(shader: u32) -> u32 = "goose_raven_raw_Rshader_get_flags";
extern fn Reffect_get(effect: i32) -> u32 = "goose_raven_raw_Reffect_get";
extern fn Reffect_find(name: const u8[:]) -> u32 = "goose_raven_raw_Reffect_find";
extern fn Reffect_get_name(effect: i32, dst: u8[:]) -> i64 = "goose_raven_raw_Reffect_get_name";
extern fn Reffect_get_defaults(
    effect: i32,
    look:   RShaderLook&,
) = "goose_raven_raw_Reffect_get_defaults";
extern fn Rshader_look_init(look: RShaderLook&) = "goose_raven_raw_Rshader_look_init";
extern fn Rshader_look_defaults(
    shader: u32,
    look:   RShaderLook&,
) = "goose_raven_raw_Rshader_look_defaults";
extern fn Rdraw_shader(
    painter: u64,
    shader:  u32,
    x:       f32,
    y:       f32,
    width:   f32,
    height:  f32,
    look:    RShaderLook&,
) = "goose_raven_raw_Rdraw_shader";
extern fn Rborder_set_effect(
    border: u32,
    shader: u32,
    look:   RShaderLook&,
) = "goose_raven_raw_Rborder_set_effect";
extern fn Rborder_get_effect(border: u32) -> u32 = "goose_raven_raw_Rborder_get_effect";

// ---- raven_xml.h ----
extern fn Rwindow_create_from_xml(
    xml: const u8[:],
) -> u32 = "goose_raven_raw_Rwindow_create_from_xml";
extern fn Rwindow_create_from_xml_file(
    path: const u8[:],
) -> u32 = "goose_raven_raw_Rwindow_create_from_xml_file";
extern fn Rwidget_create_from_xml(
    xml: const u8[:],
) -> u32 = "goose_raven_raw_Rwidget_create_from_xml";
extern fn Rwidget_create_from_xml_file(
    path: const u8[:],
) -> u32 = "goose_raven_raw_Rwidget_create_from_xml_file";
extern fn Rxml_set_base_path(path: const u8[:]) = "goose_raven_raw_Rxml_set_base_path";
extern fn Rxml_set_auto_load(enabled: i32) = "goose_raven_raw_Rxml_set_auto_load";
extern fn Rxml_get_auto_load() -> i32 = "goose_raven_raw_Rxml_get_auto_load";
extern fn Rxml_set_live_reload(enabled: i32) = "goose_raven_raw_Rxml_set_live_reload";
extern fn Rxml_get_live_reload() -> i32 = "goose_raven_raw_Rxml_get_live_reload";
extern fn Rxml_check_files() -> i32 = "goose_raven_raw_Rxml_check_files";
extern fn Rxml_register_widgets(xml: const u8[:]) -> i32 = "goose_raven_raw_Rxml_register_widgets";
extern fn Rxml_register_widgets_from_file(
    path: const u8[:],
) -> i32 = "goose_raven_raw_Rxml_register_widgets_from_file";
extern fn Rxml_unregister_widget(name: const u8[:]) = "goose_raven_raw_Rxml_unregister_widget";
extern fn Rxml_is_widget_registered(
    name: const u8[:],
) -> i32 = "goose_raven_raw_Rxml_is_widget_registered";
extern fn Rxml_get_registered_widget_count() -> i32 = "goose_raven_raw_Rxml_get_registered_widget_count";
extern fn Rxml_get_registered_widget_name(
    index: i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rxml_get_registered_widget_name";
extern fn Rxml_unregister_tag(tag: const u8[:]) = "goose_raven_raw_Rxml_unregister_tag";
extern fn Rxml_is_tag_registered(
    tag: const u8[:],
) -> i32 = "goose_raven_raw_Rxml_is_tag_registered";
extern fn Rxml_resolve_path(
    path: const u8[:],
    dst:  u8[:],
) -> i64 = "goose_raven_raw_Rxml_resolve_path";
extern fn Rwidget_set_attribute(
    widget: u32,
    name:   const u8[:],
    value:  const u8[:],
) -> i32 = "goose_raven_raw_Rwidget_set_attribute";
extern fn Rxml_document_create(
    root_tag: const u8[:],
) -> u32 = "goose_raven_raw_Rxml_document_create";
extern fn Rxml_document_parse(
    xml:   const u8[:],
    error: RXmlError&,
) -> u32 = "goose_raven_raw_Rxml_document_parse";
extern fn Rxml_document_load(path: const u8[:]) -> u32 = "goose_raven_raw_Rxml_document_load";
extern fn Rxml_document_destroy(document: u32) = "goose_raven_raw_Rxml_document_destroy";
extern fn Rxml_document_is_valid(document: u32) -> i32 = "goose_raven_raw_Rxml_document_is_valid";
extern fn Rxml_document_get_root(document: u32) -> u32 = "goose_raven_raw_Rxml_document_get_root";
extern fn Rxml_document_to_string(
    document: u32,
    dst:      u8[:],
) -> i64 = "goose_raven_raw_Rxml_document_to_string";
extern fn Rxml_document_save(
    document: u32,
    path:     const u8[:],
) -> i32 = "goose_raven_raw_Rxml_document_save";
extern fn Rxml_document_create_widget(
    document: u32,
) -> u32 = "goose_raven_raw_Rxml_document_create_widget";
extern fn Rxml_document_create_window(
    document: u32,
) -> u32 = "goose_raven_raw_Rxml_document_create_window";
extern fn Rxml_node_is_valid(node: u32) -> i32 = "goose_raven_raw_Rxml_node_is_valid";
extern fn Rxml_node_get_document(node: u32) -> u32 = "goose_raven_raw_Rxml_node_get_document";
extern fn Rxml_node_get_tag(node: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rxml_node_get_tag";
extern fn Rxml_node_set_tag(node: u32, tag: const u8[:]) = "goose_raven_raw_Rxml_node_set_tag";
extern fn Rxml_node_is_comment(node: u32) -> i32 = "goose_raven_raw_Rxml_node_is_comment";
extern fn Rxml_node_get_text(node: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rxml_node_get_text";
extern fn Rxml_node_set_text(node: u32, text: const u8[:]) = "goose_raven_raw_Rxml_node_set_text";
extern fn Rxml_node_get_parent(node: u32) -> u32 = "goose_raven_raw_Rxml_node_get_parent";
extern fn Rxml_node_get_child_count(node: u32) -> i32 = "goose_raven_raw_Rxml_node_get_child_count";
extern fn Rxml_node_get_child(node: u32, index: i32) -> u32 = "goose_raven_raw_Rxml_node_get_child";
extern fn Rxml_node_get_index(node: u32) -> i32 = "goose_raven_raw_Rxml_node_get_index";
extern fn Rxml_node_add_child(
    parent: u32,
    tag:    const u8[:],
    index:  i32,
) -> u32 = "goose_raven_raw_Rxml_node_add_child";
extern fn Rxml_node_add_comment(
    parent: u32,
    text:   const u8[:],
    index:  i32,
) -> u32 = "goose_raven_raw_Rxml_node_add_comment";
extern fn Rxml_node_add_xml(
    parent: u32,
    xml:    const u8[:],
    index:  i32,
) -> u32 = "goose_raven_raw_Rxml_node_add_xml";
extern fn Rxml_node_remove(node: u32) = "goose_raven_raw_Rxml_node_remove";
extern fn Rxml_node_move(
    node:       u32,
    new_parent: u32,
    index:      i32,
) -> i32 = "goose_raven_raw_Rxml_node_move";
extern fn Rxml_node_duplicate(node: u32) -> u32 = "goose_raven_raw_Rxml_node_duplicate";
extern fn Rxml_node_to_string(node: u32, dst: u8[:]) -> i64 = "goose_raven_raw_Rxml_node_to_string";
extern fn Rxml_node_get_attribute_count(
    node: u32,
) -> i32 = "goose_raven_raw_Rxml_node_get_attribute_count";
extern fn Rxml_node_get_attribute_name(
    node:  u32,
    index: i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rxml_node_get_attribute_name";
extern fn Rxml_node_get_attribute_value(
    node:  u32,
    index: i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rxml_node_get_attribute_value";
extern fn Rxml_node_get_attribute(
    node: u32,
    name: const u8[:],
    dst:  u8[:],
) -> i64 = "goose_raven_raw_Rxml_node_get_attribute";
extern fn Rxml_node_set_attribute(
    node:  u32,
    name:  const u8[:],
    value: const u8[:],
) = "goose_raven_raw_Rxml_node_set_attribute";
extern fn Rxml_node_get_line(node: u32) -> i32 = "goose_raven_raw_Rxml_node_get_line";
extern fn Rxml_node_get_widget(node: u32) -> u32 = "goose_raven_raw_Rxml_node_get_widget";
extern fn Rwidget_get_xml_node(widget: u32) -> u32 = "goose_raven_raw_Rwidget_get_xml_node";
extern fn Rxml_get_tag_count() -> i32 = "goose_raven_raw_Rxml_get_tag_count";
extern fn Rxml_get_tag_name(index: i32, dst: u8[:]) -> i64 = "goose_raven_raw_Rxml_get_tag_name";
extern fn Rxml_get_tag_description(
    tag: const u8[:],
    dst: u8[:],
) -> i64 = "goose_raven_raw_Rxml_get_tag_description";
extern fn Rxml_get_tag_children(tag: const u8[:]) -> i32 = "goose_raven_raw_Rxml_get_tag_children";
extern fn Rxml_get_attribute_count(
    tag: const u8[:],
) -> i32 = "goose_raven_raw_Rxml_get_attribute_count";

// ---- raven_script.h ----
extern fn Rscript_load(
    source: const u8[:],
    name:   const u8[:],
) -> i32 = "goose_raven_raw_Rscript_load";
extern fn Rscript_load_file(path: const u8[:]) -> i32 = "goose_raven_raw_Rscript_load_file";
extern fn Rscript_check(
    source: const u8[:],
    name:   const u8[:],
) -> i32 = "goose_raven_raw_Rscript_check";
extern fn Rscript_check_file(path: const u8[:]) -> i32 = "goose_raven_raw_Rscript_check_file";
extern fn Rscript_format(
    source: const u8[:],
    indent: const u8[:],
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rscript_format";
extern fn Rscript_reset() = "goose_raven_raw_Rscript_reset";
extern fn Rscript_has_function(name: const u8[:]) -> i32 = "goose_raven_raw_Rscript_has_function";
extern fn Rscript_set_enabled(enabled: i32) = "goose_raven_raw_Rscript_set_enabled";
extern fn Rscript_is_enabled() -> i32 = "goose_raven_raw_Rscript_is_enabled";
extern fn Rscript_set_limits(
    max_instructions: u32,
    max_depth:        i32,
    max_memory:       u64,
) = "goose_raven_raw_Rscript_set_limits";

// ---- raven_locale.h ----
extern fn Rlocale_load_csv(path: const u8[:]) -> i32 = "goose_raven_raw_Rlocale_load_csv";
extern fn Rlocale_load_csv_from_memory(
    csv: const u8[:],
) -> i32 = "goose_raven_raw_Rlocale_load_csv_from_memory";
extern fn Rlocale_clear() = "goose_raven_raw_Rlocale_clear";
extern fn Rlocale_set_text(
    language: const u8[:],
    key:      const u8[:],
    text:     const u8[:],
) = "goose_raven_raw_Rlocale_set_text";
extern fn Rlocale_get_language_count() -> i32 = "goose_raven_raw_Rlocale_get_language_count";
extern fn Rlocale_get_language_at(
    index: i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rlocale_get_language_at";
extern fn Rlocale_set_language(code: const u8[:]) -> i32 = "goose_raven_raw_Rlocale_set_language";
extern fn Rlocale_get_language(dst: u8[:]) -> i64 = "goose_raven_raw_Rlocale_get_language";
extern fn Rlocale_get_system_language(
    dst: u8[:],
) -> i64 = "goose_raven_raw_Rlocale_get_system_language";
extern fn Rlocale_set_fallback_language(
    code: const u8[:],
) = "goose_raven_raw_Rlocale_set_fallback_language";
extern fn Rlocale_is_rtl() -> i32 = "goose_raven_raw_Rlocale_is_rtl";
extern fn Rtr(key: const u8[:], dst: u8[:]) -> i64 = "goose_raven_raw_Rtr";
extern fn Rtr_exists(key: const u8[:]) -> i32 = "goose_raven_raw_Rtr_exists";
extern fn Rtr_plural(
    key:   const u8[:],
    count: i32,
    dst:   u8[:],
) -> i64 = "goose_raven_raw_Rtr_plural";
extern fn Rwidget_set_text_key(
    widget:    u32,
    attribute: const u8[:],
    key:       const u8[:],
) = "goose_raven_raw_Rwidget_set_text_key";
extern fn Rlocale_format_number(
    value:    f64,
    decimals: i32,
    dst:      u8[:],
) -> i64 = "goose_raven_raw_Rlocale_format_number";

// ---- raven_accessibility.h ----
extern fn Raccessibility_set_text_scale(
    scale: f32,
) = "goose_raven_raw_Raccessibility_set_text_scale";
extern fn Raccessibility_get_text_scale() -> f32 = "goose_raven_raw_Raccessibility_get_text_scale";
extern fn Raccessibility_set_high_contrast(
    enabled: i32,
) = "goose_raven_raw_Raccessibility_set_high_contrast";
extern fn Raccessibility_get_high_contrast() -> i32 = "goose_raven_raw_Raccessibility_get_high_contrast";
extern fn Raccessibility_set_focus_always_visible(
    enabled: i32,
) = "goose_raven_raw_Raccessibility_set_focus_always_visible";
extern fn Raccessibility_get_focus_always_visible() -> i32 = "goose_raven_raw_Raccessibility_get_focus_always_visible";
extern fn Raccessibility_set_reduce_motion(
    enabled: i32,
) = "goose_raven_raw_Raccessibility_set_reduce_motion";
extern fn Raccessibility_get_reduce_motion() -> i32 = "goose_raven_raw_Raccessibility_get_reduce_motion";
extern fn Raccessibility_set_color_filter(
    filter: i32,
) = "goose_raven_raw_Raccessibility_set_color_filter";
extern fn Raccessibility_get_color_filter() -> i32 = "goose_raven_raw_Raccessibility_get_color_filter";
extern fn Raccessibility_get_system_settings(
    settings: RAccessibilitySettings&,
) = "goose_raven_raw_Raccessibility_get_system_settings";
extern fn Raccessibility_follow_system() = "goose_raven_raw_Raccessibility_follow_system";
extern fn Rwidget_set_accessible_name(
    widget: u32,
    name:   const u8[:],
) = "goose_raven_raw_Rwidget_set_accessible_name";
extern fn Rwidget_get_accessible_name(
    widget: u32,
    dst:    u8[:],
) -> i64 = "goose_raven_raw_Rwidget_get_accessible_name";
extern fn Rwidget_set_accessible_description(
    widget:      u32,
    description: const u8[:],
) = "goose_raven_raw_Rwidget_set_accessible_description";
extern fn Rwidget_set_accessible_role(
    widget: u32,
    role:   i32,
) = "goose_raven_raw_Rwidget_set_accessible_role";
extern fn Rwidget_get_accessible_role(
    widget: u32,
) -> i32 = "goose_raven_raw_Rwidget_get_accessible_role";
extern fn Rwidget_set_accessible_hidden(
    widget: u32,
    hidden: i32,
) = "goose_raven_raw_Rwidget_set_accessible_hidden";
extern fn Rwidget_set_accessible_labelled_by(
    widget: u32,
    label:  u32,
) = "goose_raven_raw_Rwidget_set_accessible_labelled_by";
extern fn Rwidget_set_accessible_checked(
    widget:  u32,
    checked: i32,
) = "goose_raven_raw_Rwidget_set_accessible_checked";
extern fn Raccessibility_announce(
    text:      const u8[:],
    assertive: i32,
) = "goose_raven_raw_Raccessibility_announce";
extern fn Raccessibility_is_screen_reader_active() -> i32 = "goose_raven_raw_Raccessibility_is_screen_reader_active";

// ---- raven_host.h ----
extern fn Rhost_platform_is_active() -> i32 = "goose_raven_raw_Rhost_platform_is_active";
extern fn Rhost_window_set_size(
    window: u32,
    width:  i32,
    height: i32,
    scale:  f32,
) = "goose_raven_raw_Rhost_window_set_size";
extern fn Rhost_window_set_insets(
    window:          u32,
    safe_area:       RInsets&,
    keyboard_height: i32,
) = "goose_raven_raw_Rhost_window_set_insets";
extern fn Rhost_set_system_dark(dark: i32) = "goose_raven_raw_Rhost_set_system_dark";
extern fn Rhost_inject_mouse_move(
    window:    u32,
    x:         i32,
    y:         i32,
    modifiers: u32,
) = "goose_raven_raw_Rhost_inject_mouse_move";
extern fn Rhost_inject_mouse_button(
    window:    u32,
    x:         i32,
    y:         i32,
    button:    i32,
    pressed:   i32,
    modifiers: u32,
) = "goose_raven_raw_Rhost_inject_mouse_button";
extern fn Rhost_inject_mouse_wheel(
    window:    u32,
    wheel_x:   f32,
    wheel_y:   f32,
    modifiers: u32,
) = "goose_raven_raw_Rhost_inject_mouse_wheel";
extern fn Rhost_inject_mouse_leave(window: u32) = "goose_raven_raw_Rhost_inject_mouse_leave";
extern fn Rhost_inject_key(
    window:    u32,
    key:       i32,
    pressed:   i32,
    modifiers: u32,
    repeat:    i32,
) = "goose_raven_raw_Rhost_inject_key";
extern fn Rhost_inject_text(window: u32, codepoint: u32) = "goose_raven_raw_Rhost_inject_text";
extern fn Rhost_inject_focus(window: u32, focused: i32) = "goose_raven_raw_Rhost_inject_focus";
extern fn Rhost_inject_close(window: u32) = "goose_raven_raw_Rhost_inject_close";
