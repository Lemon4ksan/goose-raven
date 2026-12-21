# goose-raven

<p>
  <a href="https://github.com/Lemon4ksan/goose-raven/actions/workflows/ci.yml"><img src="https://img.shields.io/github/actions/workflow/status/Lemon4ksan/goose-raven/ci.yml?branch=main&style=flat-square" alt="CI"></a>
  <a href="https://github.com/Lemon4ksan/goose-raven/releases"><img src="https://img.shields.io/github/v/release/Lemon4ksan/goose-raven?style=flat-square" alt="Release"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache%202.0-lightgrey.svg?style=flat-square" alt="License"></a>
  <a href="https://github.com/aardappel/goose"><img src="https://img.shields.io/badge/goose-v2026.5+-1f2328.svg?style=flat-square" alt="Goose"></a>
</p>

Standalone Goose bindings (`v0.6.1`, `namespace raven;`) for the [Raven](https://github.com/oscar-soirey/Raven) `v0.3.0` C GUI/2D library: auto-generated coverage of 1,206 functions, 81 enums, and 13 POD structs, paired with a 48-byte `DisplayList` GPU canvas and Sans-IO event/action/timer queues.

Loads `raven.dll` / `libraven.so` / `libraven.dylib` dynamically at runtime (explicit path, `RAVEN_LIB_PATH`, executable dir, `vendor/raven/`, or OS search path) with zero link-time SDK dependencies.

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

## Capabilities

- Auto-generated full C API (`raw/constants.goose`, `raw/api.goose`, `shim/raven_raw_gen.c`) verified statically against `Raven.h` (`tools/fetch_raven.py --verify-abi`).
- 2D canvas renderer (`display_list.goose`, `shell.goose`): 48-byte zero-padding `DisplayCmd` batches, `RavenLimits`, 5 Vulkan SPIR-V 1.0 fragment shaders (with C11 fallbacks on Null/Metal), rounded/elliptical radii, 32-stop linear/radial/conic gradients, shadows, clip paths, transforms, offscreen opacity/blur/filter layers, backdrop filters, 16 W3C blend modes, alpha masks, RGBA capture, and headless `GfxBackend.Null`.
- Sans-IO queues for actions, timers, error capture, and window events with deterministic input injection.

## Verification

```bash
python tools/fetch_raven.py --verify-abi
python tools/gen_bindings.py --check
python tools/gen_shaders.py --check
just license-check
just fmt-check
just check
just shims
just test
just example
```

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
