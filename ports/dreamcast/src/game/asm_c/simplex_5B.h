/* Havok simplex solver (character proxy): what its native parts share. State s: planes held {id, surface, interaction} x 4, count + 0x30,
 * time + 0x34, input + 0x38, output + 0x3C. Surface (64 bytes): plane, velocity + 0x10, friction + 0x20 / 24 / 28, + 0x2C most speed kept.
 * Interaction (16 bytes): touched, -, cost + 4, penalty + 8, in use + 0xC. */
#pragma once
#include "ee_root.h"
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define IN static inline __attribute__((always_inline))
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
#define U8(a) (*(uint8_t *)(uintptr_t)(a))
struct V4 { f32 x, y, z, w; };
IN f32 bits(u32 u) { union { u32 u; f32 f; } v = { u }; return v.f; }
IN const V4 &at4(u32 a) { return *(const V4 *)(uintptr_t)a; }
IN void copy4(u32 d, u32 s) { const u32 a = W(s), b = W(s + 4), c = W(s + 8), e = W(s + 12); W(d) = a; W(d + 4) = b; W(d + 8) = c; W(d + 12) = e; }
IN void set4(V4 &d, const V4 &v) { const f32 x = v.x, y = v.y, z = v.z, w = v.w; d.x = x; d.y = y; d.z = z; d.w = w; }
IN f32 dot3(const V4 &a, const V4 &b) { return (a.x * b.x + a.y * b.y) + a.z * b.z; }
IN V4 sub4(const V4 &a, const V4 &b) { return { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }; }
IN V4 mul4(const V4 &a, f32 k) { return { a.x * k, a.y * k, a.z * k, a.w * k }; }
IN V4 off4(const V4 &a, const V4 &b, f32 k) { return { a.x - b.x * k, a.y - b.y * k, a.z - b.z * k, a.w - b.w * k }; }
IN V4 add4(const V4 &a, const V4 &b, f32 k) { return { a.x + b.x * k, a.y + b.y * k, a.z + b.z * k, a.w + b.w * k }; }
IN void put4(u32 d, const V4 &v) { F(d) = v.x; F(d + 4) = v.y; F(d + 8) = v.z; F(d + 12) = v.w; }
IN V4 ld4(u32 a) { return { F(a), F(a + 4), F(a + 8), F(a + 12) }; }
#define SX_EPS bits(0x34000000u)
extern "C" { void func_005B0D58(u32 s, u32 surf, u32 vin, u32 vout); void func_005B0FF0(u32 s, u32 a, u32 b, u32 vin, u32 vout);
void func_005B1388(u32 s, u32 a, u32 b, u32 c, u32 one, u32 vin, u32 vout); void func_005B0C28(u32 s); void func_005B1620(u32 in, u32 out); }
