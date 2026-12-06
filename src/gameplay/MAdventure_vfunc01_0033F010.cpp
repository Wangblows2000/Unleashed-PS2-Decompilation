#include "common.h"
extern "C" char D_00874500[];
extern "C" char D_00886A40[];
extern "C" void* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" int func_003207A0(void* a);
extern "C" void func_000D0230(void* a);
extern "C" void func_000D02D0(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_000D0320(void* a, int b, int c);
extern "C" int func_0033D3D0(void* a);
extern "C" int MAdventure_vfunc01(char* self) {
    if (func_003207A0(self)) {
        if (!D_00872C08) {
            if (!D_00872C04) {
                func_000D0230(D_00874500);
                func_00539F80(D_00874500, (void*)func_000D02D0, D_00886A40);
                D_00872C04 = 1;
            }
            D_00872C08 = D_00874500;
        }
        void* p = D_00872C08;
        int r = func_003207A0(self);
        func_000D0320(p, 0x1F, r);
        return 2;
    }
    return func_0033D3D0(*(void**)(self + 0x38));
}
/* MAdventure_vfunc01 was func_0033F010 (address 0x0033F010); evidence: analysis/naming/names.csv */
