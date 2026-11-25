/*
 * func_00451ED0 -- SLUS_218.46, 0x00451ED0, 136 bytes. Names are placeholders; original source file unknown.
 * Maps the s8 mode returned by func_0047DAA0(func_0047D8A0()) to 0..5 with a switch (jump table at
 * 0x007FB8D0); result variable initialised to 0 before the switch, 'case 0' needs an explicit assignment.
 * NOT a tool-verified match: jump table is an anonymous compiler symbol (bytes NORMALIZED, table entries
 * checked by hand).
 */
#include "common.h"
extern "C" {
void* func_0047D8A0(void);
s8 func_0047DAA0(void* obj);
}
extern "C" s32 func_00451ED0(void) {
    s8 mode = func_0047DAA0(func_0047D8A0());
    s32 result = 0;
    switch (mode) {
    case 0: result = 0; break;
    case 1: result = 1; break;
    case 2: result = 1; break;
    case 3: result = 2; break;
    case 4: result = 3; break;
    case 6: result = 4; break;
    case 5: result = 5; break;
    }
    return result;
}
