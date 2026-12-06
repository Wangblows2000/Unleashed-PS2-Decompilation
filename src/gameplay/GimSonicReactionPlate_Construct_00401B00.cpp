#include "common.h"
struct W19B { u32 d[4]; };
struct SB { u32 d[8]; };
struct Big { u32 b[19]; };
struct SC { u32 d[8]; };
extern SC D_0087C7C0;
extern W19B D_00891F70;
extern SC* D_00872D88;
extern s8 D_00872D50;
extern "C" void CMessageManager_Construct(SC*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00109F00(SC*, int, void*);
extern "C" char D_00857B50[], D_00857B80[], D_00857C00[];
extern SB D_00877120;
extern W19B D_00891F30;
extern SB* D_00872CD8;
extern s8 D_00872C48;
extern int D_008735D8;
extern char* D_008735D4;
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
        if (!D_00872C48) { TMainTask_Construct(&D_00877120); func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891F30); D_00872C48 = 1; }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
static inline SC* getC() {
    if (!D_00872D88) {
        if (!D_00872D50) { CMessageManager_Construct(&D_0087C7C0); func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_00891F70); D_00872D50 = 1; }
        D_00872D88 = &D_0087C7C0;
    }
    return D_00872D88;
}
extern "C" char* GimSonicReactionPlate_Construct(char* t, char* src) {
    Gimmick_Construct2(t, src, func_000E5540(getB(), 8));
    *(void**)(t + 0x1C) = D_00857B50;
    *(void**)(t + 0x48) = D_00857B80;
    t[0x170] = 0;
    *(Big*)(t + 0x174) = *(Big*)src;
    NNModel_Construct(t + 0x1C0);
    NNTexList_Construct(t + 0x1E0);
    NNMotion_Construct(t + 0x1F8);
    t[0x220] = 0;
    t[0x221] = 0;
    t[0x222] = 0;
    *(f32*)(t + 0x224) = 1.0f;
    *(int*)(t + 0x228) = 0;
    if (*(int*)(t + 0x1B8) == 0) *(int*)(t + 0x1B8) = 1;
    if (!D_008735D4) {
        char* s0;
        if ((s0 = (char*)func_000D6BD0(0x24)) != 0) {
            TObject_Construct(s0, func_000E5540(getB(), 3));
            *(void**)(s0 + 0x1C) = D_00857C00;
            *(int*)(s0 + 0x20) = 0;
        }
        D_008735D4 = s0;
    }
    D_008735D8++;
    char* m = t;
    if (t) m = t + 0x20;
    func_00109F00(getC(), 5, m);
    return t;
}
/* GimSonicReactionPlate_Construct was func_00401B00 (address 0x00401B00); evidence: analysis/naming/names.csv */
