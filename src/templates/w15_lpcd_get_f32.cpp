// Family template: LuaPlus-style Lua stack helper (TENTATIVE): get_f32 — thin wrapper over the Lua API routine
// func_@A0@ (Get/Push/Match for one C type; empty TypeWrapper tag first where present). Hand-written from the
// single 0x001F4520; types inferred from load width / masking. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct lua_State;
template <typename T> struct W15TypeWrapper {};
extern "C" void func_@A0@(lua_State* L, s32 idx, f32* out);
extern "C" f32 func_@SELF@(W15TypeWrapper<f32>, lua_State* L, s32 idx) { f32 v; func_@A0@(L, idx, &v); return v; }
