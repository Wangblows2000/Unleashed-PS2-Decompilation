/* The game's vector class (three floats, table 0x84A2C0 at +0xC) and its operations in the original's order of sums. */
#pragma once
#include "ee_root.h"
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
struct V3 { f32 x, y, z; };
#define V_INL static inline __attribute__((always_inline))
V_INL V3 v_get(u32 a) { const f32 *p = (const f32 *)(uintptr_t)a; return { p[0], p[1], p[2] }; }
V_INL void v_obj(u32 d, const V3 &v) { f32 *p = (f32 *)(uintptr_t)d; ((u32 *)p)[3] = 0x0084A2C0u; p[0] = v.x; p[1] = v.y; p[2] = v.z; }
V_INL V3 v_sub(const V3 &a, const V3 &b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
V_INL V3 v_add(const V3 &a, const V3 &b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
V_INL V3 v_mul(const V3 &a, f32 k) { return { a.x * k, a.y * k, a.z * k }; }
V_INL f32 v_dot(const V3 &a, const V3 &b) { return a.y * b.y + a.x * b.x + a.z * b.z; }
V_INL V3 v_cross(const V3 &a, const V3 &b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
V_INL V3 v_unit(const V3 &a) {   /* 0x517F30: 0 stays 0 */
    const f32 s = v_dot(a, a);
    if (s == 0.0f) return { 0.0f, 0.0f, 0.0f };
    return v_mul(a, 1.0f / ee_root(s));
}
V_INL f32 v_len(const V3 &a) { return ee_root(v_dot(a, a)); }
/* div.s: x / 0 = the largest float with the signs' product */
V_INL f32 ee_div(f32 a, f32 b) {
    if (__builtin_expect(b == 0.0f, 0)) { union { f32 f; u32 u; } p = { a }, q = { b }; p.u = ((p.u ^ q.u) & 0x80000000u) | 0x7F7FFFFFu; return p.f; }
    return a / b;
}
