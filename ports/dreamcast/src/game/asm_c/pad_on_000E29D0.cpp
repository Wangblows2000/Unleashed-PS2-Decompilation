/* func_000E29D0 (map, map, row, what to update) -- (bin2asm, no decomp source): an action of the pad's map goes on or stays on. Verification: tests/asm_c/test_padmap.sh. */
#include "pad_map.h"
extern "C" void func_000E29D0(u32 m, u32 s, u32 row, u32 what) { action_on(m, s, row, what); }
