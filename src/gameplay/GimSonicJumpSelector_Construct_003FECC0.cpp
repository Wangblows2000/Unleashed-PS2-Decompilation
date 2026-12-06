#include "common.h"
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" int func_000E5540(void*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void func_003D8560(void*);
extern "C" void func_003FF0E0(void*);
extern "C" void func_003FF2E0(void*);
extern "C" void func_003FF300(void*);
extern "C" void func_001F80F0(void*, void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void* a);
extern "C" char D_00877120[]; extern "C" char D_00891F10[];
extern "C" u8 D_00857A90[];
extern "C" void* D_00872CD8; extern "C" s8 D_00872C48;
static inline int getv() {
    if (!D_00872CD8) {
        if (!D_00872C48) { TMainTask_Construct(D_00877120); func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00891F10); D_00872C48 = 1; }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 8);
}
class CC_Gimmick_2 { public: char pad[0x1C]; virtual void v0() {} CC_Gimmick_2(void* p, int b); };
struct W17 { u32 w[17]; };
class GimSonicJumpSelector : public CC_Gimmick_2 {
public:
    char pad2[0x170 - 0x20];
    u8 f170;
    W17 w174;
    char pad3[0x228 - 0x1B8];
    u8 f228, f229;
    char pad4[2];
    s32 t22C[8];
    GimSonicJumpSelector(void* p);
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {} virtual void v4() {}
    virtual void v5() {} virtual void v6() {} virtual void v7() {} virtual void v8() {} virtual void v9() {}
    virtual void v10() {} virtual void v11() {} virtual void v12() {} virtual void v13() {} virtual void v14() {}
    virtual void v15() {} virtual void v16() {} virtual void v17() {} virtual void v18() {}
    virtual void v19(int, int);
};
GimSonicJumpSelector::GimSonicJumpSelector(void* p) : CC_Gimmick_2(p, getv()) {
    *(void**)((char*)this + 0x48) = D_00857A90;
    f170 = 0;
    w174 = *(W17*)p;
    NNModel_Construct((char*)this + 0x1B8);
    NNTexList_Construct((char*)this + 0x1D8);
    NNMotion_Construct((char*)this + 0x1F0);
    func_003D8560((char*)this + 0x218);
    f228 = 0; f229 = 0;
    for (int i = 0; i < 4; i++) { t22C[i*2] = -1; t22C[i*2+1] = -1; }
    func_003FF0E0(this);
    func_003FF2E0(this);
    func_003FF300(this);
    func_001F80F0(this, &func_001F9D00((char*)this + 0xC0));
    v19(2, 0x7D0);
}
/* GimSonicJumpSelector_Construct was func_003FECC0 (address 0x003FECC0); evidence: analysis/naming/names.csv */
