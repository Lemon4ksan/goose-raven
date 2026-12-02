# Agent instructions for goose-raven

Compact architecture and workflow rules for working in `goose-raven`.

## Module map

- [`raven.goose`](raven.goose) and [`raven.build`](raven.build): package entry (`namespace raven`) and C11 sidecar build compiling `shim/raven_bridge.c` and `shim/raven_raw_gen.c`.
- [`raw/constants.goose`](raw/constants.goose) and [`raw/api.goose`](raw/api.goose): auto-generated Raven v0.3.0 defines, 81 enums, 13 POD structs, and 1,206 `extern fn` bindings.
- [`display_list.goose`](display_list.goose): 48-byte zero-padding `DisplayCmd`, `DisplayList`, `TextMetrics`, `RavenLimits`, `GfxError`, and `dl_push_*` builders.
- [`shell.goose`](shell.goose): canvas windows, `DisplayList` submission, RGBA framebuffer capture, clipboard, cursor, Sans-IO event/action/timer/error queues, and deterministic test input injection.
- [`shim/raven_bridge.c`](shim/raven_bridge.c) and [`shim/raven_raw_gen.c`](shim/raven_raw_gen.c): C11 dynamic loader (`LoadLibraryA`/`dlopen`) with zero link-time SDK headers, shared library generation tracking, rounded-clip mask caching, and generated raw trampolines.
- [`tools/cparse.py`](tools/cparse.py) and [`tools/gen_bindings.py`](tools/gen_bindings.py): Raven C header parser (adapted from `oscar-soirey/Raven`) and Goose binding generator.
- [`tools/fetch_raven.py`](tools/fetch_raven.py): SHA-256 verified Raven v0.3.0 fetcher and `--verify-abi` checker.
- [`tools/licensing.py`](tools/licensing.py): Apache-2.0 SPDX header validator.
- `tests/`: 2 native LIT suites (`raven_test.goose`, `raven_raw_api_test.goose`).
- `examples/headless_ui_demo.goose`: standalone headless XML UI + 2D canvas demo.

## Key invariants

1. Never edit `raw/constants.goose`, `raw/api.goose`, or `shim/raven_raw_gen.c` by hand; update `tools/gen_bindings.py` and run `python tools/gen_bindings.py`.
2. Keep `goose-raven` general-purpose (no browser chrome or app-specific UI widgets baked into `shell.goose` or `shim/raven_bridge.c`).
3. Keep `shim/*.c` warning-free under `-std=c11 -O2 -Wall -Wextra -Werror` on both GCC and Clang with zero external Raven headers, and passing `python tools/fetch_raven.py --verify-abi`.
4. Keep `-mstackrealign` in `c_flags_cc_windows` only (never in cross-platform `c_flags_cc`, as Apple Silicon `clang` rejects x86-only flags).
5. Keep `goose-lit sloc . --smells --include-tests` at 0 smells, `goose-lit crap . --threshold 25.0` at 0 panic hazards, `ruff check tools/` clean, and Apache-2.0 SPDX headers on all source files (`python tools/licensing.py --check`).

## Verification commands

```bash
python tools/fetch_raven.py --verify-abi
python tools/gen_bindings.py --check
just license-check
just lint
just fmt-check
just check
just shims
just sloc
just crap
just test
just example
```
