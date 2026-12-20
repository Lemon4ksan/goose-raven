# Agent instructions for goose-raven

Compact architecture and workflow rules for working in `goose-raven`.

## Module map

- [`raven.goose`](raven.goose) and [`raven.build`](raven.build): package entry (`namespace raven`) and C11 sidecar build compiling `shim/raven_bridge.c` and `shim/raven_raw_gen.c`; `exclude = ["vendor", "tools", "tests", "examples", "scratch"]`.
- [`raw/constants.goose`](raw/constants.goose) and [`raw/api.goose`](raw/api.goose): auto-generated Raven v0.3.0 defines, 81 enums, 13 POD structs, and 1,206 `extern fn` bindings.
- [`display_list.goose`](display_list.goose): 48-byte zero-padding `DisplayCmd`, `DisplayList`, `TextMetrics`, `RavenLimits`, `GfxError`, and `dl_push_*` builders.
- [`shell.goose`](shell.goose): canvas windows, `DisplayList` submission, RGBA framebuffer capture, clipboard, cursor, Sans-IO event/action/timer/error queues, and deterministic test input injection.
- [`shim/raven_bridge.c`](shim/raven_bridge.c), [`shim/raven_compositor.h`](shim/raven_compositor.h), [`shim/raven_shaders_spv.h`](shim/raven_shaders_spv.h), and [`shim/raven_raw_gen.c`](shim/raven_raw_gen.c): C11 dynamic loader (`LoadLibraryA`/`dlopen`) with zero link-time SDK headers, compositor helpers, precompiled SPIR-V 1.0 shaders, and generated raw trampolines.
- [`tools/cparse.py`](tools/cparse.py), [`tools/gen_bindings.py`](tools/gen_bindings.py), and [`tools/gen_shaders.py`](tools/gen_shaders.py): Raven C header parser, Goose binding generator, and SPIR-V generator.
- [`tools/fetch_raven.py`](tools/fetch_raven.py): SHA-256 verified Raven v0.3.0 fetcher and `--verify-abi` checker.
- [`tools/licensing.py`](tools/licensing.py) and [`tools/logbook.py`](tools/logbook.py): Apache-2.0 SPDX header validator and `docs/internals.md` generator/checker.
- [`docs/architecture.md`](docs/architecture.md) and [`docs/internals.md`](docs/internals.md): NO-SLICE rationale, known risks, and generated logbook index.
- `tests/`: 2 native LIT suites (`raven_test.goose`, `raven_raw_api_test.goose`).
- `examples/headless_ui_demo.goose`: standalone headless XML UI + 2D canvas demo.

No parallel vertical slice exists here: `display_list.goose` already owns the 48-byte flat IR and `shell.goose` exposes polled event/action/timer/error rings with zero Goose globals.

## Key invariants

1. Never edit `raw/constants.goose`, `raw/api.goose`, or `shim/raven_raw_gen.c` by hand; update `tools/gen_bindings.py` and run `python tools/gen_bindings.py`.
2. Keep `goose-raven` general-purpose (no browser chrome or app-specific UI widgets baked into `shell.goose` or `shim/raven_bridge.c`).
3. Keep `shim/*.c` warning-free under `-std=c11 -O2 -Wall -Wextra -Werror` on both GCC and Clang with zero external Raven headers, and passing `python tools/fetch_raven.py --verify-abi`.
4. Keep `-mstackrealign` in `c_flags_cc_windows` only (never in cross-platform `c_flags_cc`, as Apple Silicon `clang` rejects x86-only flags).
5. Keep `goose-lit sloc . --smells --include-tests` at 0 smells, `goose-lit crap . --threshold 25.0` at 0 panic hazards, `ruff check tools/` clean, `python tools/logbook.py --check` clean, and Apache-2.0 SPDX headers on all source files (`python tools/licensing.py --check`).

## Logbook annotation contract

- Tags in `.goose`/`.c`/`.h`: `// Defense(<class>):`, `// Invariant(<ref>):`, `// Quirk(<peer/OS>):` with reason >= 15 chars and `Cost:` (or `Without this:`/`If removed:`/`Removing:`) clause >= 15 chars.
- ASCII diagrams must start in lines 1-80 using titled `// === <title> ===` fences.
- No Go-style `if/else` narration, no AI buzzwords, no `TODO`/`FIXME`/`HACK`/`XXX`.
- After editing annotations, run `just logbook` and verify `just logbook-check`.

## Known traps and latent risks

- **Aliased flag bit 2**: `DL_FLAG_GRAD_RADIAL` and `DL_FLAG_SHADOW_CUTOUT` both equal `4` (`display_list.goose:50,53`, `shim/raven_bridge.c:138,141`). Decode only inside opcode-gated paths (`CMD_GRADIENT` at `shim/raven_compositor.h:1962`, `CMD_SHADOW` at `shim/raven_compositor.h:1465`).
- **Single-threaded C globals**: `g_gfx`, `g_lib_gen`, `g_slot_gen`, and `g_win32_user` in `shim/raven_bridge.c` have no mutex locks.
- **Win32 COM init**: WIC loader caches `ole32.dll` procs in function-static variables and calls `CoInitializeEx(NULL, 0)` once without `CoUninitialize`.
- **Pre-commit scope**: `.githooks/pre-commit` typechecks `raven.goose`, `tests/*.goose`, and `examples/*.goose`; new top-level dirs are not typechecked by the hook.
- **Test skips**: `tests/raven_raw_api_test.goose` and `tests/raven_test.goose` call `lit::skip(...)` when Raven lib, Vulkan, hidden window, or capture support is absent.
- **Temp shim objects**: `just shims` uses `mktemp -d` / GUID temp dir; override with `SHIM_TMPDIR` if inspecting `.o` files.
- **No `sloc` baseline file**: `.litconfig` does not pin `.lit/sloc-baseline`.

## Agent rules

- Do not rename existing public APIs without explicit user approval.
- Do not delete existing test files until consolidated replacement suites pass.
- Do not silence or hide `SKIP`s; report missing runtime deps explicitly.
- Do not modify unrelated files or silently fix out-of-scope latent bugs; flag them.
- For heavy builds/tests, offload via `laptop-run` after checking `laptop-run --status` (`-j 4` max on shared runs; `-j 2` if other Goose PIDs are active).

## Verification commands

```bash
python tools/fetch_raven.py --verify-abi
python tools/gen_bindings.py --check
just gen-shaders-check
just license-check
just logbook-check
just lint
just fmt-check
just check
just shims
just sloc
just crap
just test
just example
```
