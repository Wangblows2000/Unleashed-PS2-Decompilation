// Family template: SqPlus-style Squirrel stack helper (TENTATIVE): get_s16 — thin wrapper over the Squirrel API routine
// func_@A0@ (Get/Push/Match for one C type; empty TypeWrapper tag first where present). Hand-written from the
// single 0x001F4490; types inferred from load width / masking. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct SQVM;
template <typename T> struct W15TypeWrapper {};
extern "C" void func_@A0@(SQVM* L, s32 idx, s32* out);
extern "C" s16 func_@SELF@(W15TypeWrapper<s16>, SQVM* L, s32 idx) { s32 v; func_@A0@(L, idx, &v); return (s16)v; }
