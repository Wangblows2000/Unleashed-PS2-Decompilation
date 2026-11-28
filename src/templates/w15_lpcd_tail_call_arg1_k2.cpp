// Family template: LuaPlus-style Lua stack helper (TENTATIVE): tail_call_arg1_k2 — thin wrapper over the Lua API routine
// func_@A0@ (Get/Push/Match for one C type; empty TypeWrapper tag first where present). Hand-written from the
// single 0x001F46B0; types inferred from load width / masking. Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct lua_State;
template <typename T> struct W15TypeWrapper {};
extern "C" void func_@A0@(lua_State* L, s32 n);
extern "C" void func_@SELF@(void* self, lua_State* L) { func_@A0@(L, 2); }
