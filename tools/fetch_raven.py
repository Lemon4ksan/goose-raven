#!/usr/bin/env python3

# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 Lemon4ksan

"""Fetch and SHA-256 verify pinned oscar-soirey/Raven v0.3.0 shared binaries,
and optionally compile-check shim/raven_bridge.c against Raven.h."""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import platform
import shutil
import subprocess
import sys
import tarfile
import tempfile
import urllib.request
import zipfile
from pathlib import Path, PureWindowsPath

RAVEN_VERSION = "v0.3.0"
RELEASE_BASE = f"https://github.com/oscar-soirey/Raven/releases/download/{RAVEN_VERSION}"

# Pinned official SHA-256 digests from Raven v0.3.0 SHA256SUMS.txt.
ASSETS: dict[str, tuple[str, str]] = {
    "windows": (
        "raven-windows-mingw-x64-shared.zip",
        "65f2b2ef679065e0b8318efc22769aba459b06ded5e8723e1071eddd8f4c80b5",
    ),
    "linux": (
        "raven-linux-x64-shared.tar.gz",
        "67514ceee217454cf3805d07336dc51e85d49e680503412fafd9fc560078f8ca",
    ),
    "macos": (
        "raven-macos-universal-shared.tar.gz",
        "9820bbd824aa380d70766d783043afd1c4afa4ae6cc91181fce26c712d2de5c5",
    ),
}

LIB_CANDIDATES: dict[str, tuple[str, ...]] = {
    "windows": ("raven.dll", "libraven.dll"),
    "linux": ("libraven.so",),
    "macos": ("libraven.dylib",),
}


def detect_platform() -> str:
    sys_name = platform.system().lower()
    if sys_name.startswith("win"):
        return "windows"
    if sys_name == "darwin":
        return "macos"
    return "linux"


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        while True:
            chunk = f.read(1 << 20)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest().lower()


def _validate_raw_member_path(member_name: str) -> None:
    if member_name.startswith(("/", "\\")):
        raise ValueError(f"Unsafe absolute archive entry: {member_name}")
    win_path = PureWindowsPath(member_name)
    if win_path.drive or win_path.is_absolute():
        raise ValueError(f"Unsafe drive/absolute archive entry: {member_name}")
    norm = member_name.replace("\\", "/")
    if ".." in norm.split("/"):
        raise ValueError(f"Unsafe traversal archive entry: {member_name}")


def _safe_target(dest_root: Path, member_name: str) -> Path:
    _validate_raw_member_path(member_name)
    rel = Path(member_name)
    if rel.is_absolute() or ".." in rel.parts:
        raise ValueError(f"Unsafe archive entry path: {member_name}")
    target = (dest_root / rel).resolve()
    dest_resolved = dest_root.resolve()
    if target != dest_resolved and dest_resolved not in target.parents:
        raise ValueError(f"Archive entry escapes destination: {member_name}")
    return target


def _strip_common_root(names: list[str]) -> str:
    roots: set[str] = set()
    for name in names:
        parts = Path(name).parts
        if not parts:
            continue
        roots.add(parts[0])
        if len(roots) > 1:
            return ""
    if len(roots) == 1:
        only = next(iter(roots))
        if only in ("", ".", ".."):
            return ""
        if all(len(Path(n).parts) > 1 or n.rstrip("/") == only for n in names if Path(n).parts):
            return only
    return ""


def _rel_without_root(member_name: str, strip_root: str) -> str:
    parts = Path(member_name).parts
    if strip_root and parts and parts[0] == strip_root:
        parts = parts[1:]
    if not parts:
        return ""
    return str(Path(*parts))


def extract_archive(archive: Path, dest: Path) -> None:
    dest.mkdir(parents=True, exist_ok=True)
    if archive.suffix == ".zip":
        with zipfile.ZipFile(archive, "r") as zf:
            infos = zf.infolist()
            for info in infos:
                _validate_raw_member_path(info.filename)
            strip_root = _strip_common_root([i.filename for i in infos])
            for info in infos:
                rel = _rel_without_root(info.filename, strip_root)
                if not rel:
                    continue
                target = _safe_target(dest, rel)
                if info.is_dir():
                    target.mkdir(parents=True, exist_ok=True)
                    continue
                target.parent.mkdir(parents=True, exist_ok=True)
                with zf.open(info, "r") as src, target.open("wb") as dst:
                    shutil.copyfileobj(src, dst)
        return

    with tarfile.open(archive, "r:gz") as tf:
        members = tf.getmembers()
        for member in members:
            _validate_raw_member_path(member.name)
            if member.islnk():
                raise ValueError(f"Unsupported hardlink in archive: {member.name} -> {member.linkname}")
        strip_root = _strip_common_root([m.name for m in members])
        for member in members:
            if not (member.isfile() or member.isdir() or member.issym()):
                continue
            rel = _rel_without_root(member.name, strip_root)
            if not rel:
                continue
            target = _safe_target(dest, rel)
            if member.isdir():
                target.mkdir(parents=True, exist_ok=True)
                continue
            if member.issym():
                if member.linkname.startswith(("/", "\\")) or PureWindowsPath(member.linkname).drive:
                    raise ValueError(f"Unsafe absolute symlink in archive: {member.name} -> {member.linkname}")
                link_target = (target.parent / member.linkname).resolve()
                if dest.resolve() not in link_target.parents and link_target != dest.resolve():
                    raise ValueError(f"Unsafe symlink in archive: {member.name} -> {member.linkname}")
                target.parent.mkdir(parents=True, exist_ok=True)
                if target.exists() or target.is_symlink():
                    target.unlink()
                os.symlink(member.linkname, target)
                continue
            target.parent.mkdir(parents=True, exist_ok=True)
            src = tf.extractfile(member)
            if src is None:
                continue
            with src, target.open("wb") as dst:
                shutil.copyfileobj(src, dst)
            if os.name != "nt" and member.mode:
                os.chmod(target, member.mode & 0o777)


