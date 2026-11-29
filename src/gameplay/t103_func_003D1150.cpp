#include "common.h"
struct E { char pad[0x14]; s32 n14; s32 n18; };
struct M { char b[0x40]; };
struct T { char b[0x10]; };
class UnkVirt_003D1150 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 h); };
extern "C" s32 D_00872FBC;
struct S { char pad[0xC0]; M mC0; };
extern "C" void* func_003D19F0(S* s);
extern "C" void* func_001F7D20(void* p);
extern "C" T* func_001FE7A0(T* t, s32 a, s32 b);
extern "C" T* func_001FE6E0(T* t);
extern "C" s32 func_001FEE70(T* a, T* b);
extern "C" void func_001FA490(M* d, M* s);
extern "C" E* func_000FDA10(void* p, s32 k);
extern "C" void func_00108D70(S* s, s32 a, s32 b);
extern "C" UnkVirt_003D1150* func_001090D0(S* s, u32 i);
extern "C" void func_002152F0(void* p, M* m);
extern "C" void func_00109110(S* s, s32 a, s32 b);
extern "C" UnkVirt_003D1150* func_00109540(S* s, u32 i);
extern "C" void func_001FE260(void* p, M* m);
extern "C" void func_003D1150(S* s) {
    M m;
    T t90, t80;
    void* x = func_001F7D20(func_003D19F0(s));
    s32 h = func_001FEE70(func_001FE7A0(&t90, 0xB, 0xC), func_001FE6E0(&t80));
    u32 i;
    s32 c;
    s32 g = D_00872FBC;
    for (i = 0; i < 2; i++) {
        func_001FA490(&m, &s->mC0);
        s32 b = func_000FDA10(func_000FDA10(x, 3), i)->n18;
        func_00108D70(s, func_000FDA10(func_000FDA10(x, 3), i)->n14, b);
        func_001090D0(s, i)->v3(h);
        func_002152F0(func_001090D0(s, i), &m);
        u32 j = i + 2;
        c = func_000FDA10(func_000FDA10(x, 3), j)->n18;
        func_00109110(s, func_000FDA10(func_000FDA10(x, 3), j)->n14, c);
        func_00109540(s, i)->v3(g);
        func_001FE260(func_00109540(s, i), &m);
    }
}
