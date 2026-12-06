#include "common.h"
struct Chain { u32 d[4]; };
struct SA { u32 d[2]; void* w8; };
struct SB { u32 d[8]; };
struct SC { u32 d[2]; };
extern SA D_00874A00;
extern SB D_00877120;
extern SC D_00872C50;
extern Chain D_008771A8;
extern Chain D_00877110;
extern Chain D_00877198;
extern SA* D_00873264;
extern SB* D_00872CD8;
extern SC* D_00873080;
extern s8 D_00872C2C;
extern s8 D_00872C48;
extern s8 D_00872C4C;
extern "C" {
void func_002C2510(SA*);
void func_002C2570();
void TMainTask_Construct(SB*);
void TMainTask_Destruct();
void func_00222930(SC*);
void func_00222940();
void func_00539F80(void* m, void (*d)(), Chain* b);
void* func_00420340();
void func_00420440(void*);
void* func_0047D8A0();
void func_0047DA90(void*);
void func_004FC430();
void func_000D47D0();
void func_002C06B0(void*);
void func_002C26A0(SA*);
void func_000DECF0();
void func_000E4F00(SB*);
void func_00222A70(SC*);
}
inline SA* instA() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_008771A8);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
inline SB* instB() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00877110);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
inline SC* instC() {
    if (!D_00873080) {
        if (!D_00872C4C) {
            func_00222930(&D_00872C50);
            func_00539F80(&D_00872C50, func_00222940, &D_00877198);
            D_00872C4C = 1;
        }
        D_00873080 = &D_00872C50;
    }
    return D_00873080;
}
extern "C" void func_000D1250() {
    func_00420440(func_00420340());
    func_0047DA90(func_0047D8A0());
    func_004FC430();
    func_000D47D0();
    if (instA()->w8) func_002C06B0(instA()->w8);
    func_002C26A0(instA());
    func_000DECF0();
    func_000E4F00(instB());
    func_00222A70(instC());
}
