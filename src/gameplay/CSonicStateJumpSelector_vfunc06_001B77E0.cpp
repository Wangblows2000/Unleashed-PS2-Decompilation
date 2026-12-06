/*
 * CSonicStateJumpSelector_vfunc06 -- SLUS_218.46, 0x001B77E0, 72 bytes. Names are placeholders.
 * s0 = func_00164070(); if func_001856C0(s0, 0x20) == 0: func_00185C20(s0), func_001871F0(s0).
 * TENTATIVE: return types of callees.
 */
#include "common.h"
extern "C" void* func_00164070(void);
extern "C" s32 func_001856C0(void* a, s32 b);
extern "C" void func_00185C20(void* a);
extern "C" void func_001871F0(void* a);
extern "C" void CSonicStateJumpSelector_vfunc06(void) {
    void* s0 = func_00164070();
    if (func_001856C0(s0, 0x20) == 0) {
        func_00185C20(s0);
        func_001871F0(s0);
    }
}
/* CSonicStateJumpSelector_vfunc06 was func_001B77E0 (address 0x001B77E0); evidence: analysis/naming/names.csv */
