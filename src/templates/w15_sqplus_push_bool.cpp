// Family template: SqPlus-style Squirrel stack helper (TENTATIVE): push_bool — thin wrapper over the Squirrel API routine
// func_@A0@ (Get/Push/Match for one C type; empty TypeWrapper tag first where present). Hand-written from the
// single 0x001F42F0; types inferred from load width / masking. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct SQVM;
template <typename T> struct W15TypeWrapper {};
extern "C" void func_@A0@(SQVM* L, s32 v);
extern "C" void func_@SELF@(SQVM* L, bool v) { func_@A0@(L, v); }
