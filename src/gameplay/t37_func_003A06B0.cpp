#include "common.h"
struct G48 { char pad[0x38]; s32 mode; };
extern "C" void* D_00873444;
extern "C" u8 D_00871BF8;
extern "C" G48* D_00872F48;
extern "C" void func_0033A1B0(void* p);
extern "C" void func_0033A140(void* p);
extern "C" void func_003A06B0(void) {
    if (D_00873444 != 0) {
        func_0033A1B0(D_00873444);
        if (D_00871BF8 != 0) {
            s32 b = D_00872F48->mode == 1;
            if (b) func_0033A140(D_00873444);
        } else {
            func_0033A140(D_00873444);
        }
    }
}
