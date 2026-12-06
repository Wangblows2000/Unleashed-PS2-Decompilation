#include "common.h"
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, int f);
extern "C" void* func_000E5540(void* p, int k);
extern "C" void TObject_Construct(void* p, void* q);
extern "C" void func_00430430(void* p);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" char D_00877120[];
extern "C" char D_00897910[];
extern "C" s8 D_00872C48;
extern "C" void* D_00872CD8;
extern "C" u8 D_00859230[];
struct S { char pad[0x1C]; void* vt; int f20; int f24; };
extern "C" S* StaticGimSonicCannon_Construct(S* s) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00897910);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(s, func_000E5540(D_00872CD8, 3));
    s->vt = D_00859230;
    s->f20 = 0;
    s->f24 = 0;
    func_00430430(s);
    return s;
}
/* StaticGimSonicCannon_Construct was func_00430310 (address 0x00430310); evidence: analysis/naming/names.csv */
