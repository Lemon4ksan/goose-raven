# Task runner recipes for goose-raven

set windows-shell := ["powershell.exe", "-NoLogo", "-ExecutionPolicy", "Bypass", "-Command"]

# List available recipes
default:
    @just --list

# Typecheck package entry, example, and test suites
check target=".":
    goose check raven.goose
    goose check examples/headless_ui_demo.goose
    goose-lit check "{{ target }}"

# Run LIT test suites
test pattern="tests":
    goose-lit "{{ pattern }}"

# Run static complexity radar
crap target="." threshold="25.0":
    goose-lit crap "{{ target }}" --threshold {{ threshold }}

# Run SLOC and Goose-native smell scan
sloc target=".":
    goose-lit sloc "{{ target }}" --smells --include-tests

# Format all Goose source files
fmt:
    goose format .
    goose format examples/headless_ui_demo.goose

# Verify Goose source formatting without modifying files
fmt-check:
    goose format --check .
    goose format --check examples/headless_ui_demo.goose

# Verify Apache-2.0 SPDX license headers
license-check:
    python tools/licensing.py --check

# Fetch pinned Raven v0.3.0 shared binary
fetch-raven:
    python tools/fetch_raven.py

# Verify C11 shims ABI against vendor/raven/include/Raven.h
verify-abi:
    python tools/fetch_raven.py --verify-abi

# Regenerate raw Raven bindings and C11 trampoline from Raven.h
gen-bindings:
    python tools/gen_bindings.py

# Verify generated raw Raven bindings are up to date
gen-bindings-check:
    python tools/gen_bindings.py --check

# Regenerate precompiled SPIR-V 1.0 Vulkan fragment shaders
gen-shaders:
    python tools/gen_shaders.py

# Verify precompiled SPIR-V 1.0 shaders are up to date
gen-shaders-check:
    python tools/gen_shaders.py --check

# Lint Python tooling with Ruff
lint:
    ruff check tools/

# Build and run the standalone headless XML UI + canvas example
[unix]
example:
    mkdir -p bin
    goose build --cc gcc -O2 -o bin/headless_ui_demo examples/headless_ui_demo.goose
    ./bin/headless_ui_demo

[windows]
example:
    New-Item -ItemType Directory -Force bin | Out-Null
    goose build --cc gcc -O2 -o bin/headless_ui_demo.exe examples/headless_ui_demo.goose
    .\bin\headless_ui_demo.exe

# Compile all C11 bridge shims with strict warning flags
[unix]
shims:
    for f in shim/raven_bridge.c shim/raven_raw_gen.c; do \
        gcc -std=c11 -O2 -Wall -Wextra -Werror -c "$f" -o /tmp/goose_raven_shim.o; \
    done
    rm -f /tmp/goose_raven_shim.o

[windows]
shims:
    foreach ($f in @('shim/raven_bridge.c','shim/raven_raw_gen.c')) { gcc -std=c11 -O2 -Wall -Wextra -Werror -c $f -o "$env:TEMP\goose_raven_shim.o"; if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE } }
    Remove-Item -Force -ErrorAction SilentlyContinue "$env:TEMP\goose_raven_shim.o"
