#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern "C" u8 D_00857830[];
extern S509 D_00877120;
extern W19B D_00891580;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void TObject_Construct(void*, int);
extern "C" void func_003F37A0(void*, int);
extern "C" void func_00222DC0(void*);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void func_003DBE30(void*);
extern "C" void func_00216C70(void*);
static inline S509* gs() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891580);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
extern "C" void* TChipTalk_Construct(char* t) {
    TObject_Construct(t, func_000E5540(gs(), 0x11));
    *(void**)(t + 0x1C) = D_00857830;
    func_00222DC0(t + 0x20);
    DisplayerBase_Construct2(t + 0x30);
    func_003DBE30(t + 0x5C);
    func_00216C70(t + 0x70);
    char* p = t + 0xCC;
    for (u32 i = 0; i < 3; i++) *(int*)(p + (i << 2)) = 0;
    char* q = t + 0xF8;
    for (u32 i = 0; i < 3; i++) *(int*)(q + (i << 2)) = 0;
    func_003F37A0(t, func_000E5540(gs(), 0x11));
    return t;
}
/* TChipTalk_Construct was func_003F3630 (address 0x003F3630); evidence: analysis/naming/names.csv */
