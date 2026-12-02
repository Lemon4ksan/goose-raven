// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Verification suite for auto-generated full Raven v0.3.0 C API bindings:
// widgets, layouts, controls, declarative XML UI, POD structs, slice-backed
// chart/plot arrays, and Sans-IO actions/timers/errors.
//
// RUN: goose build -o %t.exe %s
// RUN: %t.exe
import std;
import raven from "..";
import lit from "github.com/Lemon4ksan/goose-lit@v0.1.0";

fn bytes_eq(a: const u8[:], b: const u8[:]) -> bool {
    guard a.len == b.len else { return false; }
    for x, i in a {
        if x != b[i] {
            return false;
        }
    }
    return true;
}

fn test_widgets_controls_and_layouts(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr == raven::GfxError.LibraryNotFound {
        lit::skip(t, "Raven shared library not present; raw API live check skipped");
        return;
    }
    t.assert_true(ierr == raven::GfxError.Ok, "gfx_init headless ok");
    defer raven::gfx_shutdown();

    var buf: u8[256] = [0; 256];
    let vn = raven::Rget_version(buf[..]);
    t.assert_true(vn >= 3 && buf[0] == '0' && buf[1] == '.' && buf[2] == '3', "Rget_version 0.3.x");

    let win = raven::Rwindow_create("Raw GUI Test", 640, 480, raven::R_WINDOW_DEFAULT as u32);
    t.assert_true(win != raven::R_INVALID_ID, "Rwindow_create ok");
    defer raven::Rwindow_destroy(win);

    let vbox = raven::Rwidget_create(raven::R_WIDGET_VBOX);
    t.assert_true(vbox != raven::R_INVALID_ID, "vbox created");
    raven::Rpanel_set_spacing(vbox, 8.0);

    let lbl = raven::Rlabel_create("Initial");
    t.assert_true(lbl != raven::R_INVALID_ID, "label created");
    raven::Rlabel_set_text(lbl, "Updated Label");
    let ln = raven::Rlabel_get_text(lbl, buf[..]);
    t.assert_true(bytes_eq(buf[..ln], "Updated Label"), "Rlabel_get_text matches");

    let btn = raven::Rbutton_create("Click");
    t.assert_true(btn != raven::R_INVALID_ID, "button created");
    raven::Rbutton_set_text(btn, "Submit");
    raven::Rbutton_set_style(btn, raven::R_BUTTON_PRIMARY);

    let chk = raven::Rcheckbox_create("Enable");
    t.assert_true(chk != raven::R_INVALID_ID, "checkbox created");
    raven::Rcheckbox_set_checked(chk, raven::R_TRUE);
    t.assert_eq(raven::Rcheckbox_is_checked(chk), raven::R_TRUE, "checkbox checked");

    let slider = raven::Rwidget_create(raven::R_WIDGET_SLIDER);
    t.assert_true(slider != raven::R_INVALID_ID, "slider created");
    raven::Rslider_set_range(slider, 0.0, 100.0);
    raven::Rslider_set_value(slider, 42.5);
    let sval = raven::Rslider_get_value(slider);
    t.assert_true(sval > 42.0 && sval < 43.0, "slider value round-trip");

    let input = raven::Rwidget_create(raven::R_WIDGET_TEXT_INPUT);
    t.assert_true(input != raven::R_INVALID_ID, "text_input created");
    raven::Rtext_input_set_text(input, "hello goose");
    let in_len = raven::Rtext_input_get_text(input, buf[..]);
    t.assert_true(bytes_eq(buf[..in_len], "hello goose"), "text_input text round-trip");

    let chart = raven::Rchart_create(raven::R_CHART_SPARKLINE);
    t.assert_true(chart != raven::R_INVALID_ID, "chart created");
    let vals: f32[4] = [10.0, 25.0, 15.0, 40.0];
    raven::Rchart_set_values(chart, vals[..], 4);

    let _ = raven::Rwidget_add_child(vbox, lbl);
    let _ = raven::Rwidget_add_child(vbox, btn);
    let _ = raven::Rwidget_add_child(vbox, chk);
    let _ = raven::Rwidget_add_child(vbox, slider);
    let _ = raven::Rwidget_add_child(vbox, input);
    let _ = raven::Rwidget_add_child(vbox, chart);
    raven::Rslot_set_padding(lbl, 4.0, 4.0, 4.0, 4.0);
    raven::Rslot_set_fill(chart, 1.0);

    raven::Rwindow_set_content(win, vbox);
    t.assert_true(raven::Rdraw_frame() != 0, "Rdraw_frame with raw widgets ok");

    var mem = raven::RMemoryStats { .. };
    raven::Rmemory_get_stats(mem);
    t.assert_true(mem.total_allocations > 0, "Rmemory_get_stats populated");

    var fstats = raven::RFrameStats { .. };
    raven::Rwindow_get_frame_stats(win, fstats);
    t.assert_true(fstats.widget_count >= 6, "Rwindow_get_frame_stats counts widgets");

    var spr = raven::RSpring { value: 0.0, velocity: 0.0, started: 0 };
    raven::Rspring_set(spr, 12.5);
    raven::Rspring_kick(spr, 40.0);
    t.assert_true(spr.value > 12.0 && spr.velocity > 39.0, "Rspring_set/kick mutate RSpring POD");
}

