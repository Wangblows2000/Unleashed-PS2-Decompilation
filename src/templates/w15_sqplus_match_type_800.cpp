// Family template: SqPlus-style Squirrel stack helper (TENTATIVE): match_type_800 — thin wrapper over the Squirrel API routine
// func_@A0@ (Get/Push/Match for one C type; empty TypeWrapper tag first where present). Hand-written from the
// single 0x001F43C0; types inferred from load width / masking. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct SQVM;
template <typename T> struct W15TypeWrapper {};
extern "C" s32 func_@A0@(SQVM* L, s32 idx);
extern "C" bool func_@SELF@(W15TypeWrapper<void*>, SQVM* L, s32 idx) { return func_@A0@(L, idx) == 0x800; }
