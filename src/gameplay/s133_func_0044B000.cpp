#include "common.h"
extern "C" char* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00897B80[];
extern "C" u8 D_00859660[];
extern "C" u8 D_00859690[];
extern "C" u8 D_0084A2C0[];
extern "C" void TMainTask_Construct(char*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" char* func_000E5540(char*, int);
extern "C" void Gimmick_Construct(char*, char*);
extern "C" void NNTexList_Construct(char*);
extern "C" int func_0044B2A0(char*, char*);
extern "C" void func_0044B440(char*, char*);
extern "C" void func_0044B590(char*, int, int);
class UnkVirt_0044B000 { public: char pad[0x1C];
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" char* GimSonicBoxPiece_Construct(char* self, char* a1, int a2, int a3, float f) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897B80);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct(self, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_00859660;
    *(void**)(self + 0x48) = D_00859690;
    *(int*)(self + 0x170) = 0;
    *(float*)(self + 0x174) = f;
    *(int*)(self + 0x178) = 0;
    NNTexList_Construct(self + 0x17C);
    if (func_0044B2A0(self, a1)) {
        func_0044B440(self, a1);
        func_0044B590(self, a2, a3);
        ((UnkVirt_0044B000*)self)->v19(2, 0x7D0);
    } else {
        *(u16*)(self + 4) |= 1;
    }
    return self;
}
/* GimSonicBoxPiece_Construct was func_0044B000 (address 0x0044B000); evidence: analysis/naming/names.csv */
