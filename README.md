# goose-raven

Standalone Goose bindings for [Raven](https://github.com/oscar-soirey/Raven)
v0.3.0 (`namespace raven;`), combining auto-generated coverage of the full Raven
C API (1,206 functions, 81 enums, 13 POD structs) with a safe 48-byte
`DisplayList` 2D canvas and Sans-IO event/action/timer/error layer.

## Features

- Zero link-time SDK dependency: discovers and loads Raven v0.3.0
  (`raven.dll`, `libraven.so`, `libraven.dylib`) dynamically at runtime from an
  explicit path, `RAVEN_LIB_PATH`, the executable directory, `vendor/raven/`, or
  the OS shared library search path.
- Auto-generated full Raven GUI API (`raw/constants.goose`, `raw/api.goose`,
  `shim/raven_raw_gen.c`) produced directly from `Raven.h` by
  `tools/gen_bindings.py` (adapted from `oscar-soirey/Raven` `tools/bindgen`):
  windows, widgets, layouts, controls, themes, declarative XML UI, Raven Script,
  text editor, charts/plots, dialogs, fonts, textures, `RPainter`, springs,
  locale, and accessibility.
- Static C11 ABI verification (`python tools/fetch_raven.py --verify-abi`) that
  checks every generated function signature and struct field offset against
  `Raven.h` under `-std=c11 -Wall -Wextra -Werror`.
- Sans-IO bridges for XML/widget actions (`action_bind` / `poll_action`),
  timers (`timer_create` / `poll_timer`), diagnostics (`error_capture_enable` /
  `poll_error`), and canvas window events (`poll_event` + deterministic input
  injection).
- Optional 2D canvas renderer (`display_list.goose`, `shell.goose`): 48-byte
  zero-padding `DisplayCmd` batches (`submit_display_list`, `submit_display_cmds`,
  and packed 48-byte slice `submit_display_list_bytes`), fail-closed `RavenLimits`,
  rounded-clip mask caching, analytical Vulkan SPIR-V 1.0 fragment shaders
  (`g_gr_spv_image_uv`, `g_gr_spv_round_rect`, `g_gr_spv_grad_linear`,
  `g_gr_spv_grad_radial`, `g_gr_spv_shadow`) with pure-C11 fallbacks on
  Null/Metal, Gaussian blurred `CMD_SHADOW` with element-box
  `DL_FLAG_SHADOW_CUTOUT`, `DL_FLAG_RADII4` 4-corner and `DL_FLAG_RADII8`
  elliptical corner radii, 32-stop linear/radial/conic (`DL_FLAG_GRAD_CONIC`)
  `CMD_GRADIENT` with analytical 1px hard-stop and repeating wrap-seam
  antialiasing, geometric `CMD_PUSH_CLIP_PATH` (`inset`, `circle`, `ellipse`,
  and `nonzero`/`evenodd` `polygon` up to 32 vertices),
  `CMD_INSET_SHADOW`, 2D `CMD_PUSH_TRANSFORM` (including negative-scale UV and
  gradient flips), bounded offscreen `CMD_PUSH_LAYER` opacity/blur/color-matrix/
  `FilterOp` chains (including `FILTER_OP_DROP_SHADOW`), edge-clamped
  `LAYER_MODE_BACKDROP`, 16 W3C `LAYER_MODE_BLEND` (`mix-blend-mode`) modes, and
  2-phase `LAYER_MODE_ALPHA_MASK` (`CMD_MASK_CONTENT_SPLIT`) compositing, tinted
  `CMD_IMAGE_SUBRECT`, `window_scale`, framebuffer RGBA capture, and headless
  `GfxBackend.Null`.

## Quick start

```goose
import raven from "github.com/Lemon4ksan/goose-raven@v0.6.1";

fn main() {
    let cfg = raven::GfxConfig {
        backend:               raven::GfxBackend.Null,
        headless:              true,
        disable_render_thread: true,
    };
    assert(raven::gfx_init(cfg) == raven::GfxError.Ok);
    defer raven::gfx_shutdown();

    let xml = "<Window Title=\"Hi\" Width=\"480\" Height=\"320\"><VBox><Label Name=\"lbl\" Text=\"Hello\"/><Button Name=\"ok\" Text=\"Click\" OnClicked=\"go\"/></VBox></Window>";
    let win = raven::Rwindow_create_from_xml(xml);
    assert(win != raven::R_INVALID_ID);
    defer raven::Rwindow_destroy(win);

    assert(raven::action_bind("go"));
    let btn = raven::Rwidget_find(win, "ok");
    raven::Raction_fire("go", btn);

    var sender: u32 = raven::R_INVALID_ID;
    var name_buf: u8[64] = [0; 64];
    let n, ok = raven::poll_action(sender, name_buf[..]);
    assert(ok && n == 2);
}
```

## Package layout

- `raven.goose` / `raven.build`: package entry point, lifecycle, fonts,
  `measure_text`, textures, and C11 sidecar build configuration.
- `raw/constants.goose` / `raw/api.goose`: generated Raven v0.3.0 defines,
  enums, POD structs, and 1,206 `extern fn` declarations.
- `display_list.goose`: 48-byte `DisplayCmd`, `DisplayList`, `TextMetrics`,
  `RavenLimits`, `GfxError`, `CMD_*` constants, and `dl_push_*` builders.
- `shell.goose`: canvas windows, `DisplayList` submission, RGBA capture,
  clipboard, cursor, Sans-IO event/action/timer/error queues, and test input
  injection.
- `shim/raven_bridge.c` / `shim/raven_raw_gen.c` / `shim/raven_compositor.h` / `shim/raven_shaders_spv.h`:
  C11 dynamic loader, canvas bridge, compositor primitives, Vulkan SPIR-V shaders,
  and generated raw API trampoline.
- `tools/fetch_raven.py`: SHA-256 verified Raven v0.3.0 fetcher and
  `--verify-abi` checker.
- `tools/cparse.py` / `tools/gen_bindings.py`: Raven header parser and Goose
  binding generator (`--check` verified in CI).
- `tools/gen_shaders.py`: reproducible SPIR-V 1.0 fragment shader generator for
  `shim/raven_shaders_spv.h` (`just gen-shaders-check`).
- `examples/headless_ui_demo.goose`: standalone headless XML UI + 2D canvas demo.
- `tests/`: native `goose-lit` suites (`raven_test.goose`,
  `raven_raw_api_test.goose`).

## Verification

Fetch Raven v0.3.0, verify ABI and generated bindings, and run all checks:

```bash
python tools/fetch_raven.py --verify-abi
python tools/gen_bindings.py --check
python tools/gen_shaders.py --check
just license-check
just fmt-check
just check
just shims
just sloc
just crap
just test
just example
```

## License

`goose-raven` is licensed under the Apache License, Version 2.0. See
[LICENSE](LICENSE) and [NOTICE](NOTICE) for details.
