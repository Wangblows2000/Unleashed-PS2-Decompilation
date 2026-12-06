/*
 * func_00456AD0 -- SLUS_218.46, 0x00456AD0, 836 bytes. Names are placeholders.
 * Constructor of class MEvilResult3 (vtable 0x008599F0): base ctor 0x000D85D0, member at +0x98
 * (ctor 0x000DA100), helper object at +0x108, then initialises three singletons
 * (0x00874C40, 0x008771D0, 0x00877120).
 */
#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00897CC0[];
extern "C" char* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0(void* p);
extern "C" char D_008771D0[];
extern "C" char D_00897CD0[];
extern "C" char* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" void func_000D2F60(void* p);
extern "C" void func_000D2F90(void* p);
extern "C" char D_00877120[];
extern "C" char D_00897CE0[];
extern "C" char* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* chain);
extern "C" void* func_000D6BD0(int n);
extern "C" void* func_00457180(void* p, void* o);
extern "C" void func_000D8FB0(void* p);
extern "C" void func_000E1750(void* p);
extern "C" void func_000E1BB0(void* p, int a);
extern "C" void func_0029DFE0(void* p, void* s);
extern "C" char D_007A6CD8[];
extern "C" void DisplayerListArray_Create(void* p);
extern "C" void func_000E5300(void* p);
extern "C" void func_000E52F0(void* p, int a);
extern "C" void func_000E52E0(void* p);
extern "C" void func_00680470(u32 a);
extern "C" void* func_000E5540(void* p, int a);
extern "C" void CExpUpOrb_Construct_New(void* p);

static inline char* instA() {
    if (D_00872CC0 == 0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00897CC0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline char* instB() {
    if (D_00872C64 == 0) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_00897CD0);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
static inline char* instC() {
    if (D_00872CD8 == 0) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00897CE0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}

class CC_000D85D0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
    char pad4[0x94];
    CC_000D85D0();
};
class CC_NNTexList { public: char pad[0x68]; CC_NNTexList(); };
struct H { char pad[0x100]; s16 h100; };
class MEvilResult3 : public CC_000D85D0 {
public:
    CC_NNTexList m98;
    s32 f100;
    char pad104[4];
    H* f108;
    MEvilResult3();
};

MEvilResult3::MEvilResult3() {
    void* p = func_000D6BD0(0x104);
    if (p) p = func_00457180(p, this);
    f108 = (H*)p;
    func_000D8FB0(this);
    func_000E1750(instA());
    func_000E1BB0(instA(), 0);
    func_0029DFE0(v10(), D_007A6CD8);
    f108->h100 = 0;
    DisplayerListArray_Create(instB());
    func_000E5300(instC());
    func_000E52F0(instC(), 2);
    func_000E52E0(instC());
    func_00680470(0xDEAD0CAB);
    CExpUpOrb_Construct_New(func_000E5540(instC(), 0xE));
    f100 = 0;
}
