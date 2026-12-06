#include "common.h"
extern "C" char D_007D27F8[], D_007D27F0[];
struct P8 { int a, b; };
struct Str { char b[16]; };
struct Sm { char b[12]; };
extern "C" void* func_000D6BD0(int n);
extern "C" void CVectorSq_Construct3(void* p, f32 a, f32 b, f32 c);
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
extern "C" void func_003045D0(); extern "C" void func_00304570();
extern "C" int func_00304380(void* o) {
    char* h;
    if ((h = (char*)func_000D6BD0(0x1C)) != 0) {
        CVectorSq_Construct3(h, 0.0f, 0.0f, 0.0f);
        CVectorSq_Construct3(h + 8, 0.0f, 1.0f, 0.0f);
        CVectorSq_Construct3(h + 0x10, 0.0f, 0.0f, 1.0f);
        *(f32*)(h + 0x18) = -1.0f;
    }
    int r; Sm s90; P8 u; P8 t; Str s70, s60;
    if (func_00119AD0(o) > 0) { func_0011AB60(&t); func_0011A930(o, 1, &t); }
    int tb = ((volatile int*)&t)[1]; int ta = ((volatile int*)&t)[0]; ((volatile int*)&u)[1] = tb; ((volatile int*)&u)[0] = ta;
    SquirrelObject_ConstructFromHandle(&s90, u);
    func_001F5B10(&s70);
    SqObject_RawSetIntUserPointer(&s70, (void*)func_003045D0, h);
    SqObject_RawSetStringObject(&s90, D_007D27F8, &s70);
    func_001F5340(&s60, &s90, D_007D27F0);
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
    sq_setreleasehook(o, 1, (void*)func_00304570);
    SquirrelObject_Destruct(&s90, -1);
    return 1;
}
