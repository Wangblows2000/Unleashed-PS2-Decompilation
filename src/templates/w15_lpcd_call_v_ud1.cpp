// Family template: Lua method-call dispatcher (LuaPlus LPCD-style `Call(callee, void (C::*func)(P1*), L, index)`,
// STRONG HYPOTHESIS from shape): the PMF is passed by value (copied from $a1), the argument is read by an inlined
// `Get(TypeWrapper<P1*>, L, index)` = func_001199F0(L, index, &p, func_@A0@) with p zero-initialised (the fourth
// argument is the class type-tag function), then (callee.*func)(p) through __ptmf_scall; returns 0 (void
// result). Frame evidence: the empty TypeWrapper passed by value reserves 16 bytes of stack. Names TENTATIVE.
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
static inline W15UdArg_@SELF@* W15Get(W15TypeWrapper<W15UdArg_@SELF@*>, lua_State* L, s32 idx) {
    void* p = 0;
    func_001199F0(L, idx, &p, (void*)func_@A0@);
    return (W15UdArg_@SELF@*)p;
}
extern "C" s32 func_@SELF@(W15LpcdCallee* callee, void (W15LpcdCallee::*func)(W15UdArg_@SELF@*), lua_State* L, s32 idx) {
    (callee->*func)(W15Get(W15TypeWrapper<W15UdArg_@SELF@*>(), L, idx));
    return 0;
}
