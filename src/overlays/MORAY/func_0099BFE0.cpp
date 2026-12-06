#include "common.h"
struct P { u8 p[0x14]; s32 w14; s32 w18; };
struct Ob { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
struct Q { u8 b[16]; };
extern "C" P* func_000FDA10(void*, s32);
extern "C" void func_00109110(void*, s32, s32);
extern "C" Ob* func_00109540(void*, s32);
extern "C" void* func_001FE690(Q*);
extern "C" void* Bitset128_ConstructWithBit(Q*, s32);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void func_001FE260(Ob*, void*);
extern "C" void func_0099BFE0(u8* s, void* h) {
    s32 t = func_000FDA10(func_000FDA10(h, 3), 0)->w18;
    func_00109110(s, func_000FDA10(func_000FDA10(h, 3), 0)->w14, t);
    Ob* o = func_00109540(s, 0);
    Q a;
    void* x = func_001FE690(&a);
    Q b;
    o->v3(func_001FEE70(x, Bitset128_ConstructWithBit(&b, 0x10)));
    func_001FE260(func_00109540(s, 0), s + 0xC0);
}
