// Family template: as w12_lua_new_object, but first checks `gettop(L) == 1` and otherwise returns
// func_0011AB80(L, D_@A5@) (luaL_error-like, TENTATIVE). Lua constructor glue for a bound class: allocates @N0@ bytes
// (func_000D6BD0 = operator new) and runs the class constructor func_@A0@ when non-null; wraps stack slot 1
// in a 12-byte Lua object `o` (as in w12_lua_dispatch); creates a fresh Lua object `t` (func_001F5B10) and
// registers the instance in it under the class tag function func_@A1@ (func_001F4D40); stores `t` in `o` under
// the name D_@A2@ (func_001F4C90); reads the list `o[D_@A3@]` (func_001F5340) and, for each of its first n-1
// entries (n = func_001F4B60), pushes the entry (func_0011AAD0), reads a tag pointer from the stack top
// (func_00119760) and registers the instance under it as well, then pops (func_00119B70). Finally the instance
// is bound to slot 1 (func_00119960) with the finaliser func_@A4@ (func_0011B2B0); returns 1.
// Interpretation from the callees' code; names TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_LUA_NEW
#define DEF_W12_LUA_NEW
struct lua_State;
struct TObj { u32 tt; u32 v; TObj& operator=(const TObj& o) { v = o.v; tt = o.tt; return *this; } };
struct LObj { void* vt; TObj o; };
extern "C" {
s32 func_00119AD0(lua_State* L);
void func_0011AB60(TObj* o);
s32 func_0011A930(lua_State* L, s32 idx, TObj* o);
void func_001F47C0(LObj* self, TObj o);
void func_001F4700(LObj* self, s32 flags);
void func_001F5340(LObj* ret, LObj* self, const char* name);
void* func_000D6BD0(u32 size);
void func_001F5B10(LObj* self);
void func_001F4D40(LObj* self, void* key, void* value);
void func_001F4C90(LObj* self, const char* name, LObj* value);
s32 func_001F4B60(LObj* self);
void func_001F5080(LObj* ret, LObj* self, s32 index);
void func_0011AAD0(lua_State* L, TObj v);
void func_00119760(lua_State* L, s32 idx, void** out);
void func_00119B70(lua_State* L);
void func_00119960(lua_State* L, s32 idx, void* p);
void func_0011B2B0(lua_State* L, s32 idx, s32 (*fn)(lua_State*));
}
struct Args { lua_State* L; s32 top; };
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
#endif
extern "C" void* func_@A0@(void* self);
extern "C" s32 func_@A1@(lua_State* L);
extern "C" char D_@A2@[];
extern "C" char D_@A3@[];
extern "C" s32 func_@A4@(lua_State* L);
extern "C" char D_@A5@[];
extern "C" s32 func_0011AB80(lua_State* L, const char* msg);
static inline void RegisterTagsC_@SELF@(lua_State* L, LObj& o, void* obj) {
    LObj t;
    LObj list;
    func_001F5B10(&t);
    func_001F4D40(&t, (void*)func_@A1@, obj);
    func_001F4C90(&o, D_@A2@, &t);
    func_001F5340(&list, &o, D_@A3@);
    s32 n = func_001F4B60(&list);
    if (n > 1) for (s32 i = 0; i < n - 1; i++) {
        LObj e;
        func_001F5080(&e, &list, i);
        func_0011AAD0(L, e.o);
        void* tag;
        func_00119760(L, -1, &tag);
        func_001F4D40(&t, tag, obj);
        func_00119B70(L);
        func_001F4700(&e, -1);
    }
    func_001F4700(&list, -1);
    func_001F4700(&t, -1);
}
extern "C" s32 func_@SELF@(lua_State* L) {
    if (func_00119AD0(L) == 1) {
        void* obj = func_000D6BD0(@N0@);
        if (obj) obj = func_@A0@(obj);
        Args a;
        a.L = L;
        a.top = func_00119AD0(L);
        LObj o;
        func_001F47C0(&o, GetObj(a, 1));
        RegisterTagsC_@SELF@(L, o, obj);
        func_00119960(L, 1, obj);
        func_0011B2B0(L, 1, func_@A4@);
        func_001F4700(&o, -1);
        return 1;
    }
    return func_0011AB80(L, D_@A5@);
}