def find_shared_lib(vendor_dir: Path, plat: str) -> Path | None:
    names = LIB_CANDIDATES[plat]
    for sub in ("bin", "lib", "."):
        for name in names:
            cand = vendor_dir / sub / name
            if cand.is_file():
                return cand
    for name in names:
        for cand in sorted(vendor_dir.rglob(name)):
            if cand.is_file():
                return cand
    return None


def find_include_dir(vendor_dir: Path) -> Path | None:
    direct = vendor_dir / "include" / "Raven.h"
    if direct.is_file():
        return direct.parent
    for cand in sorted(vendor_dir.rglob("Raven.h")):
        if cand.is_file():
            return cand.parent
    return None


def ensure_raven(repo_root: Path, plat: str, force: bool) -> Path:
    asset_name, expected_sha = ASSETS[plat]
    vendor_dir = repo_root / "vendor" / "raven"
    stamp_path = vendor_dir / ".raven-stamp.json"

    if not force and stamp_path.is_file():
        try:
            stamp = json.loads(stamp_path.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            stamp = {}
        if (
            stamp.get("version") == RAVEN_VERSION
            and stamp.get("platform") == plat
            and stamp.get("sha256") == expected_sha
            and find_shared_lib(vendor_dir, plat) is not None
        ):
            return vendor_dir

    url = f"{RELEASE_BASE}/{asset_name}"
    with tempfile.TemporaryDirectory(prefix="goose_raven_") as tmp:
        tmp_archive = Path(tmp) / asset_name
        req = urllib.request.Request(url, headers={"User-Agent": "goose-raven-fetch/0.1"})
        with urllib.request.urlopen(req, timeout=120) as resp, tmp_archive.open("wb") as out:
            shutil.copyfileobj(resp, out)

        actual_sha = sha256_file(tmp_archive)
        if actual_sha != expected_sha:
            raise RuntimeError(
                f"SHA-256 mismatch for {asset_name}: expected {expected_sha}, got {actual_sha}"
            )

        if vendor_dir.exists():
            shutil.rmtree(vendor_dir)
        extract_archive(tmp_archive, vendor_dir)

    stamp_data = {
        "version": RAVEN_VERSION,
        "platform": plat,
        "asset": asset_name,
        "sha256": expected_sha,
    }
    stamp_path.write_text(json.dumps(stamp_data, indent=2) + "\n", encoding="utf-8")
    return vendor_dir


def verify_abi(repo_root: Path, vendor_dir: Path) -> int:
    include_dir = find_include_dir(vendor_dir)
    if include_dir is None:
        print(f"error: Raven.h not found under {vendor_dir}", file=sys.stderr)
        return 1
    shims = [repo_root / "shim" / "raven_bridge.c", repo_root / "shim" / "raven_raw_gen.c"]
    cc = os.environ.get("CC") or os.environ.get("GOOSE_CC") or "gcc"
    for shim in shims:
        if not shim.is_file():
            print(f"error: {shim} does not exist", file=sys.stderr)
            return 1
        cmd = [
            cc,
            "-std=c11",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-fsyntax-only",
            "-DGOOSE_RAVEN_ABI_CHECK",
            f"-I{include_dir}",
            str(shim),
        ]
        res = subprocess.run(cmd, cwd=str(repo_root), check=False)
        if res.returncode != 0:
            return res.returncode
        print(f"ABI check OK: {shim.relative_to(repo_root)} matches {include_dir / 'Raven.h'}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description="Fetch Raven v0.3.0 shared SDK and verify bridge ABI.")
    ap.add_argument("--platform", choices=("windows", "linux", "macos"), default=detect_platform())
    ap.add_argument("--force", action="store_true", help="Re-download and re-extract vendor/raven/")
    ap.add_argument("--print-lib", action="store_true", help="Print resolved shared library path")
    ap.add_argument(
        "--raven-dir",
        type=Path,
        default=None,
        help="Use an existing local Raven v0.3.0 SDK directory instead of downloading",
    )
    ap.add_argument(
        "--verify-abi",
        action="store_true",
        help="Compile-check shim/raven_bridge.c against Raven.h",
    )
    args = ap.parse_args()

    repo_root = Path(__file__).resolve().parent.parent
    if args.raven_dir is not None:
        vendor_dir = args.raven_dir.resolve()
    else:
        vendor_dir = ensure_raven(repo_root, args.platform, args.force)

    if args.verify_abi:
        return verify_abi(repo_root, vendor_dir)

    lib_path = find_shared_lib(vendor_dir, args.platform)
    if lib_path is None:
        print(f"error: shared library not found in {vendor_dir}", file=sys.stderr)
        return 1

    if args.print_lib:
        print(lib_path)
    else:
        print(f"Raven {RAVEN_VERSION} ready at {vendor_dir} ({lib_path.name})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
