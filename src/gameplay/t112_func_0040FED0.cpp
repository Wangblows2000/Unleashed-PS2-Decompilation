#include "common.h"
extern "C" char D_007F7320[], D_007F7318[], D_007F72D0[];
struct H40FED0 { u16 h0; u32 w4; u16 h8; u32 wC; u16 h10; u32 w14; u8 b18; char pad[7]; u8 b20[0x3C]; u8 b5C; };
extern "C" int sq_throwerror(void* o, char* s);
struct P8 { int a, b; };
struct Str { char b[16]; };
struct Sm { char b[12]; };
extern "C" void* func_000D6BD0(int n);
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
extern "C" void func_0040EC00(); extern "C" void func_004100E0();
extern "C" int func_0040FED0(void* o) {
    if (func_00119AD0(o) == 1) {
    H40FED0* h;
    if ((h = (H40FED0*)func_000D6BD0(0x60)) != 0) {
        h->h0 = 0;
        h->w4 = 0;
        h->h8 = 0;
        h->wC = 0x3C;
        h->h10 = 0;
        h->w14 = 0;
        h->b18 = 0;
        for (s32 k = 0; k < 0x3C; k++) h->b20[k] = 0;
        h->b5C = 1;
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
    sq_setreleasehook(o, 1, (void*)func_004100E0);
    SquirrelObject_Destruct(&s90, -1);
    return 1;
    }
    return sq_throwerror(o, D_007F72D0);
}
