/*
 * func_00250DC0 -- SLUS_218.46, 0x00250DC0, 80 bytes. Names are placeholders.
 * TENTATIVE: parameter and callee types; see body.
 */
#include "common.h"
extern "C" void* D_008735EC;
extern "C" void func_003618C0(u8* a, u8* b);
extern "C" void func_002F88D0(void);
extern "C" void func_00403900(void* p);
extern "C" s32 func_00250DC0(u8* a0, u8* a1) {
    func_003618C0(a0, a1);
    func_002F88D0();
    if (*(u8*)(a1 + 0x10) == 0) {
        if (D_008735EC != 0) {
            func_00403900(D_008735EC);
        }
    }
    return 1;
}
