// Family template: LuaPlus-style Lua stack helper (TENTATIVE): get_bool_ne0 — thin wrapper over the Lua API routine
// func_@A0@ (Get/Push/Match for one C type; empty TypeWrapper tag first where present). Hand-written from the
// single 0x001F4400; types inferred from load width / masking. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct lua_State;
template <typename T> struct W15TypeWrapper {};
extern "C" void func_@A0@(lua_State* L, s32 idx, s32* out);
extern "C" bool func_@SELF@(W15TypeWrapper<bool>, lua_State* L, s32 idx) { s32 v; func_@A0@(L, idx, &v); return v != 0; }
