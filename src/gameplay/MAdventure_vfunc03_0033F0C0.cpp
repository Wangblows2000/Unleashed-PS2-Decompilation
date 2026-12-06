#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
class I1 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct I2 { char pad[0x24]; s32 f24; };
extern S509 D_00877120, D_00874500;
extern W19B D_008869E0, D_00886A40;
extern I1* D_00872CD8;
extern I2* D_00872C08;
extern s8 D_00872C48, D_00872C04;
extern void* D_00872F48;
extern f32 D_008709A8;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000D0230(S509*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_001EC8F0(void*, f32);
extern "C" f32 func_001ECB90(void*, f32);
extern "C" void func_001EC990(void*, f32);
extern "C" s8 AdventureScript_Update(void*, f32);
extern "C" s32 MAdventure_vfunc03(char* a) {
    char* t = *(char**)(a + 0x38);
    func_001EC8F0(D_00872F48, D_008709A8);
    f32 f = func_001ECB90(D_00872F48, D_008709A8);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008869E0);
            D_00872C48 = 1;
        }
        D_00872CD8 = (I1*)&D_00877120;
    }
    D_00872CD8->v3(f);
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_00886A40);
            D_00872C04 = 1;
        }
        D_00872C08 = (I2*)&D_00874500;
    }
    I2* g = D_00872C08;
    s32 n = g->f24 + 1;
    s32 s = 0;
    g->f24 = n;
    s8 r = AdventureScript_Update(t, f);
    if (r >= 2) s = 2;
    if (*(s32*)(t + 0x3F8)) s = 7;
    func_001EC990(D_00872F48, D_008709A8);
    return s;
}
/* MAdventure_vfunc03 was func_0033F0C0 (address 0x0033F0C0); evidence: analysis/naming/names.csv */
