/* func_00527A60 (table, name) -> number, -1: none.  Table { kind (0: as it comes, 1: sorted), count, entries { number, name } }: the nodes of a model by name.
 * Objects ask for the same few nodes every update (Moray: 13 searches, 361 compares).  Where a name was found last is tried first, and is the answer only if
 * the entry there, read now, has that name: a table that was unloaded, moved or replaced (another stage, another overlay) can only make the try fail, then it is
 * searched as ever.  So nothing has to be forgotten.  Names are unique within a table (all 1,294 name
 * chunks of the extracted model files).  Test: tests/asm_c/test_nodefind.sh. */
#include "shared.h"
extern "C" s32 func_00681890(u32, u32);   /* strcmp */
extern "C" s32 func_00527A60(u32 t, u32 name) {   /* argmask: 3 0 0 - */
    static uint16_t last[128];
    const u32 kind = W(t), e = W(t + 8), h = (t >> 4 ^ t >> 11 ^ name >> 2 ^ name >> 9) & 127, l = last[h];
    const s32 n = (s32)W(t + 4);
    if (kind > 1) return -1;
    if ((s32)l < n && !func_00681890(name, W(e + 8 * l + 4))) return (s32)W(e + 8 * l);
    s32 i = 0;
    if (!kind) {
        for (; ; i++) { if (i >= n) return -1; if (!func_00681890(name, W(e + 8 * i + 4))) break; }
    } else {
        for (s32 hi = n;;) {
            if (hi - i <= 0) return -1;
            const s32 m = (i + hi) >> 1, r = func_00681890(name, W(e + 8 * m + 4));
            if (!r) { i = m; break; }
            if (r > 0) i = m; else hi = m;
        }
    }
    last[h] = (uint16_t)i;
    return (s32)W(e + 8 * i);
}
