// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 Lemon4ksan

// Standalone headless demonstration for goose-raven:
// 1) Declarative Raven XML UI + Sans-IO action queue via generated raw API.
// 2) 2D DisplayList canvas submission + frame stats via GfxBackend.Null.
import std;
import raven from "..";

fn main() {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    let ierr = raven::gfx_init(cfg);
    guard ierr == raven::GfxError.Ok else {
        print("Raven shared library not found (run: python tools/fetch_raven.py)");
        return;
    }
    defer raven::gfx_shutdown();

    var buf: u8[256] = [0; 256];
    let vn = raven::Rget_version(buf[..]);
    print("raven_version=", buf[..vn]);

    // 1. Declarative XML window + Sans-IO action dispatch
    let xml = "<Window Title=\"Counter\" Width=\"480\" Height=\"320\"><VBox><Label Name=\"lbl\" Text=\"Ready\"/><Button Name=\"inc\" Text=\"Increment\" OnClicked=\"inc\"/></VBox></Window>";
    let xml_win = raven::Rwindow_create_from_xml(xml);
    assert(xml_win != raven::R_INVALID_ID);
    defer raven::Rwindow_destroy(xml_win);

    let lbl = raven::Rwidget_find(xml_win, "lbl");
    let inc = raven::Rwidget_find(xml_win, "inc");
    assert(lbl != raven::R_INVALID_ID && inc != raven::R_INVALID_ID);

    assert(raven::action_bind("inc"));
    raven::Raction_fire("inc", inc);

    var sender: u32 = raven::R_INVALID_ID;
    let act_len, act_ok = raven::poll_action(sender, buf[..]);
    assert(act_ok);
    print("action=", buf[..act_len], " sender=", sender);

    raven::Rlabel_set_text(lbl, "Count: 1");
    let ln = raven::Rlabel_get_text(lbl, buf[..]);
    print("label=", buf[..ln]);

    // 2. 2D DisplayList canvas window
    var win, werr = raven::create_canvas_window("Canvas Demo", 640, 360);
    assert(werr == raven::GfxError.Ok);
    defer raven::destroy_window(win);

    var dl = raven::DisplayList { .. };
    raven::init_display_list(dl);
    assert(raven::dl_push_rect(dl, 0.0, 0.0, 640.0, 360.0, 0.0, 0x1E1E2EFF) == raven::GfxError.Ok);
    assert(raven::dl_push_circle(dl, 320.0, 180.0, 64.0, 0x89B4FAFF) == raven::GfxError.Ok);
    assert(raven::submit_display_list(win, dl) == raven::GfxError.Ok);
    assert(raven::gfx_draw_frame());

    var stats = raven::RFrameStats { .. };
    raven::Rwindow_get_frame_stats(xml_win, stats);
    print("xml_widgets=", stats.widget_count, " frame=", stats.frame_index);
}
