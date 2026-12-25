/* func_000E2B30 (map, map, row) -- (bin2asm, no decomp source): an action of the pad's map goes off or stays off. Verification: tests/asm_c/test_padmap.sh. */
#include "pad_map.h"
extern "C" void func_000E2B30(u32, u32 s, u32 row) { action_off(s, row); }
