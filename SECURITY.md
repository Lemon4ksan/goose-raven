# Security policy

## Supported versions

`goose-raven` is in pre-1.0 development (`0.x`). Security fixes are applied to
the `main` branch and the latest tagged release recorded in `version.txt`.

## Reporting a vulnerability

Do not open public GitHub issues or pull requests for suspected
vulnerabilities. Report security bugs through [GitHub Private Vulnerability
Reporting](https://github.com/Lemon4ksan/goose-raven/security/advisories/new).

Include the affected file path, a minimal Goose reproducer, and the impact
class (for example, C11 FFI out-of-bounds read/write, slice length overflow,
handle use-after-free, or archive extraction traversal in `tools/fetch_raven.py`).
