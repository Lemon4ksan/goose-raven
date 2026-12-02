#!/usr/bin/env python3

# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 Lemon4ksan
#
# Adapted from oscar-soirey/Raven (tools/bindgen/cparse.py), licensed under the
# Apache License, Version 2.0.

"""Parse public Raven C headers (`include/Raven.h` and `include/raven/*.h`)
into plain Python data structures for Goose binding generation."""

from __future__ import annotations

import os
import re
from typing import Any

# C-only headers (writing a rendering backend, sharing the Vulkan device, Emscripten).
SKIPPED_HEADERS = ("raven_vulkan.h", "raven_backend.h", "raven_emscripten.h")


class Param:
    def __init__(self, ctype: str, name: str) -> None:
        self.ctype = ctype
        self.name = name

    def __repr__(self) -> str:
        return f"{self.ctype} {self.name}"


class Function:
    def __init__(
        self,
        name: str,
        ret: str,
        params: list[Param],
        doc: str,
        header: str,
    ) -> None:
        self.name = name
        self.ret = ret
        self.params = params
        self.doc = doc
        self.header = header


class Callback:
    def __init__(
        self,
        name: str,
        ret: str,
        params: list[Param],
        doc: str,
    ) -> None:
        self.name = name
        self.ret = ret
        self.params = params
        self.doc = doc


class Enum:
    def __init__(
        self,
        name: str,
        items: list[tuple[str, int, str]],
        doc: str,
    ) -> None:
        self.name = name
        self.items = items
        self.doc = doc
        self.flags = (
            len(items) > 0
            and all(
                v == 0
                or (v & (v - 1)) == 0
                or n.endswith(("_ALL", "_ALL_BUTTONS", "_DEFAULT"))
                for n, v, _ in items
            )
            and any(v not in (0, 1) and (v & (v - 1)) == 0 for _, v, _ in items)
            and items[0][1] < 0x40
        )


class Field:
    def __init__(self, ctype: str, name: str, array: int, doc: str) -> None:
        self.ctype = ctype
        self.name = name
        self.array = array
        self.doc = doc


class Struct:
    def __init__(self, name: str, fields: list[Field], doc: str) -> None:
        self.name = name
        self.fields = fields
        self.doc = doc


class Api:
    def __init__(self) -> None:
        self.enums: list[Enum] = []
        self.structs: list[Struct] = []
        self.opaque: list[str] = []
        self.callbacks: list[Callback] = []
        self.functions: list[Function] = []
        self.defines: list[tuple[str, str, Any]] = []
        self.version: str = "0.0"

    def enum(self, name: str) -> Enum | None:
        for e in self.enums:
            if e.name == name:
                return e
        return None

    def struct(self, name: str) -> Struct | None:
        for s in self.structs:
            if s.name == name:
                return s
        return None

    def callback(self, name: str) -> Callback | None:
        for c in self.callbacks:
            if c.name == name:
                return c
        return None


def clean_doc(comment: str) -> str:
    """Strip /** ... */ comment framing into clean lines."""
    if not comment:
        return ""
    body = comment.strip()
    body = re.sub(r"^/\*+", "", body)
    body = re.sub(r"\*+/$", "", body)
    lines = []
    for line in body.split("\n"):
        line = re.sub(r"^\s*\*? ?", "", line.rstrip())
        lines.append(line)
    text = "\n".join(lines).strip()
    return text.replace("@brief ", "")


def normalize_type(text: str) -> str:
    text = re.sub(r"\s+", " ", text.strip())
    text = re.sub(r"\s*\*\s*", "*", text)
    return text.replace("* const", "*const")


def split_params(text: str) -> list[Param]:
    text = text.strip()
    if text in ("", "void"):
        return []
    params: list[Param] = []
    for part in text.split(","):
        part = part.strip()
        match = re.match(r"^(.*?)([A-Za-z_][A-Za-z0-9_]*)$", part)
        if not match:
            raise ValueError(f"cannot read parameter '{part}'")
        params.append(Param(normalize_type(match.group(1)), match.group(2)))
    return params


def evaluate(expr: str, known: dict[str, int]) -> int:
    expr = expr.strip()
    expr = re.sub(r"\(\s*(int|Ruint|Rid|unsigned)\s*\)", "", expr)
    expr = re.sub(r"\b(0x[0-9A-Fa-f]+|\d+)[uU]\b", r"\1", expr)
    names = re.findall(r"\b[A-Za-z_][A-Za-z0-9_]*\b", expr)
    scope: dict[str, int] = {}
    for name in names:
        if name not in known:
            raise ValueError(f"unknown name '{name}' in '{expr}'")
        scope[name] = known[name]
    return int(eval(expr, {"__builtins__": {}}, scope))


