#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct P38 { s32 w[14]; };
class UnkVirt_004F38D0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32);
};
inline void* operator new[](unsigned int, void* p) { return p; }
extern "C" u8 D_0085D2D0[];
extern "C" u8 D_0085D300[];
extern "C" {
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00898990[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000E5540(void*, s32);
void Gimmick_Construct2(u8*, P38*, void*);
void NNModel_Construct(void*);
void NNTexList_Construct(void*);
void NNMotion_Construct(void*);
void func_004F4830(u8*);
void func_004F49C0(u8*);
C_0084A2C0 func_001F9D00(const void*);
void func_001F80F0(u8*, const C_0084A2C0&);
}
inline void* GetMgr() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00898990);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" u8* GimEvilCrank2_Construct(u8* p, P38* a) {
    Gimmick_Construct2(p, a, func_000E5540(GetMgr(), 5));
    *(void**)(p + 0x1C) = D_0085D2D0;
    *(void**)(p + 0x48) = D_0085D300;
    p[0x170] = 0;
    *(P38*)(p + 0x174) = *a;
    NNModel_Construct(p + 0x1AC);
    NNTexList_Construct(p + 0x1CC);
    NNMotion_Construct(p + 0x1E4);
    *(s32*)(p + 0x20C) = 0;
    *(s32*)(p + 0x210) = 0;
    *(s32*)(p + 0x214) = 2;
    *(s32*)(p + 0x218) = 2;
    new (p + 0x21C) char[16]();
    *(s32*)(p + 0x330) = -1;
    *(s32*)(p + 0x334) = -1;
    func_004F4830(p);
    func_004F49C0(p);
    ((UnkVirt_004F38D0*)p)->v19(2, 0x7D0);
    func_001F80F0(p, func_001F9D00(p + 0xC0));
    return p;
}
/* GimEvilCrank2_Construct was func_004F38D0 (address 0x004F38D0); evidence: analysis/naming/names.csv */
