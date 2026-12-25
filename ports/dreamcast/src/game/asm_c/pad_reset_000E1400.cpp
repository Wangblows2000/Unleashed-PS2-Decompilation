/* func_000E1400 (map or pad) -- (bin2asm, no decomp source): everything up, its copy of the pad at rest. Verification: tests/asm_c/test_padmap.sh. */
#include <string.h>
#include "pad_map.h"
extern "C" u32 func_000E1400(u32 m) {
    memset((void *)(uintptr_t)m, 0, 0xF8);
    W(m + 4) = ~0u; W(m + 0xF8) = ~0u;
    B(m + 0xFC) = B(m + 0xFD) = B(m + 0xFE) = 0;
    return m + 0xE8;   /* what the original leaves in v0 (its last memset) */
}
