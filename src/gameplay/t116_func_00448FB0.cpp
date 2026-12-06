#include "common.h"
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" int func_000E5540(void*, int);
extern "C" void Gimmick_Construct(void*, int);
extern "C" void NNTexList_Construct(void*);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void TObject_Construct(void*, int);
extern "C" char* func_00552A30(int, unsigned int, int);
extern "C" int func_00449360(void*, int);
extern "C" void func_004494F0(void*, int, int);
extern "C" s8 D_00872C48;
extern "C" char* D_00872CD8;
extern "C" char D_00877120[];
extern "C" char D_00897B50[];
extern "C" u8 D_00859550[];
extern "C" u8 D_00859580[];
extern "C" u8 D_008595C0[];
extern "C" int D_00872F58;
extern "C" int D_008736E8;
extern "C" void* D_008736E4;
static inline char* inst() {
    if (D_00872CD8 == 0) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00897B50);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct CC_hkpBoxShape {
    void* operator new(unsigned int n) { char* r = func_00552A30(D_00872F58, n, 0x26); *(s16*)(r + 4) = n; return r; }
    CC_hkpBoxShape(const V4& v, f32 f);
    char pad[0x30];
};
static inline void initX(char* pad) {
    {
        TObject_Construct(pad, func_000E5540(inst(), 3));
        *(void**)(pad + 0x1C) = D_008595C0;
        *(void**)(pad + 0x20) = 0;
        *(void**)(pad + 0x20) = new CC_hkpBoxShape(V4(0.1f, 0.1f, 0.1f, 0.0f), 0.05f);
    }
}
class UnkVirt_00448FB0 { public: char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); };
extern "C" char* GimSonicBreakablePiece_Construct(char* self, int a1, int a2, int a3, f32 f) {
    Gimmick_Construct(self, func_000E5540(inst(), 8));
    *(void**)(self + 0x1C) = D_00859550;
    *(void**)(self + 0x48) = D_00859580;
    *(int*)(self + 0x170) = 0;
    *(f32*)(self + 0x174) = f;
    *(int*)(self + 0x178) = 0;
    NNTexList_Construct(self + 0x17C);
    *(int*)(self + 0x194) = 0;
    *(int*)(self + 0x198) = 0;
    D_008736E8++;
    if (D_008736E4 == 0) {
        char* p;
        if ((p = (char*)func_000D6BD0(0x24)) != 0) initX(p);
        D_008736E4 = p;
    }
    if (func_00449360(self, a1)) {
        func_004494F0(self, a2, a3);
        ((UnkVirt_00448FB0*)self)->v19(2, 2000);
    } else {
        *(u16*)(self + 4) |= 1;
    }
    return self;
}
/* GimSonicBreakablePiece_Construct was func_00448FB0 (address 0x00448FB0); evidence: analysis/naming/names.csv */