def parse_header(path: str, api: Api, known: dict[str, int]) -> None:
    with open(path, encoding="utf-8") as fh:
        source = fh.read()
    header = os.path.basename(path)

    comments: list[tuple[int, int, str]] = []

    def keep(match: re.Match[str]) -> str:
        comments.append((match.start(), match.end(), match.group(0)))
        return " " * (match.end() - match.start())

    code = re.sub(r"/\*.*?\*/", keep, source, flags=re.DOTALL)
    code = re.sub(r"//[^\n]*", lambda m: " " * len(m.group(0)), code)
    code = code.replace("\\\n", "  ")

    def doc_before(position: int) -> str:
        for start, end, text in reversed(comments):
            if end <= position:
                between = code[end:position]
                if between.strip() == "" and text.startswith("/**"):
                    return clean_doc(text)
                return ""
        return ""

    consumed = [False] * len(code)

    def take(match: re.Match[str]) -> None:
        for i in range(match.start(), match.end()):
            consumed[i] = True

    # Defines
    for match in re.finditer(
        r"^[ \t]*#[ \t]*define[ \t]+(R_[A-Z0-9_]+|RAVEN_[A-Z0-9_]+)[ \t]+(.+)$",
        code,
        flags=re.MULTILINE,
    ):
        name, value = match.group(1), match.group(2).strip()
        if name.endswith("_H") or name == "RAVEN_API":
            continue
        if value.startswith('"'):
            api.defines.append((name, "str", value.strip('"')))
        elif name == "R_INVALID_ID":
            api.defines.append((name, "id", 0xFFFFFFFF))
            known[name] = 0xFFFFFFFF
        else:
            try:
                number = evaluate(value, known)
            except ValueError:
                continue
            api.defines.append((name, "int", number))
            known[name] = number

    # Enums
    for match in re.finditer(
        r"typedef\s+enum\s+(\w+)\s*\{(.*?)\}\s*(\w+)\s*;",
        code,
        flags=re.DOTALL,
    ):
        take(match)
        name = match.group(3)
        body_start = match.start(2)
        items: list[tuple[str, int, str]] = []
        value = -1
        offset = 0
        for raw in match.group(2).split(","):
            entry = raw.strip()
            entry_start = body_start + offset + (len(raw) - len(raw.lstrip()))
            offset += len(raw) + 1
            if not entry:
                continue
            if "=" in entry:
                item, expr = entry.split("=", 1)
                value = evaluate(expr, known)
            else:
                item = entry
                value += 1
            item = item.strip()
            known[item] = value
            if item.endswith("_"):
                continue
            items.append((item, value, doc_before(entry_start)))
        api.enums.append(Enum(name, items, doc_before(match.start())))

    # Structs
    for match in re.finditer(
        r"typedef\s+struct\s+(\w+)\s*\{(.*?)\}\s*(\w+)\s*;",
        code,
        flags=re.DOTALL,
    ):
        take(match)
        name = match.group(3)
        fields: list[Field] = []
        body_start = match.start(2)
        offset = 0
        for raw in match.group(2).split(";"):
            entry = raw.strip()
            entry_start = body_start + offset + (len(raw) - len(raw.lstrip()))
            offset += len(raw) + 1
            if not entry:
                continue
            doc = doc_before(entry_start)
            pointer = re.match(r"^(.*?)\(\s*\*\s*(\w+)\s*\)\s*\((.*)\)$", entry, flags=re.DOTALL)
            if pointer:
                fields.append(Field("fnptr", pointer.group(2), 0, doc))
                continue
            first = re.match(
                r"^(.*?)([A-Za-z_]\w*(?:\s*\[\s*\w+\s*\])?(?:\s*,\s*[A-Za-z_]\w*(?:\s*\[\s*\w+\s*\])?)*)$",
                entry,
                flags=re.DOTALL,
            )
            if not first:
                raise ValueError(f"{header}: cannot read field '{entry}' of {name}")
            ctype = normalize_type(first.group(1))
            for declarator in first.group(2).split(","):
                declarator = declarator.strip()
                array = re.match(r"^(\w+)\s*\[\s*(\w+)\s*\]$", declarator)
                if array:
                    fields.append(
                        Field(ctype, array.group(1), evaluate(array.group(2), known), doc)
                    )
                else:
                    fields.append(Field(ctype, declarator, 0, doc))
        api.structs.append(Struct(name, fields, doc_before(match.start())))

    for match in re.finditer(r"typedef\s+struct\s+(\w+)\s+(\w+)\s*;", code):
        take(match)
        api.opaque.append(match.group(2))

    # Callbacks
    for match in re.finditer(
        r"typedef\s+([\w\s\*]+?)\(\s*\*\s*(\w+)\s*\)\s*\((.*?)\)\s*;",
        code,
        flags=re.DOTALL,
    ):
        take(match)
        api.callbacks.append(
            Callback(
                match.group(2),
                normalize_type(match.group(1)),
                split_params(match.group(3)),
                doc_before(match.start()),
            )
        )

    # Plain typedefs (Rid, Ruint)
    for match in re.finditer(r"typedef\s+(uint32_t)\s+(\w+)\s*;", code):
        take(match)

    # Functions
    for match in re.finditer(
        r"RAVEN_API\s+([\w\s\*]+?)\b(R\w+)\s*\((.*?)\)\s*;",
        code,
        flags=re.DOTALL,
    ):
        take(match)
        api.functions.append(
            Function(
                match.group(2),
                normalize_type(match.group(1)),
                split_params(match.group(3)),
                doc_before(match.start()),
                header,
            )
        )

    # Ensure nothing unexpected was missed
    rest = "".join(c if not consumed[i] else " " for i, c in enumerate(code))
    rest = re.sub(r"^[ \t]*#.*$", "", rest, flags=re.MULTILINE)
    rest = rest.replace('extern "C" {', "").replace("}", "")
    rest = re.sub(r"^\s*(__declspec|__attribute__).*$", "", rest, flags=re.MULTILINE)
    if rest.strip():
        raise ValueError(
            f"{header}: unhandled header content:\n{rest.strip()[:400]}"
        )


