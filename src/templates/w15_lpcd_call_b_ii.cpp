// Family template: Lua method-call dispatcher (LuaPlus LPCD-style `Call(callee, RT (C::*func)(P...), L, index)`,
// STRONG HYPOTHESIS from shape; see w15_lpcd_call_v_ud1). The PMF is passed by value (copied from $a1);
// arguments (i,i) are read with Get(TypeWrapper<P>, L, index + k): out-of-line converters
// func_@Ak@ (an empty TypeWrapper by value; reserves stack) or, for class pointers, an inlined
// func_001199F0(L, idx, &p, type-tag function). Result pushed with func_@A2@ (type b), returns 1.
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
extern "C" s32 func_@A0@(W15TypeWrapper<s32>, lua_State* L, s32 idx);
extern "C" s32 func_@A1@(W15TypeWrapper<s32>, lua_State* L, s32 idx);
extern "C" void func_@A2@(lua_State* L, s32 v);
extern "C" s32 func_@SELF@(W15LpcdCallee* callee, bool (W15LpcdCallee::*func)(s32, s32), lua_State* L, s32 idx) {
    func_@A2@(L, (callee->*func)(func_@A0@(W15TypeWrapper<s32>(), L, idx), func_@A1@(W15TypeWrapper<s32>(), L, idx + 1)));
    return 1;
}
