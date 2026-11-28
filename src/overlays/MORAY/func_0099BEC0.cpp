#include "common.h"
struct P { u8 p[0x14]; s32 w14; s32 w18; };
struct Ob { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
struct Q { u8 b[16]; };
extern char D_007C2DD0[];
extern "C" void* D_00872F94;
extern "C" P* func_000FDA10(void*, s32);
extern "C" void func_00108D70(void*, s32, s32);
extern "C" void* func_001FE730(Q*, s32);
extern "C" void* func_001FE6E0(Q*);
extern "C" void* func_001FEF90(void*, void*, void*);
extern "C" Ob* func_001090D0(void*, s32);
extern "C" void func_00215630(Ob*, s32);
extern "C" void func_002153F0(Ob*, const void*);
extern "C" void func_002152F0(Ob*, void*);
extern "C" void func_0099BEC0(u8* s, void* h) {
    s32 t = func_000FDA10(func_000FDA10(h, 3), 0)->w18;
    func_00108D70(s, func_000FDA10(func_000FDA10(h, 3), 0)->w14, t);
    Q a;
    void* v = func_001FE730(&a, 0x1B);
    Q b;
    void* r = func_001FEF90(D_00872F94, v, func_001FE6E0(&b));
    func_00215630(func_001090D0(s, 0), 0);
    func_001090D0(s, 0)->v3(r);
    func_002153F0(func_001090D0(s, 0), D_007C2DD0);
    func_002152F0(func_001090D0(s, 0), s + 0xC0);
}
