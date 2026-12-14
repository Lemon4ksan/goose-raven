#!/usr/bin/env python3

# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 Lemon4ksan

"""Generates `shim/raven_shaders_spv.h` with precompiled SPIR-V 1.0 fragment
shaders matching Raven v0.3.0 `raven_effect.glsl` uniform/varying ABI.

Usage:
    python tools/gen_shaders.py          # Regenerate shim/raven_shaders_spv.h
    python tools/gen_shaders.py --check  # Verify shim/raven_shaders_spv.h is up to date
"""

from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

# ============================================================================
# Minimal Spec-Compliant SPIR-V 1.0 Fragment Shader Assembler
# ============================================================================

SPV_MAGIC = 0x07230203
SPV_VERSION_1_0 = 0x00010000

# Core SPIR-V 1.0 Opcodes
OP_EXT_INST_IMPORT = 11
OP_EXT_INST = 12
OP_MEMORY_MODEL = 14
OP_ENTRY_POINT = 15
OP_EXECUTION_MODE = 16
OP_CAPABILITY = 17
OP_TYPE_VOID = 19
OP_TYPE_BOOL = 20
OP_TYPE_INT = 21
OP_TYPE_FLOAT = 22
OP_TYPE_VECTOR = 23
OP_TYPE_IMAGE = 25
OP_TYPE_SAMPLED_IMAGE = 27
OP_TYPE_POINTER = 32
OP_TYPE_FUNCTION = 33
OP_CONSTANT = 43
OP_CONSTANT_COMPOSITE = 44
OP_FUNCTION = 54
OP_FUNCTION_PARAMETER = 55
OP_FUNCTION_END = 56
OP_FUNCTION_CALL = 57
OP_VARIABLE = 59
OP_LOAD = 61
OP_STORE = 62
OP_DECORATE = 71
OP_VECTOR_SHUFFLE = 79
OP_COMPOSITE_CONSTRUCT = 80
OP_COMPOSITE_EXTRACT = 81
OP_IMAGE_SAMPLE_IMPLICIT_LOD = 87
OP_CONVERT_U_TO_F = 112
OP_F_NEGATE = 127
OP_I_ADD = 128
OP_F_ADD = 129
OP_F_SUB = 131
OP_F_MUL = 133
OP_F_DIV = 136
OP_VECTOR_TIMES_SCALAR = 142
OP_DOT = 148
OP_LOGICAL_OR = 166
OP_LOGICAL_AND = 167
OP_SELECT = 169
OP_U_LESS_THAN = 176
OP_F_ORD_LESS_THAN = 184
OP_F_ORD_GREATER_THAN = 186
OP_F_ORD_LESS_THAN_EQUAL = 188
OP_F_ORD_GREATER_THAN_EQUAL = 190
OP_SHIFT_RIGHT_LOGICAL = 194
OP_BITWISE_AND = 199
OP_PHI = 245
OP_LOOP_MERGE = 246
OP_SELECTION_MERGE = 247
OP_LABEL = 248
OP_BRANCH = 249
OP_BRANCH_CONDITIONAL = 250
OP_KILL = 252
OP_RETURN = 253
OP_RETURN_VALUE = 254

# Storage classes
SC_UNIFORM_CONSTANT = 0
SC_INPUT = 1
SC_OUTPUT = 3

# Decorations
DEC_BUILTIN = 11
DEC_FLAT = 14
DEC_LOCATION = 30
DEC_BINDING = 33
DEC_DESCRIPTOR_SET = 34
BUILTIN_FRAG_COORD = 15

# GLSL.std.450 extended instructions
GLSL_FABS = 4
GLSL_FLOOR = 8
GLSL_FRACT = 10
GLSL_SQRT = 31
GLSL_FMIN = 37
GLSL_FMAX = 40
GLSL_FCLAMP = 43
GLSL_FMIX = 46
GLSL_LENGTH = 66


def encode_string_words(text: str) -> list[int]:
    raw = text.encode("utf-8") + b"\x00"
    while len(raw) % 4 != 0:
        raw += b"\x00"
    return [struct.unpack("<I", raw[i : i + 4])[0] for i in range(0, len(raw), 4)]


