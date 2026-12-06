#include "common.h"
struct P { u32 w[24]; };
struct M { u8 b[0x40]; };
extern "C" void func_001F94C0(void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
struct B3 { u8 a, b, c; B3() : a(0), b(0), c(0) {} };
struct Box { CVector a, b, c, d; };
class CC_Gimmick_2 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32); virtual void v20(); virtual void v21(s32, s32);
    char pad2[0x48 - 0x20];
    CC_Gimmick_2(const P* p, s32 x);
};
extern "C" u8 D_0085AAC0[];
struct V48 { void* vt; V48() { vt = D_0085AAC0; } };
class CC_NNModel { public: char pad[0x20]; CC_NNModel(); };
class CC_NNTexList { public: char pad[0x18]; CC_NNTexList(); };
class CC_NNMotion { public: char pad[0x28]; CC_NNMotion(); };
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_000E5540(void*, s32);
extern "C" u8 D_00877120[];
extern "C" u8 D_00898100[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
static inline void* Mgr() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00898100);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
class GimEvilBigElevator;
extern "C" void func_00487B70(GimEvilBigElevator*);
extern "C" void func_00487C20(GimEvilBigElevator*);
extern "C" void func_00487D90(GimEvilBigElevator*);
extern "C" CVector func_001F9D00(const M&);
extern "C" void func_001F80F0(GimEvilBigElevator*, const CVector&);
class GimEvilBigElevator : public CC_Gimmick_2 {
public:
    V48 m48;
    char pad3[0xC0 - 0x4C];
    M mC0;
    char pad4[0x170 - 0x100];
    P p;
    CC_NNModel m1D0;
    CC_NNTexList m1F0;
    CC_NNMotion m208;
    B3 b230;
    char pad5[0x240 - 0x233];
    Box box;
    char pad6[0x20];
    CVector v2A0;
    CVector v2B0;
    s32 i2C0, i2C4;
    virtual void v0();
    GimEvilBigElevator(const P* q);
};
GimEvilBigElevator::GimEvilBigElevator(const P* q) : CC_Gimmick_2(q, func_000E5540(Mgr(), 8)), p(*q) {
    i2C0 = -1;
    i2C4 = -1;
    func_00487B70(this);
    func_00487C20(this);
    func_00487D90(this);
    func_001F80F0(this, func_001F9D00(mC0));
    v19(2, 2000);
    v21(4, 2000);
}
/* GimEvilBigElevator_Construct was func_00487610 (address 0x00487610); evidence: analysis/naming/names.csv */
