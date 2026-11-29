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
extern "C" void func_00286410(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, s32);
extern "C" u8 D_0084A120[];
struct Obj { s32 f0; void* s4[2]; s32 fC[3]; };
static inline void InitObj(Obj* o) {
    void** s = o->s4;
    func_00286410(s);
    *s = D_0084A120;
    func_002865A0(s, 0);
    s32* a = o->fC;
    for (u32 i = 0; i < 3; i++) a[i] = 0;
    o->f0 = 0;
    func_00286560(o->s4, 0);
}
extern "C" s32 func_0021A250(lua_State* L);
extern "C" char D_007C5B40[];
extern "C" char D_007C5B38[];
extern "C" s32 func_0021A180(lua_State* L);
static inline void RegisterTags_00219F80(lua_State* L, LObj& o, void* obj) {
    LObj t;
    LObj list;
    func_001F5B10(&t);
    func_001F4D40(&t, (void*)func_0021A250, obj);
    func_001F4C90(&o, D_007C5B40, &t);
    func_001F5340(&list, &o, D_007C5B38);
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
extern "C" s32 func_00219F80(lua_State* L) {
    Obj* obj;
    if ((obj = (Obj*)func_000D6BD0(0x18)) != 0) InitObj(obj);
    Args a;
    a.L = L;
    a.top = func_00119AD0(L);
    LObj o;
    func_001F47C0(&o, GetObj(a, 1));
    RegisterTags_00219F80(L, o, obj);
    func_00119960(L, 1, obj);
    func_0011B2B0(L, 1, func_0021A180);
    func_001F4700(&o, -1);
    return 1;
}
