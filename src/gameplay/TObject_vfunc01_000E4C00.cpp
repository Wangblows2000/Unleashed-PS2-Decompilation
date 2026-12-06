#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[7]; virtual void v0(); virtual void v1(); };
extern W19M D_00877120;
extern W19B D_0087C528;
extern W19M* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(W19M* m);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);

extern "C" void TObject_vfunc01() {
    
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_0087C528);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    D_00872CD8->v1();
}
/* TObject_vfunc01 was func_000E4C00 (address 0x000E4C00); evidence: analysis/naming/names.csv */
