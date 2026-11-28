// Family template: Lua method-call dispatcher (LuaPlus LPCD-style `Call(callee, RT (C::*func)(P...), L, index)`,
// STRONG HYPOTHESIS from shape; see w15_lpcd_call_v_ud1). The PMF is passed by value (copied from $a1);
// arguments (p,p,p) are read with Get(TypeWrapper<P>, L, index + k): out-of-line converters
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
extern "C" s32 func_@A0@(void);
struct W15UdArg_@SELF@ {};
static inline W15UdArg_@SELF@* W15GetUd0_@SELF@(W15TypeWrapper<W15UdArg_@SELF@*>, lua_State* L, s32 idx) { void* p = 0; func_001199F0(L, idx, &p, (void*)func_@A0@); return (W15UdArg_@SELF@*)p; }
extern "C" s32 func_@A1@(void);
static inline W15UdArg_@SELF@* W15GetUd1_@SELF@(W15TypeWrapper<W15UdArg_@SELF@*>, lua_State* L, s32 idx) { void* p = 0; func_001199F0(L, idx, &p, (void*)func_@A1@); return (W15UdArg_@SELF@*)p; }
extern "C" s32 func_@A2@(void);
static inline W15UdArg_@SELF@* W15GetUd2_@SELF@(W15TypeWrapper<W15UdArg_@SELF@*>, lua_State* L, s32 idx) { void* p = 0; func_001199F0(L, idx, &p, (void*)func_@A2@); return (W15UdArg_@SELF@*)p; }
extern "C" s32 func_@SELF@(W15LpcdCallee* callee, void (W15LpcdCallee::*func)(W15UdArg_@SELF@*, W15UdArg_@SELF@*, W15UdArg_@SELF@*), lua_State* L, s32 idx) {
    (callee->*func)(W15GetUd0_@SELF@(W15TypeWrapper<W15UdArg_@SELF@*>(), L, idx), W15GetUd1_@SELF@(W15TypeWrapper<W15UdArg_@SELF@*>(), L, idx + 1), W15GetUd2_@SELF@(W15TypeWrapper<W15UdArg_@SELF@*>(), L, idx + 2));
    return 0;
}
