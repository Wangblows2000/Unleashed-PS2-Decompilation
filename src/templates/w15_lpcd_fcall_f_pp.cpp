// Family template: Lua function-call dispatcher (LuaPlus LPCD-style `Call(RT (*func)(P...), L, index)`, STRONG
// HYPOTHESIS from shape): the plain function pointer is called through jalr;
// arguments (p,p) are read with Get(TypeWrapper<P>, L, index + k): out-of-line converters
// func_@Ak@ (an empty TypeWrapper by value; reserves stack) or, for class pointers, an inlined
// func_001199F0(L, idx, &p, type-tag function). Result pushed with func_@A2@ (type f), returns 1.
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
extern "C" void func_@A2@(lua_State* L, f32 v);
extern "C" s32 func_@SELF@(f32 (*func)(W15UdArg_@SELF@*, W15UdArg_@SELF@*), lua_State* L, s32 idx) {
    func_@A2@(L, func(W15GetUd0_@SELF@(W15TypeWrapper<W15UdArg_@SELF@*>(), L, idx), W15GetUd1_@SELF@(W15TypeWrapper<W15UdArg_@SELF@*>(), L, idx + 1)));
    return 1;
}
