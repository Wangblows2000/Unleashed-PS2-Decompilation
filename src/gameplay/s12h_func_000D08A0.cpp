#include "common.h"
struct I1 { char pad[0x1C]; s32 f1C; s32 f20; char pad24[4]; s32 f28; s32 f2C; };
struct I2 { char pad[4]; };
struct X { char pad[4]; s32 f4; };
extern "C" I1* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" char D_00874500[];
extern "C" char D_00877218[];
extern "C" I2* D_008739FC;
extern "C" s8 D_00872C40;
extern "C" char D_008759C0[];
extern "C" char D_00875990[];
extern "C" void* D_00872CAC;
extern "C" s32 D_0087F874[];
extern "C" s32 D_0087C330[];
extern "C" s32 D_0087C32C[];
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0(void* p);
extern "C" void CMemoryCard_Construct(void* p);
extern "C" void CMemoryCard_Destruct(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* c);
extern "C" s32 func_000D8D70(void* p);
extern "C" void func_004F93B0(I2* p);
extern "C" void func_000D1470(X* s, s32 a);
extern "C" void func_000D0CD0(X* s);
inline I1* inst1() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00877218);
            D_00872C04 = 1;
        }
        D_00872C08 = (I1*)D_00874500;
    }
    return D_00872C08;
}
inline I2* inst2() {
    if (!D_008739FC) {
        if (!D_00872C40) {
            CMemoryCard_Construct(D_008759C0);
            func_00539F80(D_008759C0, CMemoryCard_Destruct, D_00875990);
            D_00872C40 = 1;
        }
        D_008739FC = (I2*)D_008759C0;
    }
    return D_008739FC;
}
inline bool is4() { return inst1()->f28 == 4; }
extern "C" s32 func_000D08A0(X* s) {
    switch (inst1()->f28) {
    case 1: s->f4 = func_000D8D70(D_00872CAC); break;
    case 3: s->f4 = func_000D8D70(D_00872CAC); break;
    case 2: s->f4 = func_000D8D70(D_00872CAC); break;
    case 4: s->f4 = func_000D8D70(D_00872CAC); break;
    default: s->f4 = func_000D8D70(D_00872CAC); break;
    }
    if (D_0087F874[0]) {
        s->f4 = 2;
        D_0087F874[0] = 0;
    }
    func_004F93B0(inst2());
    if (s->f4) {
        switch (s->f4) {
        case 3: func_000D1470(s, inst1()->f2C); break;
        case 2: func_000D1470(s, inst1()->f2C); break;
        case 6: func_000D0CD0(s); break;
        case 7: func_000D0CD0(s); break;
        case 5: func_000D0CD0(s); break;
        case 4: func_000D0CD0(s); break;
        }
    }
    inst1()->f1C += D_0087C330[0] / D_0087C32C[0];
    s32 b = inst1()->f28 == 4;
    if (b) {
        inst1()->f20 += D_0087C330[0] / D_0087C32C[0];
    }
    return 0;
}
