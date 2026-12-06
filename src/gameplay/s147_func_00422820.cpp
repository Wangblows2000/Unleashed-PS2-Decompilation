#include "common.h"
struct W19B { u32 d[4]; };
class VS { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct S2 { u32 d[8]; };
extern "C" u8 D_00858B40[];
extern VS D_00877120;
extern S2 D_008771D0;
extern W19B D_008977B0;
extern W19B D_008977A0;
extern VS* D_00872CD8;
extern s8 D_00872C48;
extern S2* D_00872C64;
extern s8 D_00872C54;
extern "C" void TMainTask_Construct(VS*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void* m, void (*d)(), W19B* b);
extern "C" void func_000E5460(VS*);
extern "C" void func_000E53B0(VS*);
extern "C" void func_000D2F60(S2*);
extern "C" void func_000D2F90();
extern "C" void func_000D3100(S2*);
extern "C" void func_000D9040(void*);
extern "C" void func_00422A80(void*, int);
extern "C" void func_000D85F0(void*, int);
extern "C" void func_000D6BF0(void*);
static inline VS* inst1() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008977B0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
static inline S2* inst2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_008977A0);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    return D_00872C64;
}
extern "C" void* func_00422820(char* t, s16 f) {
    if (t) {
        *(void**)t = D_00858B40;
        inst1()->v3(1.0f);
        func_000E5460(inst1());
        func_000E53B0(inst1());
        func_000D3100(inst2());
        func_000D9040(t);
        func_00422A80(*(void**)(t + 0x18), 1);
        func_000D85F0(t, 0);
        if (f > 0) func_000D6BF0(t);
    }
    return t;
}