def float_bits(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", float(val)))[0]


def inst(opcode: int, *operands: int) -> list[int]:
    wc = 1 + len(operands)
    return [(wc << 16) | (opcode & 0xFFFF), *[int(o) & 0xFFFFFFFF for o in operands]]


class SpvBuilder:
    """Structured SPIR-V 1.0 fragment shader builder."""

    def __init__(self) -> None:
        self._next_id = 1
        self.glsl_id = self.new_id()
        self.decs: list[list[int]] = []
        self.types_consts: list[list[int]] = []
        self.globals: list[list[int]] = []
        self.functions: list[list[int]] = []
        self.interface_vars: list[int] = []
        self._cur_fn: list[list[int]] = []

        self._f32_consts: dict[int, int] = {}
        self._u32_consts: dict[int, int] = {}
        self._vec2_consts: dict[tuple[int, int], int] = {}
        self._vec4_consts: dict[tuple[int, int, int, int], int] = {}
        self._fn_types: dict[tuple[int, tuple[int, ...]], int] = {}

        # Core types
        self.t_void = self._emit_type(OP_TYPE_VOID)
        self.t_bool = self._emit_type(OP_TYPE_BOOL)
        self.t_u32 = self._emit_type(OP_TYPE_INT, 32, 0)
        self.t_f32 = self._emit_type(OP_TYPE_FLOAT, 32)
        self.t_v2 = self._emit_type(OP_TYPE_VECTOR, self.t_f32, 2)
        self.t_v3 = self._emit_type(OP_TYPE_VECTOR, self.t_f32, 3)
        self.t_v4 = self._emit_type(OP_TYPE_VECTOR, self.t_f32, 4)

        self.p_in_v4 = self._emit_type(OP_TYPE_POINTER, SC_INPUT, self.t_v4)
        self.p_in_u32 = self._emit_type(OP_TYPE_POINTER, SC_INPUT, self.t_u32)
        self.p_out_v4 = self._emit_type(OP_TYPE_POINTER, SC_OUTPUT, self.t_v4)

        self.t_img2d: int | None = None
        self.t_samp2d: int | None = None
        self.p_uc_samp2d: int | None = None

        self.main_id = self.new_id()

    def new_id(self) -> int:
        res = self._next_id
        self._next_id += 1
        return res

    def _emit_type(self, opcode: int, *args: int) -> int:
        tid = self.new_id()
        self.types_consts.append(inst(opcode, tid, *args))
        return tid

    def fn_type(self, ret_type: int, *param_types: int) -> int:
        key = (ret_type, param_types)
        if key not in self._fn_types:
            tid = self.new_id()
            self.types_consts.append(inst(OP_TYPE_FUNCTION, tid, ret_type, *param_types))
            self._fn_types[key] = tid
        return self._fn_types[key]

    def f32(self, val: float) -> int:
        bits = float_bits(val)
        if bits not in self._f32_consts:
            cid = self.new_id()
            self.types_consts.append(inst(OP_CONSTANT, self.t_f32, cid, bits))
            self._f32_consts[bits] = cid
        return self._f32_consts[bits]

    def u32(self, val: int) -> int:
        u = int(val) & 0xFFFFFFFF
        if u not in self._u32_consts:
            cid = self.new_id()
            self.types_consts.append(inst(OP_CONSTANT, self.t_u32, cid, u))
            self._u32_consts[u] = cid
        return self._u32_consts[u]

    def v2c(self, x: float, y: float) -> int:
        cx, cy = self.f32(x), self.f32(y)
        key = (cx, cy)
        if key not in self._vec2_consts:
            cid = self.new_id()
            self.types_consts.append(inst(OP_CONSTANT_COMPOSITE, self.t_v2, cid, cx, cy))
            self._vec2_consts[key] = cid
        return self._vec2_consts[key]

    def v4c(self, x: float, y: float, z: float, w: float) -> int:
        c = (self.f32(x), self.f32(y), self.f32(z), self.f32(w))
        if c not in self._vec4_consts:
            cid = self.new_id()
            self.types_consts.append(inst(OP_CONSTANT_COMPOSITE, self.t_v4, cid, *c))
            self._vec4_consts[c] = cid
        return self._vec4_consts[c]

    def add_sampler2d(self, desc_set: int = 0, binding: int = 0) -> int:
        if self.t_img2d is None:
            self.t_img2d = self._emit_type(OP_TYPE_IMAGE, self.t_f32, 1, 0, 0, 0, 1, 0)
            self.t_samp2d = self._emit_type(OP_TYPE_SAMPLED_IMAGE, self.t_img2d)
            self.p_uc_samp2d = self._emit_type(OP_TYPE_POINTER, SC_UNIFORM_CONSTANT, self.t_samp2d)
        vid = self.new_id()
        self.decs.append(inst(OP_DECORATE, vid, DEC_DESCRIPTOR_SET, desc_set))
        self.decs.append(inst(OP_DECORATE, vid, DEC_BINDING, binding))
        self.globals.append(inst(OP_VARIABLE, self.p_uc_samp2d, vid, SC_UNIFORM_CONSTANT))
        return vid

    def add_frag_coord(self) -> int:
        vid = self.new_id()
        self.decs.append(inst(OP_DECORATE, vid, DEC_BUILTIN, BUILTIN_FRAG_COORD))
        self.globals.append(inst(OP_VARIABLE, self.p_in_v4, vid, SC_INPUT))
        self.interface_vars.append(vid)
        return vid

    def add_in_flat_v4(self, location: int) -> int:
        vid = self.new_id()
        self.decs.append(inst(OP_DECORATE, vid, DEC_LOCATION, location))
        self.decs.append(inst(OP_DECORATE, vid, DEC_FLAT))
        self.globals.append(inst(OP_VARIABLE, self.p_in_v4, vid, SC_INPUT))
        self.interface_vars.append(vid)
        return vid

    def add_in_flat_u32(self, location: int) -> int:
        vid = self.new_id()
        self.decs.append(inst(OP_DECORATE, vid, DEC_LOCATION, location))
        self.decs.append(inst(OP_DECORATE, vid, DEC_FLAT))
        self.globals.append(inst(OP_VARIABLE, self.p_in_u32, vid, SC_INPUT))
        self.interface_vars.append(vid)
        return vid

    def add_out_v4(self, location: int = 0) -> int:
        vid = self.new_id()
        self.decs.append(inst(OP_DECORATE, vid, DEC_LOCATION, location))
        self.globals.append(inst(OP_VARIABLE, self.p_out_v4, vid, SC_OUTPUT))
        self.interface_vars.append(vid)
        return vid

    # Function construction
    def begin_func(self, ret_type: int, param_types: list[int], fn_id: int | None = None) -> tuple[int, list[int]]:
        fid = fn_id if fn_id is not None else self.new_id()
        ft = self.fn_type(ret_type, *param_types)
        self._cur_fn = [inst(OP_FUNCTION, ret_type, fid, 0, ft)]
        params: list[int] = []
        for pt in param_types:
            pid = self.new_id()
            self._cur_fn.append(inst(OP_FUNCTION_PARAMETER, pt, pid))
            params.append(pid)
        return fid, params

    def end_func(self) -> None:
        self._cur_fn.append(inst(OP_FUNCTION_END))
        self.functions.extend(self._cur_fn)
        self._cur_fn = []

    def emit(self, opcode: int, *args: int) -> None:
        self._cur_fn.append(inst(opcode, *args))

    def emit_r(self, opcode: int, res_type: int, *args: int) -> int:
        rid = self.new_id()
        self._cur_fn.append(inst(opcode, res_type, rid, *args))
        return rid

    def label(self, lid: int | None = None) -> int:
        res = lid if lid is not None else self.new_id()
        self.emit(OP_LABEL, res)
        return res

    def load(self, res_type: int, ptr: int) -> int:
        return self.emit_r(OP_LOAD, res_type, ptr)

    def store(self, ptr: int, val: int) -> None:
        self.emit(OP_STORE, ptr, val)

    def extract(self, res_type: int, comp: int, idx: int) -> int:
        return self.emit_r(OP_COMPOSITE_EXTRACT, res_type, comp, idx)

    def construct(self, res_type: int, *comps: int) -> int:
        return self.emit_r(OP_COMPOSITE_CONSTRUCT, res_type, *comps)

    def shuffle(self, res_type: int, v1: int, v2: int, *comps: int) -> int:
        return self.emit_r(OP_VECTOR_SHUFFLE, res_type, v1, v2, *comps)

    def ext(self, res_type: int, ext_op: int, *args: int) -> int:
        return self.emit_r(OP_EXT_INST, res_type, self.glsl_id, ext_op, *args)

    def fneg(self, t: int, x: int) -> int:
        return self.emit_r(OP_F_NEGATE, t, x)

    def iadd(self, t: int, a: int, b: int) -> int:
        return self.emit_r(OP_I_ADD, t, a, b)

    def fadd(self, t: int, a: int, b: int) -> int:
        return self.emit_r(OP_F_ADD, t, a, b)

    def fsub(self, t: int, a: int, b: int) -> int:
        return self.emit_r(OP_F_SUB, t, a, b)

    def fmul(self, t: int, a: int, b: int) -> int:
        return self.emit_r(OP_F_MUL, t, a, b)

    def fdiv(self, t: int, a: int, b: int) -> int:
        return self.emit_r(OP_F_DIV, t, a, b)

    def vmul_s(self, t: int, v: int, s: int) -> int:
        return self.emit_r(OP_VECTOR_TIMES_SCALAR, t, v, s)

    def dot(self, v1: int, v2: int) -> int:
        return self.emit_r(OP_DOT, self.t_f32, v1, v2)

    def fabs(self, t: int, x: int) -> int:
        return self.ext(t, GLSL_FABS, x)

    def floor(self, t: int, x: int) -> int:
        return self.ext(t, GLSL_FLOOR, x)

    def fract(self, t: int, x: int) -> int:
        return self.ext(t, GLSL_FRACT, x)

    def sqrt(self, t: int, x: int) -> int:
        return self.ext(t, GLSL_SQRT, x)

    def fmin(self, t: int, a: int, b: int) -> int:
        return self.ext(t, GLSL_FMIN, a, b)

    def fmax(self, t: int, a: int, b: int) -> int:
        return self.ext(t, GLSL_FMAX, a, b)

    def fclamp(self, t: int, x: int, lo: int, hi: int) -> int:
        return self.ext(t, GLSL_FCLAMP, x, lo, hi)

    def fmix(self, t: int, x: int, y: int, a: int) -> int:
        return self.ext(t, GLSL_FMIX, x, y, a)

    def length(self, v: int) -> int:
        return self.ext(self.t_f32, GLSL_LENGTH, v)

    def flt(self, a: int, b: int) -> int:
        return self.emit_r(OP_F_ORD_LESS_THAN, self.t_bool, a, b)

    def fgt(self, a: int, b: int) -> int:
        return self.emit_r(OP_F_ORD_GREATER_THAN, self.t_bool, a, b)

    def fle(self, a: int, b: int) -> int:
        return self.emit_r(OP_F_ORD_LESS_THAN_EQUAL, self.t_bool, a, b)

    def fge(self, a: int, b: int) -> int:
        return self.emit_r(OP_F_ORD_GREATER_THAN_EQUAL, self.t_bool, a, b)

    def ult(self, a: int, b: int) -> int:
        return self.emit_r(OP_U_LESS_THAN, self.t_bool, a, b)

    def lor(self, a: int, b: int) -> int:
        return self.emit_r(OP_LOGICAL_OR, self.t_bool, a, b)

    def land(self, a: int, b: int) -> int:
        return self.emit_r(OP_LOGICAL_AND, self.t_bool, a, b)

    def select(self, t: int, cond: int, a: int, b: int) -> int:
        return self.emit_r(OP_SELECT, t, cond, a, b)

    def call(self, ret_type: int, fn_id: int, *args: int) -> int:
        return self.emit_r(OP_FUNCTION_CALL, ret_type, fn_id, *args)

    def kill_if(self, cond: int) -> None:
        blk_kill = self.new_id()
        blk_cont = self.new_id()
        self.emit(OP_SELECTION_MERGE, blk_cont, 0)
        self.emit(OP_BRANCH_CONDITIONAL, cond, blk_kill, blk_cont)
        self.label(blk_kill)
        self.emit(OP_KILL)
        self.label(blk_cont)

    def emit_clip_check(self, px: int, py: int, v_clip: int) -> None:
        clip = self.load(self.t_v4, v_clip)
        cx0 = self.extract(self.t_f32, clip, 0)
        cy0 = self.extract(self.t_f32, clip, 1)
        cx1 = self.extract(self.t_f32, clip, 2)
        cy1 = self.extract(self.t_f32, clip, 3)
        o0 = self.lor(self.flt(px, cx0), self.flt(py, cy0))
        o1 = self.lor(self.fge(px, cx1), self.fge(py, cy1))
        self.kill_if(self.lor(o0, o1))

    def emit_opacity(self, v_flags: int) -> int:
        flags = self.load(self.t_u32, v_flags)
        shr = self.emit_r(OP_SHIFT_RIGHT_LOGICAL, self.t_u32, flags, self.u32(8))
        masked = self.emit_r(OP_BITWISE_AND, self.t_u32, shr, self.u32(255))
        fval = self.emit_r(OP_CONVERT_U_TO_F, self.t_f32, masked)
        return self.fdiv(self.t_f32, fval, self.f32(255.0))

    def emit_uniform_round_cov(self, p: int, r0: int, r1: int, size: int, v_radii: int) -> int:
        center = self.fmul(self.t_v2, self.fadd(self.t_v2, r0, r1), self.v2c(0.5, 0.5))
        half = self.fmul(self.t_v2, size, self.v2c(0.5, 0.5))
        radii = self.load(self.t_v4, v_radii)
        rad = self.extract(self.t_f32, radii, 0)
        hx = self.extract(self.t_f32, half, 0)
        hy = self.extract(self.t_f32, half, 1)
        r = self.fmin(self.t_f32, rad, self.fmin(self.t_f32, hx, hy))
        rv2 = self.construct(self.t_v2, r, r)
        q = self.fadd(self.t_v2, self.fsub(self.t_v2, self.fabs(self.t_v2, self.fsub(self.t_v2, p, center)), half), rv2)
        qx = self.extract(self.t_f32, q, 0)
        qy = self.extract(self.t_f32, q, 1)
        inside = self.fmin(self.t_f32, self.fmax(self.t_f32, qx, qy), self.f32(0.0))
        outside = self.length(self.fmax(self.t_v2, q, self.v2c(0.0, 0.0)))
        d = self.fsub(self.t_f32, self.fadd(self.t_f32, inside, outside), r)
        return self.fclamp(self.t_f32, self.fsub(self.t_f32, self.f32(0.5), d), self.f32(0.0), self.f32(1.0))

    def emit_dither_tri(self, p: int) -> int:
        """Screen-space triangular dither in [-0.5/255, +0.5/255] to prevent 8-bit banding."""
        h1 = self.fract(self.t_f32, self.fmul(self.t_f32, self.fract(self.t_f32, self.dot(p, self.v2c(0.06711056, 0.00583715))), self.f32(52.9829189)))
        p2 = self.fadd(self.t_v2, p, self.v2c(17.0, 31.0))
        h2 = self.fract(self.t_f32, self.fmul(self.t_f32, self.fract(self.t_f32, self.dot(p2, self.v2c(0.06711056, 0.00583715))), self.f32(52.9829189)))
        return self.fmul(self.t_f32, self.fsub(self.t_f32, h1, h2), self.f32(0.5 / 255.0))

    def finalize(self) -> list[int]:
        body: list[list[int]] = [
            inst(OP_CAPABILITY, 1),
            inst(OP_EXT_INST_IMPORT, self.glsl_id, *encode_string_words("GLSL.std.450")),
            inst(OP_MEMORY_MODEL, 0, 1),
            inst(OP_ENTRY_POINT, 4, self.main_id, *encode_string_words("main"), *self.interface_vars),
            inst(OP_EXECUTION_MODE, self.main_id, 7),
        ]
        body.extend(self.decs)
        body.extend(self.types_consts)
        body.extend(self.globals)
        body.extend(self.functions)
        words = [SPV_MAGIC, SPV_VERSION_1_0, 0, self._next_id, 0]
        for ins in body:
            words.extend(ins)
        return words


# ============================================================================
# Shader 1: g_gr_spv_image_uv (Zero-copy UV-subrect + flip + rounded clip)
# ============================================================================
# Reference GLSL 450 (Raven v0.3.0 raven_effect.glsl ABI):
#   layout(set = 0, binding = 0) uniform sampler2D rvn_texture;
#   layout(location = 1) flat in vec4 rvn_v_rect;
#   layout(location = 2) flat in vec4 rvn_v_clip;
#   layout(location = 3) flat in vec4 rvn_v_radii;
#   layout(location = 4) flat in vec4 rvn_v_color;   // premultiplied tint
#   layout(location = 7) flat in uint rvn_v_flags;   // opacity in bits 8..15
#   layout(location = 8) flat in vec4 rvn_v_params;  // (u0, v0, du, dv) - supports flipped du<0 / dv<0
#   layout(location = 0) out vec4 rvn_out;
#
#   void main() {
#       vec2 p = gl_FragCoord.xy;
#       vec2 size = max(rvn_v_rect.zw - rvn_v_rect.xy, vec2(1.0));
#       vec2 norm = (p - rvn_v_rect.xy) / size;
#       vec2 uv = rvn_v_params.xy + norm * rvn_v_params.zw;
#       vec4 tex = texture(rvn_texture, clamp(uv, vec2(0.0), vec2(1.0)));
#       if (p.x < rvn_v_clip.x || p.y < rvn_v_clip.y || p.x >= rvn_v_clip.z || p.y >= rvn_v_clip.w
#           || uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0) discard;
#       float cov = uniform_round_cov(p, rvn_v_rect, size, rvn_v_radii.x);
#       if (cov <= 0.0) discard;
#       vec4 premul = vec4(tex.rgb * tex.a, tex.a) * rvn_v_color;
#       float opacity = float((rvn_v_flags >> 8u) & 255u) / 255.0;
#       rvn_out = premul * (cov * opacity);
#   }


def build_image_uv() -> list[int]:
    b = SpvBuilder()
    v_tex = b.add_sampler2d(0, 0)
    v_fc = b.add_frag_coord()
    v_rect = b.add_in_flat_v4(1)
    v_clip = b.add_in_flat_v4(2)
    v_radii = b.add_in_flat_v4(3)
    v_color = b.add_in_flat_v4(4)
    v_flags = b.add_in_flat_u32(7)
    v_params = b.add_in_flat_v4(8)
    v_out = b.add_out_v4(0)

    b.begin_func(b.t_void, [], fn_id=b.main_id)
    b.label()
    fc = b.load(b.t_v4, v_fc)
    px = b.extract(b.t_f32, fc, 0)
    py = b.extract(b.t_f32, fc, 1)
    p = b.shuffle(b.t_v2, fc, fc, 0, 1)

    rect = b.load(b.t_v4, v_rect)
    r0 = b.shuffle(b.t_v2, rect, rect, 0, 1)
    r1 = b.shuffle(b.t_v2, rect, rect, 2, 3)
    size = b.fmax(b.t_v2, b.fsub(b.t_v2, r1, r0), b.v2c(1.0, 1.0))
    norm = b.fdiv(b.t_v2, b.fsub(b.t_v2, p, r0), size)

    params = b.load(b.t_v4, v_params)
    uv0 = b.shuffle(b.t_v2, params, params, 0, 1)
    uvd = b.shuffle(b.t_v2, params, params, 2, 3)
    uv = b.fadd(b.t_v2, uv0, b.fmul(b.t_v2, norm, uvd))
    uv_clamped = b.fclamp(b.t_v2, uv, b.v2c(0.0, 0.0), b.v2c(1.0, 1.0))

    assert b.t_samp2d is not None
    samp = b.load(b.t_samp2d, v_tex)
    tex = b.emit_r(OP_IMAGE_SAMPLE_IMPLICIT_LOD, b.t_v4, samp, uv_clamped)

    clip = b.load(b.t_v4, v_clip)
    cx0 = b.extract(b.t_f32, clip, 0)
    cy0 = b.extract(b.t_f32, clip, 1)
    cx1 = b.extract(b.t_f32, clip, 2)
    cy1 = b.extract(b.t_f32, clip, 3)
    u = b.extract(b.t_f32, uv, 0)
    v = b.extract(b.t_f32, uv, 1)
    c_clip = b.lor(b.lor(b.flt(px, cx0), b.flt(py, cy0)), b.lor(b.fge(px, cx1), b.fge(py, cy1)))
    c_uv = b.lor(b.lor(b.flt(u, b.f32(0.0)), b.fgt(u, b.f32(1.0))), b.lor(b.flt(v, b.f32(0.0)), b.fgt(v, b.f32(1.0))))
    b.kill_if(b.lor(c_clip, c_uv))

    cov = b.emit_uniform_round_cov(p, r0, r1, size, v_radii)
    b.kill_if(b.fle(cov, b.f32(0.0)))

    ta = b.extract(b.t_f32, tex, 3)
    trgb = b.vmul_s(b.t_v3, b.shuffle(b.t_v3, tex, tex, 0, 1, 2), ta)
    premul = b.construct(
        b.t_v4,
        b.extract(b.t_f32, trgb, 0),
        b.extract(b.t_f32, trgb, 1),
        b.extract(b.t_f32, trgb, 2),
        ta,
    )
    tinted = b.fmul(b.t_v4, premul, b.load(b.t_v4, v_color))
    op = b.emit_opacity(v_flags)
    b.store(v_out, b.vmul_s(b.t_v4, tinted, b.fmul(b.t_f32, cov, op)))
    b.emit(OP_RETURN)
    b.end_func()
    return b.finalize()


# ============================================================================
# Shader 2: g_gr_spv_round_rect (Analytical GPU 8-radius elliptical fill & outline)
# ============================================================================
# Reference GLSL 450:
#   rvn_v_params.xyzw: 4 corners (TL, TR, BR, BL) each packed as exact float32 integer:
#       packed = floor(rx/w * 4092 + 0.5) * 4096 + floor(ry/h * 4092 + 0.5)
#   rvn_v_radii.x: outline thickness in physical pixels (0.0 => solid fill)
#   rvn_v_color: premultiplied fill/stroke RGBA
#
#   float sd_round_box8(vec2 loc, vec2 sz, vec4 rx, vec4 ry) {
#       // Exact match to gr_sd_round_box8_local + gr_sd_ellipse_quadrant
#   }
#   void main() {
#       ...
#       float cov = clamp(0.5 - sd_round_box8(loc, size, rx, ry), 0.0, 1.0);
#       float thick = rvn_v_radii.x;
#       if (thick > 0.0 && size.x > 2.0*thick && size.y > 2.0*thick) {
#           // CSS §5.5 clamped inner radii + sd_round_box8 inner cutout
#           cov *= (1.0 - clamp(0.5 - d_in, 0.0, 1.0));
#       }
#       if (cov <= 0.0) discard;
#       rvn_out = rvn_v_color * (cov * opacity);
#   }


def _emit_sd_round_box8_fn(b: SpvBuilder) -> int:
    fn_id, [loc, sz, rx, ry] = b.begin_func(b.t_f32, [b.t_v2, b.t_v2, b.t_v4, b.t_v4])
    b.label()
    lx = b.extract(b.t_f32, loc, 0)
    ly = b.extract(b.t_f32, loc, 1)
    w = b.extract(b.t_f32, sz, 0)
    h = b.extract(b.t_f32, sz, 1)
    rx0, rx1, rx2, rx3 = (b.extract(b.t_f32, rx, i) for i in range(4))
    ry0, ry1, ry2, ry3 = (b.extract(b.t_f32, ry, i) for i in range(4))
    z = b.f32(0.0)

    # Corner quadrant predicates (mutually exclusive under CSS §5.5 clamping).
    in_tl = b.land(b.land(b.fgt(rx0, z), b.fgt(ry0, z)), b.land(b.flt(lx, rx0), b.flt(ly, ry0)))
    in_tr = b.land(b.land(b.fgt(rx1, z), b.fgt(ry1, z)), b.land(b.fgt(lx, b.fsub(b.t_f32, w, rx1)), b.flt(ly, ry1)))
    in_br = b.land(
        b.land(b.fgt(rx2, z), b.fgt(ry2, z)),
        b.land(b.fgt(lx, b.fsub(b.t_f32, w, rx2)), b.fgt(ly, b.fsub(b.t_f32, h, ry2))),
    )
    in_bl = b.land(b.land(b.fgt(rx3, z), b.fgt(ry3, z)), b.land(b.flt(lx, rx3), b.fgt(ly, b.fsub(b.t_f32, h, ry3))))

    dx_tl, dy_tl = b.fsub(b.t_f32, rx0, lx), b.fsub(b.t_f32, ry0, ly)
    dx_tr, dy_tr = b.fsub(b.t_f32, lx, b.fsub(b.t_f32, w, rx1)), b.fsub(b.t_f32, ry1, ly)
    dx_br, dy_br = b.fsub(b.t_f32, lx, b.fsub(b.t_f32, w, rx2)), b.fsub(b.t_f32, ly, b.fsub(b.t_f32, h, ry2))
    dx_bl, dy_bl = b.fsub(b.t_f32, rx3, lx), b.fsub(b.t_f32, ly, b.fsub(b.t_f32, h, ry3))

    dx = b.select(b.t_f32, in_tl, dx_tl, z)
    dy = b.select(b.t_f32, in_tl, dy_tl, z)
    crx = b.select(b.t_f32, in_tl, rx0, b.f32(1.0))
    cry = b.select(b.t_f32, in_tl, ry0, b.f32(1.0))

    dx = b.select(b.t_f32, in_tr, dx_tr, dx)
    dy = b.select(b.t_f32, in_tr, dy_tr, dy)
    crx = b.select(b.t_f32, in_tr, rx1, crx)
    cry = b.select(b.t_f32, in_tr, ry1, cry)

    dx = b.select(b.t_f32, in_br, dx_br, dx)
    dy = b.select(b.t_f32, in_br, dy_br, dy)
    crx = b.select(b.t_f32, in_br, rx2, crx)
    cry = b.select(b.t_f32, in_br, ry2, cry)

    dx = b.select(b.t_f32, in_bl, dx_bl, dx)
    dy = b.select(b.t_f32, in_bl, dy_bl, dy)
    crx = b.select(b.t_f32, in_bl, rx3, crx)
    cry = b.select(b.t_f32, in_bl, ry3, cry)

    in_corner = b.lor(b.lor(in_tl, in_tr), b.lor(in_br, in_bl))

    # Gradient-normalized ellipse quadrant SDF (exact for circular rx==ry too).
    crx_s = b.fmax(b.t_f32, crx, b.f32(1e-4))
    cry_s = b.fmax(b.t_f32, cry, b.f32(1e-4))
    qx = b.fdiv(b.t_f32, dx, crx_s)
    qy = b.fdiv(b.t_f32, dy, cry_s)
    k0 = b.length(b.construct(b.t_v2, qx, qy))
    gx = b.fdiv(b.t_f32, qx, crx_s)
    gy = b.fdiv(b.t_f32, qy, cry_s)
    k1 = b.fmax(b.t_f32, b.length(b.construct(b.t_v2, gx, gy)), b.f32(1e-9))
    d_ell_nz = b.fdiv(b.t_f32, b.fmul(b.t_f32, k0, b.fsub(b.t_f32, k0, b.f32(1.0))), k1)
    d_ell = b.select(b.t_f32, b.flt(k0, b.f32(1e-6)), b.fneg(b.t_f32, b.fmin(b.t_f32, crx_s, cry_s)), d_ell_nz)

    # Box SDF outside corner quadrants.
    bx = b.fmax(b.t_f32, b.fneg(b.t_f32, lx), b.fsub(b.t_f32, lx, w))
    by = b.fmax(b.t_f32, b.fneg(b.t_f32, ly), b.fsub(b.t_f32, ly, h))
    b_in = b.fmin(b.t_f32, b.fmax(b.t_f32, bx, by), z)
    b_out = b.length(b.construct(b.t_v2, b.fmax(b.t_f32, bx, z), b.fmax(b.t_f32, by, z)))
    d_box = b.fadd(b.t_f32, b_in, b_out)

    d_final = b.select(b.t_f32, in_corner, d_ell, d_box)
    b.emit(OP_RETURN_VALUE, d_final)
    b.end_func()
    return fn_id


def build_round_rect() -> list[int]:
    b = SpvBuilder()
    v_fc = b.add_frag_coord()
    v_rect = b.add_in_flat_v4(1)
    v_clip = b.add_in_flat_v4(2)
    v_radii = b.add_in_flat_v4(3)
    v_color = b.add_in_flat_v4(4)
    v_flags = b.add_in_flat_u32(7)
    v_params = b.add_in_flat_v4(8)
    v_out = b.add_out_v4(0)

    fn_sd8 = _emit_sd_round_box8_fn(b)

    b.begin_func(b.t_void, [], fn_id=b.main_id)
    b.label()
    fc = b.load(b.t_v4, v_fc)
    px = b.extract(b.t_f32, fc, 0)
    py = b.extract(b.t_f32, fc, 1)
    b.emit_clip_check(px, py, v_clip)

    p = b.shuffle(b.t_v2, fc, fc, 0, 1)
    rect = b.load(b.t_v4, v_rect)
    r0 = b.shuffle(b.t_v2, rect, rect, 0, 1)
    r1 = b.shuffle(b.t_v2, rect, rect, 2, 3)
    size = b.fmax(b.t_v2, b.fsub(b.t_v2, r1, r0), b.v2c(1.0, 1.0))
    loc = b.fsub(b.t_v2, p, r0)
    sw = b.extract(b.t_f32, size, 0)
    sh = b.extract(b.t_f32, size, 1)

    # Unpack 4 corners x (12-bit rx_norm, 12-bit ry_norm) from rvn_v_params.
    packed = b.load(b.t_v4, v_params)
    qx = b.floor(b.t_v4, b.vmul_s(b.t_v4, packed, b.f32(1.0 / 4096.0)))
    qy = b.fsub(b.t_v4, packed, b.vmul_s(b.t_v4, qx, b.f32(4096.0)))
    rx = b.vmul_s(b.t_v4, qx, b.fmul(b.t_f32, b.f32(1.0 / 4092.0), sw))
    ry = b.vmul_s(b.t_v4, qy, b.fmul(b.t_f32, b.f32(1.0 / 4092.0), sh))

    d_out = b.call(b.t_f32, fn_sd8, loc, size, rx, ry)
    cov_out = b.fclamp(b.t_f32, b.fsub(b.t_f32, b.f32(0.5), d_out), b.f32(0.0), b.f32(1.0))
    b.kill_if(b.fle(cov_out, b.f32(0.0)))

    # Optional outline cutout when rvn_v_radii.x > 0 and inner box is non-empty.
    thick = b.extract(b.t_f32, b.load(b.t_v4, v_radii), 0)
    two_t = b.fmul(b.t_f32, thick, b.f32(2.0))
    iw = b.fsub(b.t_f32, sw, two_t)
    ih = b.fsub(b.t_f32, sh, two_t)
    do_in = b.land(b.fgt(thick, b.f32(0.0)), b.land(b.fgt(iw, b.f32(0.0)), b.fgt(ih, b.f32(0.0))))

    blk_pre = b.new_id()
    blk_in = b.new_id()
    blk_merge = b.new_id()
    b.emit(OP_BRANCH, blk_pre)
    b.label(blk_pre)
    b.emit(OP_SELECTION_MERGE, blk_merge, 0)
    b.emit(OP_BRANCH_CONDITIONAL, do_in, blk_in, blk_merge)

    b.label(blk_in)
    tv4 = b.construct(b.t_v4, thick, thick, thick, thick)
    irx_raw = b.fmax(b.t_v4, b.fsub(b.t_v4, rx, tv4), b.v4c(0.0, 0.0, 0.0, 0.0))
    iry_raw = b.fmax(b.t_v4, b.fsub(b.t_v4, ry, tv4), b.v4c(0.0, 0.0, 0.0, 0.0))
    # CSS §5.1 zeroing + §5.5 overlap reduction on inner radii.
    irx_c = []
    iry_c = []
    z = b.f32(0.0)
    for k in range(4):
        cx = b.extract(b.t_f32, irx_raw, k)
        cy = b.extract(b.t_f32, iry_raw, k)
        nz = b.land(b.fgt(cx, z), b.fgt(cy, z))
        irx_c.append(b.select(b.t_f32, nz, cx, z))
        iry_c.append(b.select(b.t_f32, nz, cy, z))
    eps = b.f32(1e-6)
    f = b.f32(1.0)
    f = b.fmin(b.t_f32, f, b.fdiv(b.t_f32, iw, b.fmax(b.t_f32, b.fadd(b.t_f32, irx_c[0], irx_c[1]), eps)))
    f = b.fmin(b.t_f32, f, b.fdiv(b.t_f32, iw, b.fmax(b.t_f32, b.fadd(b.t_f32, irx_c[3], irx_c[2]), eps)))
    f = b.fmin(b.t_f32, f, b.fdiv(b.t_f32, ih, b.fmax(b.t_f32, b.fadd(b.t_f32, iry_c[0], iry_c[3]), eps)))
    f = b.fmin(b.t_f32, f, b.fdiv(b.t_f32, ih, b.fmax(b.t_f32, b.fadd(b.t_f32, iry_c[1], iry_c[2]), eps)))
    irx_v = b.vmul_s(b.t_v4, b.construct(b.t_v4, *irx_c), f)
    iry_v = b.vmul_s(b.t_v4, b.construct(b.t_v4, *iry_c), f)
    in_loc = b.fsub(b.t_v2, loc, b.construct(b.t_v2, thick, thick))
    in_sz = b.construct(b.t_v2, iw, ih)
    d_in = b.call(b.t_f32, fn_sd8, in_loc, in_sz, irx_v, iry_v)
    in_cov = b.fclamp(b.t_f32, b.fsub(b.t_f32, b.f32(0.5), d_in), z, b.f32(1.0))
    cov_ring = b.fmul(b.t_f32, cov_out, b.fsub(b.t_f32, b.f32(1.0), in_cov))
    b.emit(OP_BRANCH, blk_merge)

    b.label(blk_merge)
    cov = b.emit_r(OP_PHI, b.t_f32, cov_out, blk_pre, cov_ring, blk_in)
    b.kill_if(b.fle(cov, z))

    op = b.emit_opacity(v_flags)
    b.store(v_out, b.vmul_s(b.t_v4, b.load(b.t_v4, v_color), b.fmul(b.t_f32, cov, op)))
    b.emit(OP_RETURN)
    b.end_func()
    return b.finalize()


# ============================================================================
# Shader 3: g_gr_spv_grad_linear (Analytical 2-stop GPU linear gradient)
# ============================================================================
# Reference GLSL 450:
#   rvn_v_color:  stop 0 premultiplied RGBA (with opacity applied)
#   rvn_v_color2: stop 1 premultiplied RGBA (with opacity applied)
#   rvn_v_radii.x: uniform circular corner radius (physical pixels)
#   rvn_v_params: (A, B, C, repeating_flag) where u = uv.x*A + uv.y*B + C
#
#   void main() {
#       ...
#       float u = uv.x * params.x + uv.y * params.y + params.z;
#       float f = (params.w > 0.5) ? fract(u) : clamp(u, 0.0, 1.0);
#       vec4 col = mix(rvn_v_color, rvn_v_color2, vec4(f));
#       // Triangular screen-space dither on RGB to prevent 8-bit banding.
#       rvn_out = clamp(col + vec4(vec3(dither * col.a), 0.0), 0.0, 1.0) * (cov * opacity);
#   }


def build_grad_linear() -> list[int]:
    b = SpvBuilder()
    v_fc = b.add_frag_coord()
    v_rect = b.add_in_flat_v4(1)
    v_clip = b.add_in_flat_v4(2)
    v_radii = b.add_in_flat_v4(3)
    v_c0 = b.add_in_flat_v4(4)
    v_c1 = b.add_in_flat_v4(5)
    v_flags = b.add_in_flat_u32(7)
    v_params = b.add_in_flat_v4(8)
    v_out = b.add_out_v4(0)

    b.begin_func(b.t_void, [], fn_id=b.main_id)
    b.label()
    fc = b.load(b.t_v4, v_fc)
    b.emit_clip_check(b.extract(b.t_f32, fc, 0), b.extract(b.t_f32, fc, 1), v_clip)
    p = b.shuffle(b.t_v2, fc, fc, 0, 1)

    rect = b.load(b.t_v4, v_rect)
    r0 = b.shuffle(b.t_v2, rect, rect, 0, 1)
    r1 = b.shuffle(b.t_v2, rect, rect, 2, 3)
    size = b.fmax(b.t_v2, b.fsub(b.t_v2, r1, r0), b.v2c(1.0, 1.0))

    cov = b.emit_uniform_round_cov(p, r0, r1, size, v_radii)
    b.kill_if(b.fle(cov, b.f32(0.0)))

    uv = b.fdiv(b.t_v2, b.fsub(b.t_v2, p, r0), size)
    params = b.load(b.t_v4, v_params)
    ab = b.shuffle(b.t_v2, params, params, 0, 1)
    c_off = b.extract(b.t_f32, params, 2)
    rep = b.extract(b.t_f32, params, 3)
    u = b.fadd(b.t_f32, b.dot(uv, ab), c_off)
    f_clamp = b.fclamp(b.t_f32, u, b.f32(0.0), b.f32(1.0))
    f0 = b.fract(b.t_f32, u)
    du_px = b.length(b.fdiv(b.t_v2, ab, size))
    du_c = b.fclamp(b.t_f32, du_px, b.f32(1e-6), b.f32(1.0))
    h = b.fmul(b.t_f32, du_c, b.f32(0.5))
    lo = b.fmax(b.t_f32, b.fsub(b.t_f32, h, f0), b.f32(0.0))
    hi = b.fmax(b.t_f32, b.fsub(b.t_f32, f0, b.fsub(b.t_f32, b.f32(1.0), h)), b.f32(0.0))
    f_rep = b.fclamp(
        b.t_f32,
        b.fadd(b.t_f32, f0, b.fdiv(b.t_f32, b.fsub(b.t_f32, lo, hi), du_c)),
        b.f32(0.0),
        b.f32(1.0),
    )
    f = b.select(b.t_f32, b.fgt(rep, b.f32(0.5)), f_rep, f_clamp)

    fv4 = b.construct(b.t_v4, f, f, f, f)
    col = b.fmix(b.t_v4, b.load(b.t_v4, v_c0), b.load(b.t_v4, v_c1), fv4)
    dith = b.fmul(b.t_f32, b.emit_dither_tri(p), b.extract(b.t_f32, col, 3))
    col_d = b.fclamp(
        b.t_v4,
        b.fadd(b.t_v4, col, b.construct(b.t_v4, dith, dith, dith, b.f32(0.0))),
        b.v4c(0.0, 0.0, 0.0, 0.0),
        b.v4c(1.0, 1.0, 1.0, 1.0),
    )
    op = b.emit_opacity(v_flags)
    b.store(v_out, b.vmul_s(b.t_v4, col_d, b.fmul(b.t_f32, cov, op)))
    b.emit(OP_RETURN)
    b.end_func()
    return b.finalize()


# ============================================================================
# Shader 4: g_gr_spv_grad_radial (Analytical 2-stop GPU radial gradient)
# ============================================================================
# Reference GLSL 450:
#   rvn_v_color:  stop 0 premultiplied RGBA (with opacity applied)
#   rvn_v_color2: stop 1 premultiplied RGBA (with opacity applied)
#   rvn_v_radii.x: uniform circular corner radius (physical pixels)
#   rvn_v_params: (cx, cy, +-1/(rx*p1), 1/(ry*p1)) — negative params.z encodes repeating!


def build_grad_radial() -> list[int]:
    b = SpvBuilder()
    v_fc = b.add_frag_coord()
    v_rect = b.add_in_flat_v4(1)
    v_clip = b.add_in_flat_v4(2)
    v_radii = b.add_in_flat_v4(3)
    v_c0 = b.add_in_flat_v4(4)
    v_c1 = b.add_in_flat_v4(5)
    v_flags = b.add_in_flat_u32(7)
    v_params = b.add_in_flat_v4(8)
    v_out = b.add_out_v4(0)

    b.begin_func(b.t_void, [], fn_id=b.main_id)
    b.label()
    fc = b.load(b.t_v4, v_fc)
    b.emit_clip_check(b.extract(b.t_f32, fc, 0), b.extract(b.t_f32, fc, 1), v_clip)
    p = b.shuffle(b.t_v2, fc, fc, 0, 1)

    rect = b.load(b.t_v4, v_rect)
    r0 = b.shuffle(b.t_v2, rect, rect, 0, 1)
    r1 = b.shuffle(b.t_v2, rect, rect, 2, 3)
    size = b.fmax(b.t_v2, b.fsub(b.t_v2, r1, r0), b.v2c(1.0, 1.0))

    cov = b.emit_uniform_round_cov(p, r0, r1, size, v_radii)
    b.kill_if(b.fle(cov, b.f32(0.0)))

    uv = b.fdiv(b.t_v2, b.fsub(b.t_v2, p, r0), size)
    params = b.load(b.t_v4, v_params)
    ctr = b.shuffle(b.t_v2, params, params, 0, 1)
    inv_r = b.shuffle(b.t_v2, params, params, 2, 3)
    d = b.fmul(b.t_v2, b.fsub(b.t_v2, uv, ctr), inv_r)
    u = b.length(d)
    f_clamp = b.fclamp(b.t_f32, u, b.f32(0.0), b.f32(1.0))
    f0 = b.fract(b.t_f32, u)
    grad_u = b.fdiv(b.t_v2, b.fmul(b.t_v2, d, inv_r), size)
    du_px = b.fdiv(b.t_f32, b.length(grad_u), b.fmax(b.t_f32, u, b.f32(1e-6)))
    du_c = b.fclamp(b.t_f32, du_px, b.f32(1e-6), b.f32(1.0))
    h = b.fmul(b.t_f32, du_c, b.f32(0.5))
    lo_raw = b.fmax(b.t_f32, b.fsub(b.t_f32, h, f0), b.f32(0.0))
    lo = b.select(b.t_f32, b.fge(u, h), lo_raw, b.f32(0.0))
    hi = b.fmax(b.t_f32, b.fsub(b.t_f32, f0, b.fsub(b.t_f32, b.f32(1.0), h)), b.f32(0.0))
    f_rep = b.fclamp(
        b.t_f32,
        b.fadd(b.t_f32, f0, b.fdiv(b.t_f32, b.fsub(b.t_f32, lo, hi), du_c)),
        b.f32(0.0),
        b.f32(1.0),
    )
    is_rep = b.flt(b.extract(b.t_f32, params, 2), b.f32(0.0))
    f = b.select(b.t_f32, is_rep, f_rep, f_clamp)

    fv4 = b.construct(b.t_v4, f, f, f, f)
    col = b.fmix(b.t_v4, b.load(b.t_v4, v_c0), b.load(b.t_v4, v_c1), fv4)
    dith = b.fmul(b.t_f32, b.emit_dither_tri(p), b.extract(b.t_f32, col, 3))
    col_d = b.fclamp(
        b.t_v4,
        b.fadd(b.t_v4, col, b.construct(b.t_v4, dith, dith, dith, b.f32(0.0))),
        b.v4c(0.0, 0.0, 0.0, 0.0),
        b.v4c(1.0, 1.0, 1.0, 1.0),
    )
    op = b.emit_opacity(v_flags)
    b.store(v_out, b.vmul_s(b.t_v4, col_d, b.fmul(b.t_f32, cov, op)))
    b.emit(OP_RETURN)
    b.end_func()
    return b.finalize()


# ============================================================================
# Shader 5: g_gr_spv_shadow (Analytical GPU Gaussian rounded outer & inset shadow)
# ============================================================================
# Reference GLSL 450:
#   rvn_v_color:  shadow premultiplied RGBA
#   rvn_v_color2: (mode, ox_norm, oy_norm, 1.0)
#       mode < 0.25 => outer shadow (no cutout)
#       0.25 <= mode < 0.75 => outer shadow with self-cutout
#       mode >= 0.75 => inset shadow (outer clipped by rvn_v_radii.x, hole offset by (ox_norm-0.5)*2*size)
#   rvn_v_radii.x: 0.0 for outer shadow; outer corner radius (physical pixels) for inset shadow
#   rvn_v_params: (pad_or_spread / tot_w, pad_or_spread / tot_h, inner_rad / tot_w, sigma / tot_w)


def _emit_erf_fn(b: SpvBuilder) -> int:
    fn_id, [x] = b.begin_func(b.t_f32, [b.t_f32])
    b.label()
    s = b.select(b.t_f32, b.flt(x, b.f32(0.0)), b.f32(-1.0), b.f32(1.0))
    t = b.fmin(b.t_f32, b.fabs(b.t_f32, x), b.f32(6.0))
    p = b.fadd(b.t_f32, b.f32(0.000972), b.fmul(b.t_f32, t, b.f32(0.078108)))
    p = b.fadd(b.t_f32, b.f32(0.230389), b.fmul(b.t_f32, t, p))
    p = b.fadd(b.t_f32, b.f32(0.278393), b.fmul(b.t_f32, t, p))
    p = b.fadd(b.t_f32, b.f32(1.0), b.fmul(b.t_f32, t, p))
    p2 = b.fmul(b.t_f32, p, p)
    p4 = b.fmul(b.t_f32, p2, p2)
    res = b.fmul(b.t_f32, s, b.fsub(b.t_f32, b.f32(1.0), b.fdiv(b.t_f32, b.f32(1.0), p4)))
    b.emit(OP_RETURN_VALUE, res)
    b.end_func()
    return fn_id


def _emit_erf_interval_fn(b: SpvBuilder, fn_erf: int) -> int:
    fn_id, [coord, x0, x1, inv_s2] = b.begin_func(b.t_f32, [b.t_f32, b.t_f32, b.t_f32, b.t_f32])
    b.label()
    ea = b.call(b.t_f32, fn_erf, b.fmul(b.t_f32, b.fsub(b.t_f32, coord, x0), inv_s2))
    eb = b.call(b.t_f32, fn_erf, b.fmul(b.t_f32, b.fsub(b.t_f32, coord, x1), inv_s2))
    v = b.fclamp(b.t_f32, b.fmul(b.t_f32, b.f32(0.5), b.fsub(b.t_f32, ea, eb)), b.f32(0.0), b.f32(1.0))
    res = b.select(b.t_f32, b.fle(x1, x0), b.f32(0.0), v)
    b.emit(OP_RETURN_VALUE, res)
    b.end_func()
    return fn_id


def _emit_shadow_box_alpha_fn(b: SpvBuilder, fn_erf: int, fn_int: int) -> int:
    fn_id, [lx, ly, bw, bh, rad_in, sigma] = b.begin_func(
        b.t_f32, [b.t_f32, b.t_f32, b.t_f32, b.t_f32, b.t_f32, b.t_f32]
    )
    b.label()
    z = b.f32(0.0)
    inv_s2 = b.fdiv(b.t_f32, b.f32(1.0), b.fmul(b.t_f32, b.fmax(b.t_f32, sigma, b.f32(0.01)), b.f32(1.41421356)))
    r = b.fmin(b.t_f32, b.fmax(b.t_f32, rad_in, z), b.fmul(b.t_f32, b.fmin(b.t_f32, bw, bh), b.f32(0.5)))

    # Fast exact 2D separable Gaussian integral when r < 0.5.
    is_sharp = b.flt(r, b.f32(0.5))
    blk_sharp = b.new_id()
    blk_round = b.new_id()
    blk_done = b.new_id()
    b.emit(OP_SELECTION_MERGE, blk_done, 0)
    b.emit(OP_BRANCH_CONDITIONAL, is_sharp, blk_sharp, blk_round)

    b.label(blk_sharp)
    ax = b.call(b.t_f32, fn_int, lx, z, bw, inv_s2)
    ay = b.call(b.t_f32, fn_int, ly, z, bh, inv_s2)
    res_sharp = b.fmul(b.t_f32, ax, ay)
    b.emit(OP_BRANCH, blk_done)

    # 8-slice exact horizontal erf integral for rounded box (matches C shadow_rounded8_alpha).
    b.label(blk_round)
    span = b.fmul(b.t_f32, b.f32(2.5), sigma)
    y_lo = b.fmax(b.t_f32, z, b.fsub(b.t_f32, ly, span))
    y_hi = b.fmin(b.t_f32, bh, b.fadd(b.t_f32, ly, span))
    empty = b.fle(y_hi, y_lo)
    blk_loop_pre = b.new_id()
    blk_round_merge = b.new_id()
    b.emit(OP_SELECTION_MERGE, blk_round_merge, 0)
    b.emit(OP_BRANCH_CONDITIONAL, empty, blk_round_merge, blk_loop_pre)

    b.label(blk_loop_pre)
    dy = b.fmul(b.t_f32, b.fsub(b.t_f32, y_hi, y_lo), b.f32(0.125))
    r2 = b.fmul(b.t_f32, r, r)
    bh_mr = b.fsub(b.t_f32, bh, r)

    blk_hdr = b.new_id()
    blk_body = b.new_id()
    blk_cont = b.new_id()
    blk_lmerge = b.new_id()
    b.emit(OP_BRANCH, blk_hdr)

    b.label(blk_hdr)
    s_next_id = b.new_id()
    sum_next_id = b.new_id()
    s_phi = b.emit_r(OP_PHI, b.t_u32, b.u32(0), blk_loop_pre, s_next_id, blk_cont)
    sum_phi = b.emit_r(OP_PHI, b.t_f32, z, blk_loop_pre, sum_next_id, blk_cont)
    cond = b.ult(s_phi, b.u32(8))
    b.emit(OP_LOOP_MERGE, blk_lmerge, blk_cont, 0)
    b.emit(OP_BRANCH_CONDITIONAL, cond, blk_body, blk_lmerge)

    b.label(blk_body)
    sf = b.emit_r(OP_CONVERT_U_TO_F, b.t_f32, s_phi)
    ya = b.fadd(b.t_f32, y_lo, b.fmul(b.t_f32, sf, dy))
    yb = b.fadd(b.t_f32, ya, dy)
    ym = b.fmul(b.t_f32, b.f32(0.5), b.fadd(b.t_f32, ya, yb))
    dy_c = b.fmax(b.t_f32, z, b.fmax(b.t_f32, b.fsub(b.t_f32, r, ym), b.fsub(b.t_f32, ym, bh_mr)))
    q = b.fmax(b.t_f32, z, b.fsub(b.t_f32, r2, b.fmul(b.t_f32, dy_c, dy_c)))
    inset_x = b.fsub(b.t_f32, r, b.sqrt(b.t_f32, q))
    row_x0 = inset_x
    row_x1 = b.fsub(b.t_f32, bw, inset_x)
    ey_b = b.call(b.t_f32, fn_erf, b.fmul(b.t_f32, b.fsub(b.t_f32, yb, ly), inv_s2))
    ey_a = b.call(b.t_f32, fn_erf, b.fmul(b.t_f32, b.fsub(b.t_f32, ya, ly), inv_s2))
    wy = b.fmax(b.t_f32, z, b.fmul(b.t_f32, b.f32(0.5), b.fsub(b.t_f32, ey_b, ey_a)))
    wx = b.call(b.t_f32, fn_int, lx, row_x0, row_x1, inv_s2)
    b.emit(OP_F_ADD, b.t_f32, sum_next_id, sum_phi, b.fmul(b.t_f32, wy, wx))
    b.emit(OP_BRANCH, blk_cont)

    b.label(blk_cont)
    b.emit(OP_I_ADD, b.t_u32, s_next_id, s_phi, b.u32(1))
    b.emit(OP_BRANCH, blk_hdr)

    b.label(blk_lmerge)
    res_loop = b.fclamp(b.t_f32, sum_phi, z, b.f32(1.0))
    b.emit(OP_BRANCH, blk_round_merge)

    b.label(blk_round_merge)
    res_round = b.emit_r(OP_PHI, b.t_f32, z, blk_round, res_loop, blk_lmerge)
    b.emit(OP_BRANCH, blk_done)

    b.label(blk_done)
    res_all = b.emit_r(OP_PHI, b.t_f32, res_sharp, blk_sharp, res_round, blk_round_merge)
    b.emit(OP_RETURN_VALUE, res_all)
    b.end_func()
    return fn_id


def build_shadow() -> list[int]:
    b = SpvBuilder()
    v_fc = b.add_frag_coord()
    v_rect = b.add_in_flat_v4(1)
    v_clip = b.add_in_flat_v4(2)
    v_radii = b.add_in_flat_v4(3)
    v_color = b.add_in_flat_v4(4)
    v_color2 = b.add_in_flat_v4(5)
    v_flags = b.add_in_flat_u32(7)
    v_params = b.add_in_flat_v4(8)
    v_out = b.add_out_v4(0)

    fn_erf = _emit_erf_fn(b)
    fn_int = _emit_erf_interval_fn(b, fn_erf)
    fn_sbox = _emit_shadow_box_alpha_fn(b, fn_erf, fn_int)

    b.begin_func(b.t_void, [], fn_id=b.main_id)
    b.label()
    fc = b.load(b.t_v4, v_fc)
    b.emit_clip_check(b.extract(b.t_f32, fc, 0), b.extract(b.t_f32, fc, 1), v_clip)
    p = b.shuffle(b.t_v2, fc, fc, 0, 1)

    rect = b.load(b.t_v4, v_rect)
    r0 = b.shuffle(b.t_v2, rect, rect, 0, 1)
    r1 = b.shuffle(b.t_v2, rect, rect, 2, 3)
    size = b.fmax(b.t_v2, b.fsub(b.t_v2, r1, r0), b.v2c(1.0, 1.0))
    sw = b.extract(b.t_f32, size, 0)
    sh = b.extract(b.t_f32, size, 1)
    loc = b.fsub(b.t_v2, p, r0)
    lx_raw = b.extract(b.t_f32, loc, 0)
    ly_raw = b.extract(b.t_f32, loc, 1)

    c2 = b.load(b.t_v4, v_color2)
    mode = b.extract(b.t_f32, c2, 0)
    ox_n = b.extract(b.t_f32, c2, 1)
    oy_n = b.extract(b.t_f32, c2, 2)
    is_inset = b.fge(mode, b.f32(0.75))
    is_cutout = b.land(b.fge(mode, b.f32(0.25)), b.flt(mode, b.f32(0.75)))

    params = b.load(b.t_v4, v_params)
    pad_x = b.fmul(b.t_f32, b.extract(b.t_f32, params, 0), sw)
    pad_y = b.fmul(b.t_f32, b.extract(b.t_f32, params, 1), sh)
    rad = b.fmul(b.t_f32, b.extract(b.t_f32, params, 2), sw)
    sigma = b.fmul(b.t_f32, b.extract(b.t_f32, params, 3), sw)

    # Box dimensions: for outer shadow, (sw - 2*pad_x, sh - 2*pad_y);
    # for inset shadow, hole is (sw - 2*spread, sh - 2*spread) shifted by (ox, oy).
    bw = b.fmax(b.t_f32, b.fsub(b.t_f32, sw, b.fmul(b.t_f32, pad_x, b.f32(2.0))), b.f32(0.0))
    bh = b.fmax(b.t_f32, b.fsub(b.t_f32, sh, b.fmul(b.t_f32, pad_y, b.f32(2.0))), b.f32(0.0))
    ox_px = b.select(
        b.t_f32,
        is_inset,
        b.fmul(b.t_f32, b.fsub(b.t_f32, ox_n, b.f32(0.5)), b.fmul(b.t_f32, b.f32(2.0), sw)),
        b.f32(0.0),
    )
    oy_px = b.select(
        b.t_f32,
        is_inset,
        b.fmul(b.t_f32, b.fsub(b.t_f32, oy_n, b.f32(0.5)), b.fmul(b.t_f32, b.f32(2.0), sh)),
        b.f32(0.0),
    )
    bx = b.fsub(b.t_f32, b.fsub(b.t_f32, lx_raw, pad_x), ox_px)
    by = b.fsub(b.t_f32, b.fsub(b.t_f32, ly_raw, pad_y), oy_px)

    s_alpha = b.call(b.t_f32, fn_sbox, bx, by, bw, bh, rad, sigma)

    # Outer clip coverage for inset shadow (uniform rounded box using rvn_v_radii.x).
    outer_cov = b.emit_uniform_round_cov(p, r0, r1, size, v_radii)
    cov_inset = b.fmul(b.t_f32, outer_cov, b.fsub(b.t_f32, b.f32(1.0), s_alpha))

    # Self-cutout coverage for outer shadow (uniform rounded box at (pad_x, pad_y, bw, bh, rad)).
    b_half = b.construct(b.t_v2, b.fmul(b.t_f32, bw, b.f32(0.5)), b.fmul(b.t_f32, bh, b.f32(0.5)))
    b_ctr = b.construct(
        b.t_v2,
        b.fadd(b.t_f32, pad_x, b.extract(b.t_f32, b_half, 0)),
        b.fadd(b.t_f32, pad_y, b.extract(b.t_f32, b_half, 1)),
    )
    rc = b.fmin(b.t_f32, rad, b.fmin(b.t_f32, b.extract(b.t_f32, b_half, 0), b.extract(b.t_f32, b_half, 1)))
    rcv2 = b.construct(b.t_v2, rc, rc)
    q = b.fadd(b.t_v2, b.fsub(b.t_v2, b.fabs(b.t_v2, b.fsub(b.t_v2, loc, b_ctr)), b_half), rcv2)
    d_cut = b.fsub(
        b.t_f32,
        b.fadd(
            b.t_f32,
            b.fmin(b.t_f32, b.fmax(b.t_f32, b.extract(b.t_f32, q, 0), b.extract(b.t_f32, q, 1)), b.f32(0.0)),
            b.length(b.fmax(b.t_v2, q, b.v2c(0.0, 0.0))),
        ),
        rc,
    )
    in_cut = b.fclamp(b.t_f32, b.fsub(b.t_f32, b.f32(0.5), d_cut), b.f32(0.0), b.f32(1.0))
    cov_outer = b.select(b.t_f32, is_cutout, b.fmul(b.t_f32, s_alpha, b.fsub(b.t_f32, b.f32(1.0), in_cut)), s_alpha)

    cov = b.select(b.t_f32, is_inset, cov_inset, cov_outer)
    b.kill_if(b.fle(cov, b.f32(0.0)))

    op = b.emit_opacity(v_flags)
    b.store(v_out, b.vmul_s(b.t_v4, b.load(b.t_v4, v_color), b.fmul(b.t_f32, cov, op)))
    b.emit(OP_RETURN)
    b.end_func()
    return b.finalize()


def format_array(name: str, comment: str, words: list[int]) -> str:
    lines = [f"// {comment}", f"static const uint32_t {name}[] = {{"]
    for i in range(0, len(words), 8):
        chunk = ", ".join(f"0x{w:08X}u" for w in words[i : i + 8])
        lines.append(f"    {chunk},")
    lines.append("};")
    return "\n".join(lines)


def generate_header() -> str:
    shaders = [
        (
            "g_gr_spv_image_uv",
            "Zero-copy GPU UV-subrect, negative-scale UV flip, and uniform rounded-clip texture sampler.",
            build_image_uv(),
        ),
        (
            "g_gr_spv_round_rect",
            "Analytical gradient-normalized SDF for 4-corner & 8-radius elliptical solid fills and outlines.",
            build_round_rect(),
        ),
        (
            "g_gr_spv_grad_linear",
            "Analytical GPU 2-stop linear / repeating-linear gradient with premultiplied sRGB + dither.",
            build_grad_linear(),
        ),
        (
            "g_gr_spv_grad_radial",
            "Analytical GPU 2-stop radial / repeating-radial gradient with premultiplied sRGB + dither.",
            build_grad_radial(),
        ),
        (
            "g_gr_spv_shadow",
            "Analytical GPU Gaussian rounded-rect outer (optional self-cutout) and inset shadow.",
            build_shadow(),
        ),
    ]
    sections = [
        "// SPDX-License-Identifier: Apache-2.0",
        "// Copyright (c) 2026 Lemon4ksan",
        "",
        "// AUTO-GENERATED by `python tools/gen_shaders.py` — do not edit manually.",
        "// Precompiled SPIR-V 1.0 fragment shaders matching Raven v0.3.0",
        "// `raven_effect.glsl` ABI for zero-copy GPU rendering on Vulkan.",
        "// Backends without SPIR-V shaders (Metal, Null) use pure-C11 fallbacks in",
        "// `shim/raven_compositor.h` / `shim/raven_bridge.c`.",
        "",
        "#ifndef GOOSE_RAVEN_SHADERS_SPV_H",
        "#define GOOSE_RAVEN_SHADERS_SPV_H",
        "",
        "#include <stdint.h>",
        "",
    ]
    for name, comment, words in shaders:
        sections.append(format_array(name, comment, words))
        sections.append("")
    sections.append("#endif /* GOOSE_RAVEN_SHADERS_SPV_H */")
    return "\n".join(sections) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate or verify shim/raven_shaders_spv.h.")
    parser.add_argument("--check", action="store_true", help="Exit non-zero if generated header differs.")
    args = parser.parse_args()

    repo_root = Path(__file__).resolve().parent.parent
    out_path = repo_root / "shim" / "raven_shaders_spv.h"
    content = generate_header()

    if args.check:
        if not out_path.is_file():
            print(f"ERROR: {out_path} does not exist.", file=sys.stderr)
            return 1
        existing = out_path.read_text(encoding="utf-8")
        if existing != content:
            print(
                "ERROR: shim/raven_shaders_spv.h is out of date; run `python tools/gen_shaders.py`.",
                file=sys.stderr,
            )
            return 1
        print("OK: shim/raven_shaders_spv.h is up to date.")
        return 0

    out_path.write_text(content, encoding="utf-8", newline="\n")
    print(f"Wrote {out_path} ({len(content)} bytes).")
    return 0


if __name__ == "__main__":
    sys.exit(main())
