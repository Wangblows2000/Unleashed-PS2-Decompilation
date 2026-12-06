#include "common.h"
extern "C" char D_007F7320[], D_007F7318[];
struct P8 { int a, b; };
struct Str { char b[16]; };
struct Sm { char b[12]; };
extern "C" void* func_000D6BD0(int n);
struct O60 { u16 a; int b; u16 c; int d; u16 e; int f; u8 g; char pad[7]; char buf[0x3C]; u8 h; };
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
extern "C" void func_0040EC00(); extern "C" void func_0040EBD0();
extern "C" int func_0040E9E0(void* o) {
    O60* h;
    if ((h = (O60*)func_000D6BD0(0x60)) != 0) {
        h->a = 0; h->b = 0; h->c = 0; h->d = 0x3C; h->e = 0; h->f = 0; h->g = 0;
        for (int k = 0; k < 0x3C; k++) h->buf[k] = 0;
        h->h = 1;
    }
    int r; Sm s90; P8 u; P8 t; Str s70, s60;
    if (func_00119AD0(o) > 0) { func_0011AB60(&t); func_0011A930(o, 1, &t); }
    int tb = ((volatile int*)&t)[1]; int ta = ((volatile int*)&t)[0]; ((volatile int*)&u)[1] = tb; ((volatile int*)&u)[0] = ta;
    SquirrelObject_ConstructFromHandle(&s90, u);
    func_001F5B10(&s70);
    SqObject_RawSetIntUserPointer(&s70, (void*)func_0040EC00, h);
    SqObject_RawSetStringObject(&s90, D_007F7320, &s70);
    func_001F5340(&s60, &s90, D_007F7318);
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
    sq_setreleasehook(o, 1, (void*)func_0040EBD0);
    SquirrelObject_Destruct(&s90, -1);
    return 1;
}
