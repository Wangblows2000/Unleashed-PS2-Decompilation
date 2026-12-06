#include "common.h"
extern "C" void* func_000D6BD0(s32 size);
extern "C" void* CVector_Construct32(void* obj, u8* owner);
extern "C" void MWorld_vfunc00(u8* self) {
    void* p = func_000D6BD0(0x60);
    if (p != 0) {
        p = CVector_Construct32(p, self);
    }
    *(void**)(self + 0xC) = p;
}
/* MWorld_vfunc00 was func_00275B90 (address 0x00275B90); evidence: analysis/naming/names.csv */
