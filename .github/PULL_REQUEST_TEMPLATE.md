## Description

Provide a concise summary of the change and its rationale. Link any related
issues or Raven C API headers below.

Fixes # (issue)

## Type of change

- [ ] Bug fix (non-breaking change which fixes an issue)
- [ ] New feature (non-breaking change which adds functionality)
- [ ] Breaking change (fix or feature that breaks backwards compatibility)
- [ ] Performance improvement
- [ ] Refactoring (no functional changes)
- [ ] Documentation update

## Checklist

- [ ] Typecheck passes (`just check`)
- [ ] C11 shims compile cleanly under `-std=c11 -O2 -Wall -Wextra -Werror` (`just shims`)
- [ ] Raven ABI and generated bindings match `Raven.h` (`python tools/fetch_raven.py --verify-abi` and `python tools/gen_bindings.py --check`)
- [ ] Native LIT suites pass (`just test`)
- [ ] Static quality gates pass (`goose-lit sloc . --smells --include-tests` reports 0 smells and `goose-lit crap . --threshold 25.0` reports 0 panic hazards)
- [ ] Modified `.goose` files are formatted (`just fmt-check`) and Python tools pass `ruff check tools/`
- [ ] Commits follow Conventional Commits (`feat:`, `fix:`, `refactor:`, `perf:`, `chore:`) with a linear Git history
- [ ] SPDX Apache-2.0 and Copyright headers are present in all source files (`python tools/licensing.py --check`)

## How has this been tested?

```bash
python tools/fetch_raven.py --verify-abi
python tools/gen_bindings.py --check
just check
just shims
just test
python tools/licensing.py --check
```
