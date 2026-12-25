/* 2D node fitting (0x28B990, 0x28BCD0): node +0 kind (>= 2: fitted), corners +0xC / +0x10 / +0x18 / +0x1C, size in pixels +0x50 / +0x54, flags +0x58,
 * mode +0x5C (+0x70 for kinds >= 3 in 0x28BCD0). The screen's size: gp - 0x6B60 / - 0x6B5C (0x28F7D0 / 0x28F7E0). */
#pragma once
#include "vec3.h"
#define W(a) (*(const u32 *)(uintptr_t)(a))
#define F(a) (*(const f32 *)(uintptr_t)(a))
#define SX F(0x00871410u)
#define SY F(0x00871414u)
/* the original takes the absolute value as a double (0x688688, 0x67A730, 0x689188: exact) */
V_INL f32 fit_w(u32 n) { return __builtin_fabsf(F(n + 0x1C) - F(n + 0xC)); }
V_INL f32 fit_h(u32 n) { return __builtin_fabsf(F(n + 0x18) - F(n + 0x10)); }
V_INL f32 fit_k(u32 n, f32 w, f32 h) { return ee_root(ee_div(SX * SY, ee_div((f32)(int32_t)(W(n + 0x50) * W(n + 0x54)), w * h))); }
V_INL f32 fit_axis(f32 k, f32 s, u32 px, f32 l) { return ee_div(k, ee_div(s, ee_div((f32)(int32_t)px, l))); }
