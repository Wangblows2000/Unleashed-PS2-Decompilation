#include "common.h"
struct S8 { s32 x, y; };
class CD_SquirrelObject { public: s32 a; S8 b; s32 pad; CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); };
struct CO_001F5B10_001F4700 { u32 a, b, c; CO_001F5B10_001F4700(); ~CO_001F5B10_001F4700(); };
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void func_002865A0(void* p, s32 n);
struct P { s32 x, y; P(const S8& s) { y = s.y; x = s.x; } };
extern "C" char D_007D27B8[];
extern "C" char D_007D27B0[];
extern "C" void func_002CB7C0();
extern "C" void func_00305C00();
extern "C" s32 func_00119AD0(void* L);
extern "C" void func_0011AB60(S8* t);
extern "C" void func_0011A930(void* L, s32 n, S8* t);
struct CO_001F47C0_001F4700 { s32 a; S8 b; CO_001F47C0_001F4700(P t); ~CO_001F47C0_001F4700(); };
extern "C" void SqObject_RawSetIntUserPointer(CO_001F5B10_001F4700*, void*, void*);
extern "C" void SqObject_RawSetStringObject(CO_001F47C0_001F4700*, const char*, CO_001F5B10_001F4700*);
extern "C" CD_SquirrelObject func_001F5340(CO_001F47C0_001F4700*, const char*);
extern "C" s32 SqObject_GetSize(CD_SquirrelObject*);
extern "C" CD_SquirrelObject SquirrelObject_GetValueInt(CD_SquirrelObject*, s32);
extern "C" void sq_pushobject(void*, S8);
extern "C" void sq_gettypetag(void*, s32, void**);
extern "C" void func_00119B70(void*);
extern "C" void sq_setinstanceup(void*, s32, void*);
extern "C" void sq_setreleasehook(void*, s32, void*);
static inline S8 get(void* L) {
    S8 t;
    if (func_00119AD0(L) > 0) {
        func_0011AB60(&t);
        func_0011A930(L, 1, &t);
    }
    return t;
}
static inline void reg(void* L, CO_001F47C0_001F4700& o, void* p, void*& v) {
    CO_001F5B10_001F4700 a;
    SqObject_RawSetIntUserPointer(&a, (void*)func_002CB7C0, p);
    SqObject_RawSetStringObject(&o, D_007D27B8, &a);
    CD_SquirrelObject list = func_001F5340(&o, D_007D27B0);
    s32 n = SqObject_GetSize(&list);
    if (n > 1) {
        for (s32 i = 0; i < n - 1; i++) {
            CD_SquirrelObject e = SquirrelObject_GetValueInt(&list, i);
            sq_pushobject(L, e.b);
            sq_gettypetag(L, -1, &v);
            SqObject_RawSetIntUserPointer(&a, v, p);
            func_00119B70(L);
        }
    }
}
extern "C" s32 TObjCamera_SqCtor(void* L) {
    void* v;
    void** p = (void**)func_000D6BD0(4);
    if (p) {
        s32* q = (s32*)func_000D6BD0(4);
        if (q) *q = 0;
        *p = q;
    }
    CO_001F47C0_001F4700 o(get(L));
    reg(L, o, p, v);
    sq_setinstanceup(L, 1, p);
    sq_setreleasehook(L, 1, (void*)func_00305C00);
    return 1;
}
/* TObjCamera_SqCtor was func_00305A40 (address 0x00305A40); evidence: analysis/naming/names.csv */
