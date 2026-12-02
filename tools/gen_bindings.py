#!/usr/bin/env python3

# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 Lemon4ksan

"""Generate full Goose raw bindings and a zero-SDK C11 dynamic loader trampoline
from Raven C headers (`vendor/raven/include/Raven.h`).

Usage:
    python tools/gen_bindings.py          # Generate raw/ and shim/raven_raw_gen.c
    python tools/gen_bindings.py --check  # Fail if generated files are out of date
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

import cparse

GOOSE_SCALAR: dict[str, str] = {
    "int": "i32",
    "float": "f32",
    "double": "f64",
    "char": "u8",
    "uint8": "u8",
    "size_t": "u64",
    "uint64": "u64",
    "uintptr": "u64",
    "uint32": "u32",
    "id": "u32",
}

C_ABI_SCALAR: dict[str, str] = {
    "int": "int",
    "float": "float",
    "double": "double",
    "char": "char",
    "uint8": "uint8_t",
    "size_t": "size_t",
    "uint64": "uint64_t",
    "uintptr": "uintptr_t",
    "uint32": "uint32_t",
    "id": "uint32_t",
}

C_BRIDGE_SCALAR: dict[str, str] = {
    "int": "int32_t",
    "float": "float",
    "double": "double",
    "char": "uint8_t",
    "uint8": "uint8_t",
    "size_t": "uint64_t",
    "uint64": "uint64_t",
    "uintptr": "uint64_t",
    "uint32": "uint32_t",
    "id": "uint32_t",
}

GOOSE_ZERO: dict[str, str] = {
    "i32": "0",
    "u32": "0",
    "u64": "0",
    "u8": "0",
    "f32": "0.0",
    "f64": "0.0",
}

GOOSE_KEYWORDS: set[str] = {
    "as",
    "assert",
    "async",
    "await",
    "block",
    "bool",
    "break",
    "catch",
    "class",
    "const",
    "continue",
    "defer",
    "delete",
    "else",
    "enum",
    "extern",
    "f32",
    "f64",
    "false",
    "fn",
    "for",
    "from",
    "guard",
    "i16",
    "i32",
    "i64",
    "i8",
    "if",
    "impl",
    "import",
    "in",
    "interface",
    "is",
    "let",
    "loop",
    "match",
    "mod",
    "move",
    "mut",
    "namespace",
    "new",
    "null",
    "package",
    "panic",
    "print",
    "pub",
    "ref",
    "return",
    "root",
    "self",
    "struct",
    "super",
    "throw",
    "trait",
    "true",
    "try",
    "type",
    "u16",
    "u32",
    "u64",
    "u8",
    "union",
    "use",
    "var",
    "void",
    "where",
    "while",
    "yield",
}

C_KEYWORDS: set[str] = {
    "auto",
    "break",
    "case",
    "char",
    "const",
    "continue",
    "default",
    "do",
    "double",
    "else",
    "enum",
    "extern",
    "float",
    "for",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "register",
    "restrict",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "struct",
    "switch",
    "typedef",
    "union",
    "unsigned",
    "void",
    "volatile",
    "while",
}

# Functions where `const uint8_t* rgba` is followed by `(width, height)` pixel dimensions.
RGBA_DIM_FUNCS: dict[str, tuple[int, int, int]] = {
    "Rwindow_set_icon": (1, 2, 3),
    "Rtexture_create_from_pixels": (0, 1, 2),
    "Rtexture_update": (1, 2, 3),
    "Rmap_view_set_tile": (4, 5, 6),
    "Rpdf_document_draw_image": (5, 6, 7),
    "Rtray_set_icon": (1, 2, 3),
}


def safe_goose(name: str) -> str:
    return f"{name}_" if name in GOOSE_KEYWORDS else name


def safe_c(name: str) -> str:
    return f"{name}_" if name in C_KEYWORDS else name


def find_pod_structs(api: cparse.Api) -> set[str]:
    pod: set[str] = set()
    for s in api.structs:
        if all(cparse.classify(f.ctype, api)[0] in ("scalar", "enum") for f in s.fields):
            pod.add(s.name)
    return pod


def is_buffer_pair(api: cparse.Api, params: list[cparse.Param], idx: int) -> bool:
    if idx + 1 >= len(params):
        return False
    k1, _ = cparse.classify(params[idx].ctype, api)
    k2, d2 = cparse.classify(params[idx + 1].ctype, api)
    return k1 in ("cstr", "cptr") and k2 == "scalar" and d2 == "size_t"


def is_wrappable(fn: cparse.Function, api: cparse.Api, pod_structs: set[str]) -> bool:
    rk, _ = cparse.classify(fn.ret, api)
    if rk not in ("void", "scalar", "enum", "cstr", "owned_str"):
        return False
    i = 0
    while i < len(fn.params):
        if is_buffer_pair(api, fn.params, i):
            i += 2
            continue
        pk, pd = cparse.classify(fn.params[i].ctype, api)
        if pk in ("scalar", "enum", "cstr", "out", "cbytes", "carray", "opaque_ptr"):
            i += 1
            continue
        if pk in ("struct_ptr", "cstruct_ptr") and pd in pod_structs:
            i += 1
            continue
        return False
    return True


def c_abi_type(ctype: str, api: cparse.Api) -> str:
    kind, detail = cparse.classify(ctype, api)
    if kind == "void":
        return "void"
    if kind == "scalar":
        return C_ABI_SCALAR[detail]
    if kind == "enum":
        return f"GrRawEnum_{detail}"
    if kind == "cstr":
        return "const char *"
    if kind == "owned_str":
        return "char *"
    if kind == "cptr":
        return "const void *"
    if kind == "cbytes":
        return "const uint8_t *"
    if kind == "carray":
        return f"const {C_ABI_SCALAR[detail]} *"
    if kind == "out":
        sub_k, sub_d = detail
        if sub_k == "scalar":
            return f"{C_ABI_SCALAR[sub_d]} *"
        return f"GrRawEnum_{sub_d} *"
    if kind == "struct_ptr":
        return f"GrRawAbi_{detail} *"
    if kind == "cstruct_ptr":
        return f"const GrRawAbi_{detail} *"
    if kind == "opaque_ptr":
        prefix = "const " if ctype.startswith("const ") else ""
        return f"{prefix}GrRawOpaque_{detail} *"
    raise ValueError(f"unsupported C ABI type: {ctype}")


def c_zero_return(ret: str, api: cparse.Api) -> str:
    rk, rd = cparse.classify(ret, api)
    if rk == "void":
        return ""
    if rk in ("cstr", "owned_str"):
        return "0"
    if rk == "enum":
        return "0"
    if rk == "scalar":
        if rd == "id":
            return "0xFFFFFFFFu"
        if rd == "float":
            return "0.0f"
        if rd == "double":
            return "0.0"
        return "0"
    return "0"


def format_hex_or_dec(value: int) -> str:
    if value < 0:
        return str(value)
    if value > 9:
        return f"0x{value:04X}"
    return str(value)


def generate_constants_goose(api: cparse.Api, pod_structs: set[str]) -> str:
    out: list[str] = [
        "// SPDX-License-Identifier: Apache-2.0",
        "// Copyright (c) 2026 Lemon4ksan",
        "",
        f"// Auto-generated from Raven v{api.version} C headers by tools/gen_bindings.py.",
        "// Do not edit manually; regenerate with `python tools/gen_bindings.py`.",
        "namespace raven;",
        "",
    ]

    num_defines = [(n, k, v) for n, k, v in api.defines if k != "str"]
    if num_defines:
        max_def = max(len(n) for n, _, _ in num_defines)
        for name, kind, value in num_defines:
            pad = " " * (max_def - len(name))
            if kind == "id":
                out.append(f"const {name}:{pad} u32 = 0x{value:08X};")
            else:
                out.append(f"const {name}:{pad} i32 = {value};")
    out.append("")

    for e in api.enums:
        out.append(f"// {e.name}")
        if e.items:
            max_name = max(len(item) for item, _, _ in e.items)
            for item, value, _doc in e.items:
                pad = " " * (max_name - len(item))
                out.append(f"const {item}:{pad} i32 = {format_hex_or_dec(value)};")
        out.append("")

    for s in api.structs:
        if s.name not in pod_structs:
            continue
        out.append(f"struct {s.name} {{")
        rows: list[tuple[str, str, str]] = []
        for f in s.fields:
            fk, fd = cparse.classify(f.ctype, api)
            base_t = GOOSE_SCALAR[fd] if fk == "scalar" else "i32"
            zero = GOOSE_ZERO[base_t]
            fname = safe_goose(f.name)
            if f.array:
                t_str = f"{base_t}[{f.array}]"
                z_str = f"[{zero}; {f.array}]"
            else:
                t_str = base_t
                z_str = zero
            rows.append((fname, t_str, z_str))
        max_n = max(len(r[0]) for r in rows) if rows else 0
        max_t = max(len(r[1]) for r in rows) if rows else 0
        for fname, t_str, z_str in rows:
            npad = " " * (max_n - len(fname))
            tpad = " " * (max_t - len(t_str))
            out.append(f"    {fname}:{npad} {t_str}{tpad} = {z_str},")
        out.append("}")
        out.append("")

    return "\n".join(out).rstrip() + "\n"


def build_goose_params(
    fn: cparse.Function, api: cparse.Api, pod_structs: set[str]
) -> tuple[list[tuple[str, str]], str]:
    gparams: list[tuple[str, str]] = []
    used: set[str] = set()
    i = 0
    while i < len(fn.params):
        p = fn.params[i]
        pname = safe_goose(p.name)
        used.add(pname)
        if is_buffer_pair(api, fn.params, i):
            gparams.append((pname, "const u8[:]"))
            i += 2
            continue
        pk, pd = cparse.classify(p.ctype, api)
        if pk == "scalar":
            gparams.append((pname, GOOSE_SCALAR[pd]))
        elif pk == "enum":
            gparams.append((pname, "i32"))
        elif pk in ("cstr", "cbytes"):
            gparams.append((pname, "const u8[:]"))
        elif pk == "carray":
            gparams.append((pname, f"const {GOOSE_SCALAR[pd]}[:]"))
        elif pk == "out":
            sub_k, sub_d = pd
            base_t = GOOSE_SCALAR[sub_d] if sub_k == "scalar" else "i32"
            gparams.append((pname, f"{base_t}&"))
        elif pk in ("struct_ptr", "cstruct_ptr") and pd in pod_structs:
            gparams.append((pname, f"{pd}&"))
        elif pk == "opaque_ptr":
            gparams.append((pname, "u64"))
        else:
            raise ValueError(f"unexpected param {p} in {fn.name}")
        i += 1

    rk, rd = cparse.classify(fn.ret, api)
    if rk == "void":
        gret = ""
    elif rk == "scalar":
        gret = GOOSE_SCALAR[rd]
    elif rk == "enum":
        gret = "i32"
    elif rk in ("cstr", "owned_str"):
        dst_name = "out_dst" if "dst" in used else "dst"
        gparams.append((dst_name, "u8[:]"))
        gret = "i64"
    else:
        raise ValueError(f"unexpected return {fn.ret} in {fn.name}")

    return gparams, gret


def generate_api_goose(
    api: cparse.Api,
    wrappable: list[cparse.Function],
    pod_structs: set[str],
) -> str:
    out: list[str] = [
        "// SPDX-License-Identifier: Apache-2.0",
        "// Copyright (c) 2026 Lemon4ksan",
        "",
        f"// Auto-generated Raven v{api.version} raw C API bindings ({len(wrappable)} functions).",
        "// Backed by dynamic runtime symbol resolution in shim/raven_raw_gen.c.",
        "// Do not edit manually; regenerate with `python tools/gen_bindings.py`.",
        "namespace raven;",
        "",
        "import .constants;",
        "",
    ]

    last_header = ""
    for fn in wrappable:
        if fn.header != last_header:
            if last_header:
                out.append("")
            out.append(f"// ---- {fn.header} ----")
            last_header = fn.header

        gparams, gret = build_goose_params(fn, api, pod_structs)
        ret_suffix = f" -> {gret}" if gret else ""
        sym = f"goose_raven_raw_{fn.name}"

        one_line_params = ", ".join(f"{n}: {t}" for n, t in gparams)
        one_line = f'extern fn {fn.name}({one_line_params}){ret_suffix} = "{sym}";'
        if len(one_line) <= 100 or not gparams:
            out.append(one_line)
        else:
            out.append(f"extern fn {fn.name}(")
            max_p = max(len(n) for n, _ in gparams)
            for n, t in gparams:
                pad = " " * (max_p - len(n))
                out.append(f"    {n}:{pad} {t},")
            out.append(f'){ret_suffix} = "{sym}";')

    return "\n".join(out).rstrip() + "\n"


def generate_c_trampoline(
    api: cparse.Api,
    wrappable: list[cparse.Function],
    pod_structs: set[str],
) -> str:
    out: list[str] = [
        "// SPDX-License-Identifier: Apache-2.0",
        "// Copyright (c) 2026 Lemon4ksan",
        "",
        f"// Auto-generated C11 dynamic loader trampoline for Raven v{api.version}.",
        f"// Covers {len(wrappable)} functions with zero link-time Raven SDK headers.",
        "// Compile with `-DGOOSE_RAVEN_ABI_CHECK -I<include>` to statically verify",
        "// every struct layout and function signature against `Raven.h`.",
        "// Do not edit manually; regenerate with `python tools/gen_bindings.py`.",
        "",
        "#include <stddef.h>",
        "#include <stdint.h>",
        "#include <stdlib.h>",
        "#include <string.h>",
        "",
        "#ifdef GOOSE_RAVEN_ABI_CHECK",
        "#include <Raven.h>",
        "#endif",
        "",
        "extern int      goose_raven_internal_load_sym(void *fn_ptr_out, const char *name);",
        "extern uint64_t goose_raven_internal_generation(void);",
        "extern int      goose_raven_internal_ensure_lib(void);",
        "",
        "typedef struct {",
        "    const uint8_t *data;",
        "    int64_t        len;",
        "} GrRawBytesRo;",
        "",
        "typedef struct {",
        "    uint8_t *data;",
        "    int64_t  len;",
        "} GrRawBytesRw;",
        "",
        "typedef struct {",
        "    const float *data;",
        "    int64_t      len;",
        "} GrRawF32sRo;",
        "",
        "typedef struct {",
        "    const double *data;",
        "    int64_t       len;",
        "} GrRawF64sRo;",
        "",
        "static char *gr_raw_cstr(GrRawBytesRo s, char *stack_buf, size_t stack_cap, int *heap_out) {",
        "    *heap_out = 0;",
        "    if (s.len <= 0 || !s.data) {",
        "        stack_buf[0] = '\\0';",
        "        return stack_buf;",
        "    }",
        "    size_t n = (size_t)s.len;",
        "    for (size_t i = 0; i < n; i++) {",
        "        if (s.data[i] == 0u) {",
        "            n = i;",
        "            break;",
        "        }",
        "    }",
        "    char *dst = stack_buf;",
        "    if (n + 1u > stack_cap) {",
        "        dst = (char *)malloc(n + 1u);",
        "        if (!dst) {",
        "            stack_buf[0] = '\\0';",
        "            return stack_buf;",
        "        }",
        "        *heap_out = 1;",
        "    }",
        "    memcpy(dst, s.data, n);",
        "    dst[n] = '\\0';",
        "    return dst;",
        "}",
        "",
        "static int64_t gr_raw_copy_cstr(const char *src, GrRawBytesRw dst) {",
        "    if (!src || !dst.data || dst.len <= 0) {",
        "        return 0;",
        "    }",
        "    size_t n = strlen(src);",
        "    if (n > (size_t)dst.len) {",
        "        n = (size_t)dst.len;",
        "    }",
        "    if (n > 0u) {",
        "        memcpy(dst.data, src, n);",
        "    }",
        "    return (int64_t)n;",
        "}",
        "",
        "static int64_t gr_raw_copy_owned(char *src, size_t total_len, GrRawBytesRw dst) {",
        "    if (!src) {",
        "        return 0;",
        "    }",
        "    int64_t copied = 0;",
        "    if (dst.data && dst.len > 0 && total_len > 0u) {",
        "        size_t n = total_len < (size_t)dst.len ? total_len : (size_t)dst.len;",
        "        memcpy(dst.data, src, n);",
        "        copied = (int64_t)n;",
        "    }",
        "    typedef void (*FnFree)(void *);",
        "    static FnFree   s_free = NULL;",
        "    static uint64_t s_gen  = 0;",
        "    uint64_t        gen    = goose_raven_internal_generation();",
        "    if (s_gen != gen) {",
        "        s_free = NULL;",
        "        s_gen  = gen;",
        "        (void)goose_raven_internal_load_sym(&s_free, \"Rmemory_free\");",
        "    }",
        "    if (s_free) {",
        "        s_free(src);",
        "    }",
        "    return copied;",
        "}",
        "",
    ]

    # POD mirror structs
    for s in api.structs:
        if s.name not in pod_structs:
            continue
        out.append("typedef struct {")
        for f in s.fields:
            fk, fd = cparse.classify(f.ctype, api)
            ct = C_ABI_SCALAR[fd] if fk == "scalar" else "int"
            arr = f"[{f.array}]" if f.array else ""
            out.append(f"    {ct} {safe_c(f.name)}{arr};")
        out.append(f"}} GrRaw_{s.name};")
        out.append("")

    # ABI alias block
    out.append("#ifdef GOOSE_RAVEN_ABI_CHECK")
    for e in api.enums:
        out.append(f"typedef {e.name} GrRawEnum_{e.name};")
        out.append(
            f'_Static_assert(sizeof({e.name}) == sizeof(int), "{e.name} enum size");'
        )
    for op in api.opaque:
        out.append(f"typedef {op} GrRawOpaque_{op};")
    for s in api.structs:
        if s.name not in pod_structs:
            continue
        out.append(f"typedef {s.name} GrRawAbi_{s.name};")
        out.append(
            f'_Static_assert(sizeof(GrRaw_{s.name}) == sizeof({s.name}), "{s.name} size");'
        )
        for f in s.fields:
            cf = safe_c(f.name)
            out.append(
                f'_Static_assert(offsetof(GrRaw_{s.name}, {cf}) == offsetof({s.name}, {f.name}), '
                f'"{s.name}.{f.name} offset");'
            )
    out.append("#else")
    for e in api.enums:
        out.append(f"typedef int GrRawEnum_{e.name};")
    for op in api.opaque:
        out.append(f"typedef struct GrRawOpaqueTag_{op} GrRawOpaque_{op};")
    for s in api.structs:
        if s.name not in pod_structs:
            continue
        out.append(f"typedef GrRaw_{s.name} GrRawAbi_{s.name};")
    out.append("#endif")
    out.append("")

    # Function pointer typedefs
    for fn in wrappable:
        abi_ret = c_abi_type(fn.ret, api)
        if fn.params:
            abi_ps = ", ".join(c_abi_type(p.ctype, api) for p in fn.params)
        else:
            abi_ps = "void"
        out.append(f"typedef {abi_ret} (*GrRawFn_{fn.name})({abi_ps});")
    out.append("")

    # Compile-time signature check under GOOSE_RAVEN_ABI_CHECK
    out.append("#ifdef GOOSE_RAVEN_ABI_CHECK")
    out.append("static void gr_raw_verify_abi_signatures(void) {")
    for fn in wrappable:
        out.append(f"    GrRawFn_{fn.name} p_{fn.name} = {fn.name};")
        out.append(f"    (void)p_{fn.name};")
    out.append("}")
    out.append("#endif")
    out.append("")

    # Trampoline definitions
    for fn in wrappable:
        rk, rd = cparse.classify(fn.ret, api)
        if rk == "void":
            tramp_ret = "void"
        elif rk in ("cstr", "owned_str"):
            tramp_ret = "int64_t"
        elif rk == "enum":
            tramp_ret = "int32_t"
        else:
            tramp_ret = C_BRIDGE_SCALAR[rd]

        tramp_params: list[str] = []
        used_c: set[str] = set()
        pre_lines: list[str] = []
        post_lines: list[str] = []
        call_args: list[str] = []
        owned_size_var: str | None = None

        rgba_rule = RGBA_DIM_FUNCS.get(fn.name)
        idx = 0
        while idx < len(fn.params):
            p = fn.params[idx]
            cn = safe_c(p.name)
            used_c.add(cn)
            if is_buffer_pair(api, fn.params, idx):
                pk, _ = cparse.classify(p.ctype, api)
                tramp_params.append(f"GrRawBytesRo {cn}")
                if pk == "cstr":
                    pre_lines.append(
                        f"    const char *{cn}_ptr = ({cn}.data && {cn}.len > 0) "
                        f"? (const char *){cn}.data : \"\";"
                    )
                    pre_lines.append(
                        f"    size_t {cn}_len = {cn}.len > 0 ? (size_t){cn}.len : 0u;"
                    )
                else:
                    pre_lines.append(
                        f"    const void *{cn}_ptr = ({cn}.data && {cn}.len > 0) "
                        f"? (const void *){cn}.data : NULL;"
                    )
                    pre_lines.append(
                        f"    size_t {cn}_len = {cn}.len > 0 ? (size_t){cn}.len : 0u;"
                    )
                call_args.append(f"{cn}_ptr")
                call_args.append(f"{cn}_len")
                idx += 2
                continue

            pk, pd = cparse.classify(p.ctype, api)
            if pk == "scalar":
                tramp_params.append(f"{C_BRIDGE_SCALAR[pd]} {cn}")
                if pd in ("int", "size_t", "uintptr", "char"):
                    call_args.append(f"({C_ABI_SCALAR[pd]}){cn}")
                else:
                    call_args.append(cn)
            elif pk == "enum":
                tramp_params.append(f"int32_t {cn}")
                call_args.append(f"(GrRawEnum_{pd}){cn}")
            elif pk == "cstr":
                tramp_params.append(f"GrRawBytesRo {cn}")
                pre_lines.append(f"    char {cn}_stack[512];")
                pre_lines.append(f"    int {cn}_heap = 0;")
                pre_lines.append(
                    f"    char *{cn}_c = gr_raw_cstr({cn}, {cn}_stack, sizeof({cn}_stack), &{cn}_heap);"
                )
                call_args.append(f"{cn}_c")
                post_lines.append(f"    if ({cn}_heap) {{ free({cn}_c); }}")
            elif pk == "cbytes":
                tramp_params.append(f"GrRawBytesRo {cn}")
                call_args.append(f"{cn}.data")
            elif pk == "carray":
                if pd == "float":
                    tramp_params.append(f"GrRawF32sRo {cn}")
                else:
                    tramp_params.append(f"GrRawF64sRo {cn}")
                call_args.append(f"{cn}.data")
            elif pk == "out":
                sub_k, sub_d = pd
                if sub_k == "scalar":
                    tramp_params.append(f"{C_BRIDGE_SCALAR[sub_d]} *{cn}")
                    abi_t = C_ABI_SCALAR[sub_d]
                    pre_lines.append(f"    {abi_t} {cn}_tmp = ({abi_t})({cn} ? *{cn} : 0);")
                    call_args.append(f"&{cn}_tmp")
                    post_lines.append(
                        f"    if ({cn}) {{ *{cn} = ({C_BRIDGE_SCALAR[sub_d]}){cn}_tmp; }}"
                    )
                    if sub_d == "size_t":
                        owned_size_var = f"{cn}_tmp"
                else:
                    tramp_params.append(f"int32_t *{cn}")
                    pre_lines.append(
                        f"    GrRawEnum_{sub_d} {cn}_tmp = (GrRawEnum_{sub_d})({cn} ? *{cn} : 0);"
                    )
                    call_args.append(f"&{cn}_tmp")
                    post_lines.append(f"    if ({cn}) {{ *{cn} = (int32_t){cn}_tmp; }}")
            elif pk in ("struct_ptr", "cstruct_ptr"):
                tramp_params.append(f"GrRaw_{pd} *{cn}")
                if pk == "cstruct_ptr":
                    call_args.append(f"(const GrRawAbi_{pd} *)(const void *){cn}")
                else:
                    call_args.append(f"(GrRawAbi_{pd} *)(void *){cn}")
            elif pk == "opaque_ptr":
                tramp_params.append(f"uint64_t {cn}")
                prefix = "const " if p.ctype.startswith("const ") else ""
                call_args.append(f"({prefix}GrRawOpaque_{pd} *)(uintptr_t){cn}")
            else:
                raise ValueError(f"unsupported param {p} in {fn.name}")
            idx += 1

        dst_var = "out_dst" if "dst" in used_c else "dst"
        if rk in ("cstr", "owned_str"):
            tramp_params.append(f"GrRawBytesRw {dst_var}")

        c_param_list = ", ".join(tramp_params) if tramp_params else "void"
        zero_ret = c_zero_return(fn.ret, api)
        ret_stmt = f"return {zero_ret};" if rk != "void" else "return;"

        out.append(f"{tramp_ret} goose_raven_raw_{fn.name}({c_param_list}) {{")
        if fn.name == "Rinit":
            out.append("    if (!goose_raven_internal_ensure_lib()) { return 0; }")
        out.append(f"    static GrRawFn_{fn.name} s_fn = NULL;")
        out.append("    static uint64_t s_gen = 0;")
        out.append("    uint64_t gen = goose_raven_internal_generation();")
        out.append("    if (s_gen != gen) {")
        out.append("        s_fn  = NULL;")
        out.append("        s_gen = gen;")
        out.append(f'        (void)goose_raven_internal_load_sym(&s_fn, "{fn.name}");')
        out.append("    }")
        out.append(f"    if (!s_fn) {{ {ret_stmt} }}")

        # Memory-safety bounds checks for slice-backed pixel / plot / chart APIs
        if rgba_rule is not None:
            r_idx, w_idx, h_idx = rgba_rule
            rn = safe_c(fn.params[r_idx].name)
            wn = safe_c(fn.params[w_idx].name)
            hn = safe_c(fn.params[h_idx].name)
            out.append(
                f"    if (!{rn}.data || {wn} <= 0 || {hn} <= 0 || "
                f"(int64_t){wn} * (int64_t){hn} > ({rn}.len / 4)) {{ {ret_stmt} }}"
            )
        elif fn.name in ("Rplot_set_series_data", "Rplot_append_series_data"):
            out.append(
                "    if (count < 0 || !x.data || !y.data || "
                "(int64_t)count > x.len || (int64_t)count > y.len) { return; }"
            )
        elif fn.name == "Rchart_set_grid":
            out.append(
                "    if (rows <= 0 || columns <= 0 || !values.data || "
                "(int64_t)rows * (int64_t)columns > values.len) { return; }"
            )
        elif fn.name == "Rchart_set_values":
            out.append(
                "    if (count < 0 || !values.data || (int64_t)count > values.len) { return; }"
            )

        out.extend(pre_lines)

        call_expr = f"s_fn({', '.join(call_args)})"
        if rk == "void":
            out.append(f"    {call_expr};")
            out.extend(post_lines)
        elif rk == "cstr":
            out.append(f"    const char *res = {call_expr};")
            out.append(f"    int64_t copied = gr_raw_copy_cstr(res, {dst_var});")
            out.extend(post_lines)
            out.append("    return copied;")
        elif rk == "owned_str":
            out.append(f"    char *res = {call_expr};")
            sz_expr = owned_size_var if owned_size_var else "(res ? strlen(res) : 0u)"
            out.append(f"    int64_t copied = gr_raw_copy_owned(res, {sz_expr}, {dst_var});")
            out.extend(post_lines)
            out.append("    return copied;")
        else:
            out.append(f"    {tramp_ret} res = ({tramp_ret})({call_expr});")
            out.extend(post_lines)
            out.append("    return res;")

        if fn.name == "Rinit":
            out.append("#ifdef GOOSE_RAVEN_ABI_CHECK")
            out.append("    (void)gr_raw_verify_abi_signatures;")
            out.append("#endif")

        out.append("}")
        out.append("")

    return "\n".join(out).rstrip() + "\n"


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Generate Goose raw bindings and C11 dynamic trampoline from Raven.h."
    )
    ap.add_argument(
        "--include-dir",
        type=Path,
        default=None,
        help="Path to Raven include/ directory (default: vendor/raven/include)",
    )
    ap.add_argument(
        "--check",
        action="store_true",
        help="Exit with code 1 if generated files are missing or out of date.",
    )
    args = ap.parse_args()

    repo_root = HERE.parent
    include_dir = (
        args.include_dir.resolve()
        if args.include_dir is not None
        else (repo_root / "vendor" / "raven" / "include")
    )
    if not (include_dir / "Raven.h").is_file():
        print(
            f"error: Raven.h not found in {include_dir} "
            "(run `python tools/fetch_raven.py` first)",
            file=sys.stderr,
        )
        return 1

    api = cparse.parse(str(include_dir))
    pod_structs = find_pod_structs(api)
    wrappable = [fn for fn in api.functions if is_wrappable(fn, api, pod_structs)]

    outputs: dict[Path, str] = {
        repo_root / "raw" / "constants.goose": generate_constants_goose(api, pod_structs),
        repo_root / "raw" / "api.goose": generate_api_goose(api, wrappable, pod_structs),
        repo_root / "shim" / "raven_raw_gen.c": generate_c_trampoline(
            api, wrappable, pod_structs
        ),
    }

    stale: list[str] = []
    for path, content in outputs.items():
        current = path.read_text(encoding="utf-8") if path.is_file() else None
        if current == content:
            continue
        stale.append(str(path.relative_to(repo_root)))
        if not args.check:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding="utf-8", newline="\n")

    if args.check and stale:
        print(
            "Generated Raven bindings are out of date (run `python tools/gen_bindings.py`): "
            + ", ".join(stale),
            file=sys.stderr,
        )
        return 1

    action = "verified" if args.check else f"{len(stale)} written"
    print(
        f"Raven v{api.version}: {len(wrappable)}/{len(api.functions)} functions, "
        f"{len(api.enums)} enums, {len(pod_structs)} POD structs -> "
        f"{len(outputs)} files ({action})"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
