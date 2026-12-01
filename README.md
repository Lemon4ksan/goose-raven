# goose-raven

Standalone Goose graphics, typography, texture, windowing, and Sans-IO event
package (`namespace raven;`) dynamically backed by Raven v0.3.0
(`raven.dll` / `libraven.so` / `libraven.dylib`).

## Features

- Zero link-time SDK dependency: discovers and loads Raven v0.3.0 at runtime
  from an explicit path, `RAVEN_LIB_PATH`, the executable directory,
  `vendor/raven/`, or the OS shared library search path.
- Standalone 48-byte zero-padding `DisplayCmd` and `DisplayList` C-ABI layout
  (`display_list.goose`) verified by `_Static_assert` in `shim/raven_bridge.c`.
- Fail-closed `RavenLimits` enforcement on command counts, UTF-8 text buffer
  bytes, clip nesting depth (max 64), and RGBA pixel dimensions (max 64 MiB).
- Window management (canvas, custom header, browser chrome), clipboard,
  cursor control, framebuffer RGBA capture, rounded-clip mask caching,
  Sans-IO event ring polling, and deterministic test input injection.
- Headless `GfxBackend.Null` support and pure-Goose `estimate_text_metrics_fallback`.

## Package layout

- `raven.goose` / `raven.build`: package entry point, lifecycle, fonts,
  `measure_text`, textures, and C11 sidecar build configuration.
- `display_list.goose`: `DisplayCmd`, `DisplayList`, `TextMetrics`,
  `RavenLimits`, `GfxError`, `CMD_*` constants, and `dl_push_*` builders.
- `shell.goose`: `GfxWindow`, `GfxEvent`, `submit_display_list`,
  `capture_window_rgba`, `poll_event`, clipboard, cursor, and input injection.
- `shim/raven_bridge.c`: C11 dynamic loader for all 82 pinned Raven v0.3.0
  symbols with static ABI verification under `-DGOOSE_RAVEN_ABI_CHECK`.
- `tools/fetch_raven.py`: SHA-256 verified Raven v0.3.0 fetcher and
  `--verify-abi` checker.
- `tests/raven_test.goose`: `goose-lit` verification suite.

## Usage

```goose
import raven from "../goose-raven";
```

Fetch Raven v0.3.0 and verify the bridge ABI against `Raven.h`:

```bash
python tools/fetch_raven.py --verify-abi
```

Run checks and tests:

```bash
goose format --check .
goose check raven.goose
goose-lit sloc . --smells
goose-lit tests/raven_test.goose
```

## License

Apache-2.0. See [LICENSE](LICENSE).
