#include "common.h"
struct B80 { int w[22]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class C_00859190 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00859190[];
extern "C" char D_008591C0[];
extern "C" char D_00897910[];
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void TMainTask_Destruct();
extern "C" int func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_00424D00();
extern "C" char D_007C2DE0[];
extern "C" void func_001FA490(void*, void*);
extern "C" void func_0042ADF0(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void func_004302C0();
extern "C" void func_00430C30(void*);
extern "C" void func_00430D40(void*);
extern "C" void func_00430F00(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, C_0084A2C0*);
extern "C" char* GimSonicCannon_Construct(char* self, B80* src) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00897910);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, src, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_00859190;
    *(void**)(self + 0x48) = D_008591C0;
    *(u8*)(self + 0x170) = 0;
    *(B80*)(self + 0x174) = *src;
    NNModel_Construct(self + 0x1CC);
    NNTexList_Construct(self + 0x1EC);
    NNMotion_Construct(self + 0x204);
    *(u8*)(self + 0x22C) = 0;
    *(u8*)(self + 0x22D) = 0;
    *(u8*)(self + 0x22E) = 0;
    *(u8*)(self + 0x22F) = 0;
    *(int*)(self + 0x230) = 0;
    func_001FA490(self + 0x240, D_007C2DE0);
    func_004302C0();
    func_00430C30(self);
    func_00430D40(self);
    func_00430F00(self);
    { C_0084A2C0 t = func_001F9D00(self + 0xC0);
      func_001F80F0(self, &t); }
    ((C_00859190*)self)->v19(2, 0x7D0);
    return self;
}
/* GimSonicCannon_Construct was func_00430910 (address 0x00430910); evidence: analysis/naming/names.csv */
