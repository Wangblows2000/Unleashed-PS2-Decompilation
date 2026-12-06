#include "common.h"
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void* p, void* f, void* g);
extern "C" s32 func_000E5540(void* p, s32 a);
extern "C" void TObject_Construct(void* p, s32 a);
extern "C" char D_00877120[];
extern "C" char D_00885AF0[];
extern "C" char D_00853060[];
extern "C" char D_00852FC0[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
struct O5630 { char pad[4]; u16 h4; char p2[0x16]; void* vt1C; s32 w20; char p3[4]; s32 w28; s8 b2C; };
extern "C" O5630* CSonicEffectStompingFollow_Construct(O5630* t, s32 a) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00885AF0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(t, func_000E5540(D_00872CD8, 0x11));
    t->vt1C = D_00853060;
    t->w20 = a;
    t->h4 |= 8;
    t->vt1C = D_00852FC0;
    t->w28 = 0;
    t->b2C = 0;
    return t;
}
/* CSonicEffectStompingFollow_Construct was func_002D5630 (address 0x002D5630); evidence: analysis/naming/names.csv */
