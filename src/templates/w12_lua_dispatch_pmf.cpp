// Family template: Lua method-dispatch glue (lua_CFunction). Reads the argument count (func_00119AD0, a
// lua_gettop-like `top - base`), the object pointer from stack slot 1 (func_001199F0), the bound method record
// from the last stack slot (func_001194F0, accepted only when its type word is 0), and wraps slot 1 in a
// 12-byte Lua object (vptr + 8-byte value; ctor func_001F47C0, dtor func_001F4700 with -1). If the object's
// type tag (func_001F5720) is not the class tag function func_@A0@, the object pointer is re-read from its
// field named D_@A1@ (func_001F5340 + func_001F4DF0). Variant of w12_lua_dispatch: the call is inlined as
// func_00119B70(L) followed by `(self->*(*method))(L)` through __ptmf_scall. Register/stack evidence: `self` lives in the same aggregate as L and top (Args), the 8-byte value is
// copied by a user assignment operator (high word first), and the index check takes the index by reference
// (keeps `slt top, top`). Names and roles TENTATIVE (interpretation from the callees' code).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_LUA_DISPATCH_PMF
#define DEF_W12_LUA_DISPATCH_PMF
struct lua_State;
struct TObj { u32 tt; u32 v; TObj& operator=(const TObj& o) { v = o.v; tt = o.tt; return *this; } };
struct LObj { void* vt; TObj o; };
extern "C" {
s32 func_00119AD0(lua_State* L);
s32 func_001199F0(lua_State* L, s32 idx, void** out, s32 z);
s32 func_001194F0(lua_State* L, s32 idx, void** out, s32* t);
void func_0011AB60(TObj* o);
s32 func_0011A930(lua_State* L, s32 idx, TObj* o);
void func_001F47C0(LObj* self, TObj o);
u8 func_001F5720(LObj* self, void** out);
void func_001F5340(LObj* ret, LObj* self, const char* name);
void* func_001F4DF0(LObj* self, void* tag);
void func_001F4700(LObj* self, s32 flags);
}

struct Args { void* self; lua_State* L; s32 top; };

static inline TObj GetObj(Args& a, s32 idx) {
    TObj t;
    TObj r;
    if (idx <= a.top) {
        func_0011AB60(&r);
        func_0011A930(a.L, idx, &r);
    }
    t = r;
    return t;
}

static inline void* GetUD(Args& a, const s32& idx) {
    if (idx > 0 && idx <= a.top) {
        s32 t; void* p;
        if (func_001194F0(a.L, idx, &p, &t) >= 0) {
            if (t == 0) return p;
        }
    }
    return 0;
}
struct W12LuaClass {};
typedef s32 (W12LuaClass::*W12LuaMethod)(lua_State*);
extern "C" void func_00119B70(lua_State* L);
#endif
extern "C" s32 func_@A0@(void);
extern "C" char D_@A1@[];
extern "C" s32 func_@SELF@(lua_State* L) {
    Args a;
    a.L = L;
    a.top = func_00119AD0(L);
    void* tag;
    void* tmp;
    if (func_001199F0(L, 1, &tmp, 0) < 0) a.self = 0; else a.self = tmp;
    void* fn = GetUD(a, a.top);
    {
        LObj o;
        LObj f;
        func_001F47C0(&o, GetObj(a, 1));
        func_001F5720(&o, &tag);
        if (tag != (void*)func_@A0@) {
            func_001F5340(&f, &o, D_@A1@);
            a.self = func_001F4DF0(&f, (void*)func_@A0@);
            func_001F4700(&f, -1);
        }
        func_001F4700(&o, -1);
    }
    func_00119B70(L);
    return (((W12LuaClass*)a.self)->*(*(W12LuaMethod*)fn))(L);
}
