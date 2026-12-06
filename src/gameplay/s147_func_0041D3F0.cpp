#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct S48 { u32 d[12]; };
extern "C" u8 D_00858980[];
extern "C" u8 D_008589B0[];
extern S509 D_00877120;
extern W19B D_00892290;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern int D_0087366C;
extern void* D_00873668;
extern void* D_00872F48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void func_001EDFF0(void*, int);
extern "C" void* func_000D6BD0(int);
extern "C" void* StaticGimRing_Construct(void*);
extern "C" void* GimRing_Construct(char* t, S48* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00892290);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, a, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00858980;
    *(void**)(t + 0x48) = D_008589B0;
    *(u8*)(t + 0x170) = 0;
    *(S48*)(t + 0x174) = *a;
    *(f32*)(t + 0x1A4) = 1.0f;
    *(f32*)(t + 0x1A8) = 0.0f;
    switch (*(u32*)(t + 0x1A0)) {
      case 0: func_001EDFF0(D_00872F48, 1); break;
      case 1: func_001EDFF0(D_00872F48, 5); break;
      case 2: func_001EDFF0(D_00872F48, 10); break;
      case 3: func_001EDFF0(D_00872F48, 20); break;
      case 4: func_001EDFF0(D_00872F48, 30); break;
      case 5: func_001EDFF0(D_00872F48, 50); break;
      case 6: func_001EDFF0(D_00872F48, 100); break;
    }
    D_0087366C++;
    if (!D_00873668) {
        void* p = func_000D6BD0(0xFFB0);
        if (p) p = StaticGimRing_Construct(p);
        D_00873668 = p;
    }
    return t;
}
/* GimRing_Construct was func_0041D3F0 (address 0x0041D3F0); evidence: analysis/naming/names.csv */
