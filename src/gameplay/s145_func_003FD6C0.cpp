#include "common.h"
struct W19B { u32 d[4]; };
struct SB { u32 d[8]; };
struct Big { u32 b[20]; };
extern SB D_00877120;
extern W19B D_00891EB0;
extern SB* D_00872CD8;
extern s8 D_00872C48;
extern int D_008735C0;
extern char* D_008735BC;
extern void* D_00872F58;
extern "C" char D_00857980[], D_008579B0[], D_00857A30[], D_0084A2C0[], D_007C2DD0[];
extern "C" void TMainTask_Construct(SB*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void*, void (*)(), W19B*);
extern "C" int func_000E5540(SB*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" void* func_000D6BD0(int);
extern "C" void TObject_Construct(void*, int);
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpSphereShape_Construct(char*, f32);
static inline SB* getB() {
    if (!D_00872CD8) {
        if (!D_00872C48) { TMainTask_Construct(&D_00877120); func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891EB0); D_00872C48 = 1; }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* GimSonicSpring_Construct(char* t, char* src) {
    Gimmick_Construct2(t, src, func_000E5540(getB(), 8));
    *(void**)(t + 0x1C) = D_00857980;
    *(void**)(t + 0x48) = D_008579B0;
    t[0x170] = 0;
    *(Big*)(t + 0x174) = *(Big*)src;
    NNModel_Construct(t + 0x1C4);
    NNTexList_Construct(t + 0x1E4);
    NNMotion_Construct(t + 0x1FC);
    t[0x224] = 0;
    t[0x225] = 0;
    *(f32*)(t + 0x228) = 1.0f;
    *(void**)(t + 0x23C) = D_0084A2C0;
    func_001F9760(t + 0x230, D_007C2DD0);
    *(void**)(t + 0x24C) = D_0084A2C0;
    func_001F9760(t + 0x240, D_007C2DD0);
    *(int*)(t + 0x250) = 0;
    *(int*)(t + 0x1B8) = 1;
    D_008735C0++;
    if (!D_008735BC) {
        char* s0;
        if ((s0 = (char*)func_000D6BD0(0x24)) != 0) {
            TObject_Construct(s0, func_000E5540(getB(), 3));
            *(void**)(s0 + 0x1C) = D_00857A30;
            *(int*)(s0 + 0x20) = 0;
            char* a = func_00552A30(D_00872F58, 0x20, 0x26);
            *(s16*)(a + 4) = 0x20;
            if (a) a = hkpSphereShape_Construct(a, 0.5f);
            *(char**)(s0 + 0x20) = a;
        }
        D_008735BC = s0;
    }
    return t;
}
/* GimSonicSpring_Construct was func_003FD6C0 (address 0x003FD6C0); evidence: analysis/naming/names.csv */
