#include "common.h"
struct S38 { u32 w[14]; };
struct C_0084A2C0 {
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
class UnkVirt_004DEF70 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(s32 a, s32 b);
};
extern "C" u8 D_0085CEB0[];
extern "C" u8 D_0085CEE0[];
extern "C" void* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00898830[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void* func_000E5540(void* p, s32 n);
extern "C" void Gimmick_Construct2(void* s, S38* a, void* b);
extern "C" void __construct_array(void* p, void (*c)(), void (*d)(), s32 sz, s32 n);
extern "C" void NNModel_Construct();
extern "C" void NNModel_Destruct();
extern "C" void NNTexList_Construct();
extern "C" void NNTexList_Destruct();
extern "C" void NNMotion_Construct();
extern "C" void NNMotion_Destruct();
extern "C" void func_004DF5D0(void* s);
extern "C" void func_004DF820(void* s);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_001F80F0(void* s, const C_0084A2C0& v);
extern "C" char* GimMissPointMarker_Construct(char* self, S38* a) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00898830);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    Gimmick_Construct2(self, a, func_000E5540(D_00872CD8, 8));
    *(void**)(self + 0x1C) = D_0085CEB0;
    *(void**)(self + 0x48) = D_0085CEE0;
    *(S38*)(self + 0x170) = *a;
    __construct_array(self + 0x1A8, NNModel_Construct, NNModel_Destruct, 0x20, 3);
    __construct_array(self + 0x208, NNTexList_Construct, NNTexList_Destruct, 0x18, 3);
    __construct_array(self + 0x250, NNMotion_Construct, NNMotion_Destruct, 0x28, 2);
    *(u8*)(self + 0x2A0) = 0;
    *(u8*)(self + 0x2A1) = 0;
    if (*(f32*)(self + 0x1A0) < 1.0f) {
        *(f32*)(self + 0x1A0) = 3.0f;
    }
    func_004DF5D0(self);
    func_004DF820(self);
    func_001F80F0(self, func_001F9D00(self + 0xC0));
    ((UnkVirt_004DEF70*)self)->v19(2, 2000);
    return self;
}
/* GimMissPointMarker_Construct was func_004DEF70 (address 0x004DEF70); evidence: analysis/naming/names.csv */
