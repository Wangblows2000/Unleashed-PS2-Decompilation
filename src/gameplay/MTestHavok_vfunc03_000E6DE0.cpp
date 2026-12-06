#include "common.h"
struct BagA { u32 d[4]; };
struct OA { u32 d[8]; };
class UnkVirt_000E6DE0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 a); };
struct OC { char pad[0x24]; s32 cnt; };
extern OA D_00874C40; extern BagA D_0087C598; extern OA* D_00872CC0; extern s8 D_00872C34;
extern UnkVirt_000E6DE0 D_00877120; extern BagA D_0087C5B8; extern UnkVirt_000E6DE0* D_00872CD8; extern s8 D_00872C48;
extern OC D_00874500; extern BagA D_0087C5C8; extern OC* D_00872C08; extern s8 D_00872C04;
extern f32 D_008709A8;
extern "C" {
void func_000E1670(OA*);
void func_000E16E0();
void func_000E1A70(OA*, f32);
void TMainTask_Construct(UnkVirt_000E6DE0*);
void TMainTask_Destruct();
void func_000D0230(OC*);
void func_000D02D0();
void func_00539F80(void*, void (*)(), BagA*);
void func_000E7020(void*);
void MTestHavok_vfunc03(void* s) {
    if (!D_00872CC0) {
        if (!D_00872C34) { func_000E1670(&D_00874C40); func_00539F80(&D_00874C40, func_000E16E0, &D_0087C598); D_00872C34 = 1; }
        D_00872CC0 = &D_00874C40;
    }
    func_000E1A70(D_00872CC0, D_008709A8);
    if (!D_00872CD8) {
        if (!D_00872C48) { TMainTask_Construct(&D_00877120); func_00539F80(&D_00877120, TMainTask_Destruct, &D_0087C5B8); D_00872C48 = 1; }
        D_00872CD8 = &D_00877120;
    }
    D_00872CD8->v3(D_008709A8);
    if (!D_00872C08) {
        if (!D_00872C04) { func_000D0230(&D_00874500); func_00539F80(&D_00874500, func_000D02D0, &D_0087C5C8); D_00872C04 = 1; }
        D_00872C08 = &D_00874500;
    }
    D_00872C08->cnt = D_00872C08->cnt + 1;
    func_000E7020(s);
}
}
/* MTestHavok_vfunc03 was func_000E6DE0 (address 0x000E6DE0); evidence: analysis/naming/names.csv */
