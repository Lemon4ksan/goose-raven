# Task runner recipes for goose-raven

set windows-shell := ["powershell.exe", "-NoLogo", "-ExecutionPolicy", "Bypass", "-Command"]

# List available recipes
default:
    @just --list

# Typecheck package entry and test suites
check target=".":
    goose check raven.goose
    goose-lit check "{{ target }}"

# Run LIT test suites
test pattern="tests":
    goose-lit "{{ pattern }}"

# Run static complexity radar
crap target="." threshold="25.0":
    goose-lit crap "{{ target }}" --threshold {{ threshold }}

# Run SLOC and Goose-native smell scan
smells target=".":
    goose-lit sloc "{{ target }}" --smells

# Format all Goose source files
fmt:
    goose format .

# Verify Goose source formatting without modifying files
fmt-check:
    goose format --check .

# Fetch pinned Raven v0.3.0 shared binary
fetch-raven:
    python tools/fetch_raven.py

# Verify shim/raven_bridge.c ABI against vendor/raven/include/Raven.h
verify-abi:
    python tools/fetch_raven.py --verify-abi

# Lint Python tooling with Ruff
lint:
    ruff check tools/

# Compile C11 Raven bridge shim with strict warning flags
[unix]
shims:
    gcc -std=c11 -O2 -Wall -Wextra -Werror -c shim/raven_bridge.c -o /tmp/goose_raven_bridge.o
    rm -f /tmp/goose_raven_bridge.o

[windows]
shims:
    gcc -std=c11 -O2 -Wall -Wextra -Werror -c shim/raven_bridge.c -o "$env:TEMP\goose_raven_bridge.o"
    Remove-Item -Force -ErrorAction SilentlyContinue "$env:TEMP\goose_raven_bridge.o"
