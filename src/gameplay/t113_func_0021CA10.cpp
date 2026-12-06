#include "common.h"
extern "C" char D_007C5B40[], D_007C5B38[], D_007C54A0[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void func_002865A0(void* p, s32 v);
extern "C" void func_00286560(void* p, s32 v);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" u8 D_0084A120[];
struct M { void* vt; s32 a; };
struct Obj { s32 a0; M m; u32 arr[3]; };
static inline void init(Obj* h) {
    M* m = &h->m;
    CSDLIB_RCPtrAbs_Construct(m);
    m->vt = D_0084A120;
    func_002865A0(m, 0);
    u32* q = h->arr;
    for (u32 i = 0; i < 3; i++) q[i] = 0;
    h->a0 = 0;
    func_00286560(&h->m, 0);
}
struct P8 { int a, b; };
struct Str { char b[16]; };
struct Sm { char b[12]; };
extern "C" int func_00119AD0(void* o);
extern "C" void func_0011AB60(P8* p);
extern "C" void func_0011A930(void* o, int a, P8* p);
extern "C" void SquirrelObject_ConstructFromHandle(Sm* s, P8 p);
extern "C" void func_001F5B10(Str* s);
extern "C" void SqObject_RawSetIntUserPointer(Str* s, void* a, void* b);
extern "C" void SqObject_RawSetStringObject(Sm* s, char* a, Str* b);
extern "C" void func_001F5340(Str* s, Sm* a, char* b);
extern "C" int SqObject_GetSize(Str* s);
extern "C" void SquirrelObject_GetValueInt(Str* r, Str* s, int i);
extern "C" void sq_pushobject(void* o, P8 p);
extern "C" void sq_gettypetag(void* o, int a, int* r);
extern "C" void func_00119B70(void* o);
extern "C" void SquirrelObject_Destruct(void* s, int f);
extern "C" void sq_setinstanceup(void* o, int a, void* b);
extern "C" void sq_setreleasehook(void* o, int a, void* b);
extern "C" void func_0021A250(); extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct3();
extern "C" int sq_throwerror(void* o, char* s);
extern "C" int func_0021CA10(void* o) {
    if (func_00119AD0(o) == 1) {
    Obj* h;
    if ((h = (Obj*)func_000D6BD0(sizeof(Obj))) != 0) init(h);
    int r; Sm s90; P8 u; P8 t; Str s70, s60;
    if (func_00119AD0(o) > 0) { func_0011AB60(&t); func_0011A930(o, 1, &t); }
    int tb = ((volatile int*)&t)[1]; int ta = ((volatile int*)&t)[0]; ((volatile int*)&u)[1] = tb; ((volatile int*)&u)[0] = ta;
    SquirrelObject_ConstructFromHandle(&s90, u);
    func_001F5B10(&s70);
    SqObject_RawSetIntUserPointer(&s70, (void*)func_0021A250, h);
    SqObject_RawSetStringObject(&s90, D_007C5B40, &s70);
    func_001F5340(&s60, &s90, D_007C5B38);
    int n = SqObject_GetSize(&s60);
    if (n > 1) for (int i = 0; i < n - 1; i++) {
        Str q;
        SquirrelObject_GetValueInt(&q, &s60, i);
        sq_pushobject(o, *(P8*)(q.b + 4));
        sq_gettypetag(o, -1, &r);
        SqObject_RawSetIntUserPointer(&s70, (void*)r, h);
        func_00119B70(o);
        SquirrelObject_Destruct(&q, -1);
    }
    SquirrelObject_Destruct(&s60, -1);
    SquirrelObject_Destruct(&s70, -1);
    sq_setinstanceup(o, 1, h);
    sq_setreleasehook(o, 1, (void*)CSDLIB_RCPtr_CSDLIB_CTexList_Destruct3);
    SquirrelObject_Destruct(&s90, -1);
    return 1;
    }
    return sq_throwerror(o, D_007C54A0);
}
