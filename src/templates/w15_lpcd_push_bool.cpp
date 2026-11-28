// Family template: LuaPlus-style Lua stack helper (TENTATIVE): push_bool — thin wrapper over the Lua API routine
// func_@A0@ (Get/Push/Match for one C type; empty TypeWrapper tag first where present). Hand-written from the
// single 0x001F42F0; types inferred from load width / masking. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct lua_State;
template <typename T> struct W15TypeWrapper {};
extern "C" void func_@A0@(lua_State* L, s32 v);
extern "C" void func_@SELF@(lua_State* L, bool v) { func_@A0@(L, v); }
