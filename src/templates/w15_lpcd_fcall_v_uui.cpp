// Family template: Lua function-call dispatcher (LuaPlus LPCD-style `Call(RT (*func)(P...), L, index)`, STRONG
// HYPOTHESIS from shape): the plain function pointer is called through jalr;
// arguments (u,u,i) are read with Get(TypeWrapper<P>, L, index + k): out-of-line converters
// func_@Ak@ (an empty TypeWrapper by value; reserves stack) or, for class pointers, an inlined
// func_001199F0(L, idx, &p, type-tag function). Result none, returns 0.
// Argument and result types are inferred from register use (int in $v0, float in $f0; a bool result is masked
// with andi 0xFF by the caller, so the push helper takes an int). Names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15_LPCD
#define DEF_W15_LPCD
struct lua_State;
struct W15LpcdCallee {};
template <typename T> struct W15TypeWrapper {};
extern "C" s32 func_001199F0(lua_State* L, s32 idx, void** out, void* tag);
#endif
extern "C" u32 func_@A0@(W15TypeWrapper<u32>, lua_State* L, s32 idx);
extern "C" u32 func_@A1@(W15TypeWrapper<u32>, lua_State* L, s32 idx);
extern "C" s32 func_@A2@(W15TypeWrapper<s32>, lua_State* L, s32 idx);
extern "C" s32 func_@SELF@(void (*func)(u32, u32, s32), lua_State* L, s32 idx) {
    func(func_@A0@(W15TypeWrapper<u32>(), L, idx), func_@A1@(W15TypeWrapper<u32>(), L, idx + 1), func_@A2@(W15TypeWrapper<s32>(), L, idx + 2));
    return 0;
}