SCALARS: dict[str, str] = {
    "int": "int",
    "float": "float",
    "double": "double",
    "char": "char",
    "size_t": "size_t",
    "uint64_t": "uint64",
    "uintptr_t": "uintptr",
    "Ruint": "uint32",
    "uint32_t": "uint32",
    "uint8_t": "uint8",
    "Rid": "id",
}


def classify(ctype: str, api: Api) -> tuple[str, Any]:
    """Classify a normalized C type into (kind, detail)."""
    if ctype == "void":
        return ("void", None)
    if ctype == "fnptr":
        return ("fnptr", None)
    if ctype in SCALARS:
        return ("scalar", SCALARS[ctype])
    if api.enum(ctype):
        return ("enum", ctype)
    if api.callback(ctype):
        return ("callback", ctype)
    if api.struct(ctype):
        return ("struct", ctype)
    if ctype == "const char*":
        return ("cstr", None)
    if ctype == "char*":
        return ("owned_str", None)
    if ctype == "const char**":
        return ("cstr_out", None)
    if ctype == "const char*const*":
        return ("cstr_array", None)
    if ctype == "void*":
        return ("ptr", None)
    if ctype == "const void*":
        return ("cptr", None)
    if ctype == "uint8_t*":
        return ("bytes", None)
    if ctype == "const uint8_t*":
        return ("cbytes", None)
    if ctype.endswith("*"):
        const = ctype.startswith("const ")
        base = ctype[6:-1] if const else ctype[:-1]
        if base in SCALARS and not const:
            return ("out", ("scalar", SCALARS[base]))
        if base in SCALARS and const:
            return ("carray", SCALARS[base])
        if api.enum(base) and not const:
            return ("out", ("enum", base))
        if api.struct(base):
            return ("cstruct_ptr" if const else "struct_ptr", base)
        if base in api.opaque:
            return ("opaque_ptr", base)
    raise ValueError(f"no binding for C type '{ctype}'")


def doc_lines(doc: str) -> list[str]:
    """Format a documentation block as plain comment lines."""
    if not doc:
        return []
    lines = []
    for line in doc.split("\n"):
        line = line.replace("@param ", "").replace("@return ", "Returns: ")
        lines.append(line.rstrip())
    while lines and not lines[-1]:
        lines.pop()
    return lines


def parse(include_dir: str) -> Api:
    api = Api()
    known: dict[str, int] = {}
    with open(os.path.join(include_dir, "Raven.h"), encoding="utf-8") as fh:
        umbrella = fh.read()
    order = re.findall(r'#include "raven/(\w+\.h)"', umbrella)
    for header in order:
        if header in SKIPPED_HEADERS:
            continue
        parse_header(os.path.join(include_dir, "raven", header), api, known)
    for name, _kind, value in api.defines:
        if name == "RAVEN_API_VERSION":
            api.version = str(value)
    return api