fn test_xml_ui_and_sans_io_actions(t: lit::T&) {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let ierr = raven::gfx_init(cfg);
    if ierr == raven::GfxError.LibraryNotFound {
        lit::skip(t, "Raven shared library not present; XML/actions live check skipped");
        return;
    }
    t.assert_true(ierr == raven::GfxError.Ok, "gfx_init ok");
    defer raven::gfx_shutdown();

    let xml = "<Window Title=\"XML Demo\" Width=\"400\" Height=\"300\"><VBox><Label Name=\"greeting\" Text=\"Hi from XML\"/><Button Name=\"ping_btn\" Text=\"Ping\" OnClicked=\"ping\"/></VBox></Window>";
    let win = raven::Rwindow_create_from_xml(xml);
    t.assert_true(win != raven::R_INVALID_ID, "Rwindow_create_from_xml ok");
    defer raven::Rwindow_destroy(win);

    let lbl = raven::Rwidget_find(win, "greeting");
    let btn = raven::Rwidget_find(win, "ping_btn");
    t.assert_true(lbl != raven::R_INVALID_ID && btn != raven::R_INVALID_ID, "Rwidget_find locates XML widgets");

    var buf: u8[128] = [0; 128];
    let ln = raven::Rlabel_get_text(lbl, buf[..]);
    t.assert_true(bytes_eq(buf[..ln], "Hi from XML"), "XML label text matches");

    t.assert_true(raven::action_bind("ping"), "action_bind ping ok");
    raven::Raction_fire("ping", btn);

    var sender: u32 = raven::R_INVALID_ID;
    let act_len, act_ok = raven::poll_action(sender, buf[..]);
    t.assert_true(act_ok, "poll_action received triggered action");
    t.assert_eq(sender, btn, "action sender matches button Rid");
    t.assert_true(bytes_eq(buf[..act_len], "ping"), "action name matches ping");

    let _, empty_ok = raven::poll_action(sender, buf[..]);
    t.assert_false(empty_ok, "action queue drained");

    // XML document parser + RXmlError POD struct
    var xerr = raven::RXmlError { .. };
    let doc = raven::Rxml_document_parse("<VBox><Label Text=\"ok\"/></VBox>", xerr);
    t.assert_true(doc != raven::R_INVALID_ID, "Rxml_document_parse valid XML ok");
    raven::Rxml_document_destroy(doc);

    var bad_err = raven::RXmlError { .. };
    let bad_doc = raven::Rxml_document_parse("<VBox><Broken", bad_err);
    t.assert_eq(bad_doc, raven::R_INVALID_ID, "malformed XML returns R_INVALID_ID");
    t.assert_true(bad_err.line >= 1, "RXmlError records line number");

    // Timer lifecycle and error capture hook
    let tid = raven::timer_create(10.0, false);
    t.assert_true(tid != raven::R_INVALID_ID, "timer_create returns valid Rid");
    raven::timer_destroy(tid);

    raven::error_capture_enable(true);
    let _ = raven::Rwidget_create(999999);
    var err_code: i32 = 0;
    var err_sev:  i32 = 0;
    let _, got_err = raven::poll_error(err_code, err_sev, buf[..]);
    raven::error_capture_enable(false);
    t.assert_true(got_err && err_code != 0, "error_capture recorded invalid widget type error");
}

fn main() {
    var runner = lit::new_runner(
        "goose-raven Generated Raw API & XML/Actions Suite",
        lit::Verbosity.Verbose,
    );
    lit::run_case(
        runner,
        "1. Raw Widgets, Controls, Layouts & POD Structs",
        test_widgets_controls_and_layouts,
    );
    lit::run_case(
        runner,
        "2. Declarative XML UI, Sans-IO Actions, Timers & Errors",
        test_xml_ui_and_sans_io_actions,
    );
    let ok = lit::finish(runner);
    assert(ok);
}
