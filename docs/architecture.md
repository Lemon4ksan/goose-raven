# Architecture

`goose-raven` wraps Raven v0.3.0 with two layers: an auto-generated raw C API
binding (`raw/constants.goose`, `raw/api.goose`, `shim/raven_raw_gen.c`) and a
handwritten 2D canvas plus Sans-IO event layer (`display_list.goose`,
`shell.goose`, `shim/raven_bridge.c`, `shim/raven_compositor.h`).

## Why no parallel slice was added

The repo already implements a flat zero-copy IR and polled event queues, so a
second parallel slice would duplicate existing production structures:

- `display_list.goose` defines the 48-byte zero-padding `DisplayCmd` record and
  `text_buf` sideband arena (19 `CMD_*` opcodes, layout verified by
  `_Static_assert` in `shim/raven_bridge.c`).
- `shim/raven_bridge.c` converts Raven callbacks (`on_raven_action`,
  `on_raven_timer`, `on_raven_error`, and window/canvas callbacks) into bounded
  ring buffers polled through `shell.goose`.
- Goose production modules carry zero mutable globals.

## Known structural notes

- **Aliased flag bit 2**: `DL_FLAG_GRAD_RADIAL` and `DL_FLAG_SHADOW_CUTOUT`
  both equal `4` in `display_list.goose` and `shim/raven_bridge.c`. Dispatch in
  `shim/raven_compositor.h` checks `DisplayCmd.kind` before decoding, so
  `CMD_GRADIENT` and `CMD_SHADOW` do not collide today, but flag-only helpers
  must inspect `kind`.
- **Single-threaded C state**: `g_gfx`, `g_lib_gen`, and `g_slot_gen` in
  `shim/raven_bridge.c` have no mutex protection. Callers must serialize bridge
  and callback access on one owner thread.
- **Process-wide COM init**: the Windows WIC loader caches `ole32.dll` procs in
  function-static variables and calls `CoInitializeEx(NULL, 0)` once without a
  matching `CoUninitialize`.
- **Test skips**: `tests/raven_raw_api_test.goose` and `tests/raven_test.goose`
  call `lit::skip(...)` when the Raven shared library, Vulkan backend, hidden
  window, or capture support is unavailable.

## Source logbook

Generated invariant, defense, and quirk annotations live in
[internals.md](internals.md) and are validated via `python tools/logbook.py --check`.
