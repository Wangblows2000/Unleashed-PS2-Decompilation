#include "common.h"
extern "C" void TMainTask_Construct(void* o);
extern "C" void func_00539F80(void* o, void* d, void* t);
extern "C" void* func_000E5540(void* o, int n);
extern "C" void* func_000D6BD0(unsigned int n);
class CC_CEnemiesNutsPool { public: char pad[0x11C]; CC_CEnemiesNutsPool(void* a); };
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" u8 D_00877120[];
extern "C" u8 D_000E4CE0[];
extern "C" u8 D_00885E40[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" int D_008732BC;
static inline void* sobj(int n) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, D_000E4CE0, D_00885E40);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, n);
}
extern "C" void* CEnemiesNutsPool_Create() {
    if (D_008732BC) return 0;
    return new CC_CEnemiesNutsPool(sobj(0xC));
}
/* CEnemiesNutsPool_Create was func_002ECB60 (address 0x002ECB60); evidence: analysis/naming/names.csv */
