/*
 * func_00167510 -- SLUS_218.46, 0x00167510, 140 bytes. Names are placeholders; original source file unknown.
 * Looks up key through func_00167170; returns 0 if not found. Index -1 gives *out = 1.0; otherwise a second
 * lookup by index and *out = func_00167660(entry) (1.0 when that lookup fails). Returns 1 when found.
 * Register-proven: self=$a0, a1 passed through, out=$a2, key=$a3 (callers pass 0x135 in $a3).
 * Matching needs the nested 'if (found) {...} return 0;' form: an early 'if (!found) return 0;' inverts the
 * branch. TENTATIVE: names, types of a1/entry.
 */
#include "common.h"
extern "C" {
s32 func_00167170(void* self, void* out, s32* outIndex, s32 key);
f32 func_00167660(void* entry);
}
extern "C" s32 func_00167510(void* self, void* a1, f32* out, s32 key) {
    s32 index;
    void* entry;
    if (func_00167170(self, a1, &index, key)) {
        if (index == -1) {
            *out = 1.0f;
            return 1;
        }
        if (func_00167170(self, &entry, 0, index)) {
            *out = func_00167660(entry);
            return 1;
        }
        *out = 1.0f;
        return 1;
    }
    return 0;
}
