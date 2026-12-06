/*
 * ActionDispScheduler_vfunc00 -- SLUS_218.46, 0x000FCC60, 68 bytes. Names are placeholders.
 * Calls func_000F60E0 on a non-null first field, then sets and clears byte 0xD0 around func_000DEB10.
 * TENTATIVE: parameter type; meaning of byte 0xD0 and of callee arguments.
 */
#include "common.h"
extern "C" void func_000F60E0(void* p);
extern "C" void func_000DEB10(void);
extern "C" void ActionDispScheduler_vfunc00(u8* self) {
    void* p = *(void**)self;
    if (p != 0) {
        func_000F60E0(p);
    }
    self[0xD0] = 1;
    func_000DEB10();
    self[0xD0] = 0;
}
/* ActionDispScheduler_vfunc00 was func_000FCC60 (address 0x000FCC60); evidence: analysis/naming/names.csv */
