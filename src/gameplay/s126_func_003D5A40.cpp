#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Blk { u32 d[18]; };
extern "C" u8 D_008571B0[];
extern "C" u8 D_008571E0[];
extern "C" u8 D_0084A2C0[];
extern S509 D_00877120;
extern W19B D_008913D0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void func_000E4CE0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void func_00108940(void*, int, int);
extern "C" void func_003D7AB0(void*);
extern "C" void func_000DA100(void*);
extern "C" void func_003D7E60(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" u8 D_007C2DD0[];
extern "C" void* func_003D5A40(char* t, Blk* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, func_000E4CE0, &D_008913D0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    func_00108940(t, (int)a, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_008571B0;
    *(void**)(t + 0x48) = D_008571E0;
    *(Blk*)(t + 0x170) = *a;
    func_003D7AB0(t + 0x1B8);
    func_000DA100(t + 0x1D8);
    func_003D7E60(t + 0x1F0);
    *(f32*)(t + 0x218) = 1.0f;
    *(void**)(t + 0x22C) = D_0084A2C0;
    func_001F9760(t + 0x220, D_007C2DD0);
    *(int*)(t + 0x230) = 0;
    return t;
}
