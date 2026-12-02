# Contributing to goose-raven

This document covers architectural invariants, binding regeneration, and
verification workflows for `goose-raven`.

## Architectural invariants

1. Keep `goose-raven` general-purpose with zero application- or browser-specific
   chrome baked into the package.
2. Keep C11 shims free of link-time Raven SDK header dependencies. Load Raven
   dynamically (`raven.dll` on Windows, `libraven.so` on Linux,
   `libraven.dylib` on macOS) and fail closed when Raven or a symbol is absent.
3. Never hand-edit generated files (`raw/constants.goose`, `raw/api.goose`,
   `shim/raven_raw_gen.c`). Update `tools/gen_bindings.py` or `tools/cparse.py`
   and run `python tools/gen_bindings.py`.
4. Keep every C translation unit in `shim/` compiling with zero warnings under
   `-std=c11 -O2 -Wall -Wextra -Werror` on both GCC and Clang, and passing
   `python tools/fetch_raven.py --verify-abi`.
5. Validate every slice, pixel buffer dimension, clip depth, and generational
   handle at the FFI boundary before crossing into Raven.

## Prerequisites

- Goose compiler `v2026.4+` on `PATH`.
- GCC 14+ (MinGW-w64 on Windows, native GCC on Linux) or Clang 18+.
- `goose-lit v0.1.0+` on `PATH`.
- Python 3.10+ and Ruff for `tools/`.
- `just` (optional) for running recipes from [`justfile`](justfile).

## Local pre-commit hook

Enable the repository pre-commit hook once per clone:

```bash
git config core.hooksPath .githooks
```

## Verification checklist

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
