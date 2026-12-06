// SetObjectCharacter_vfunc01 (SLUS_218.46, 36 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" f32 func_001F7E20(s32);
extern "C" s32 func_001EC4E0(f32);
extern "C" s32 SetObjectCharacter_vfunc01(s32 p0) {
    f32 r0 = func_001F7E20(p0);
    s32 r1 = func_001EC4E0(r0);
    return r1;
}
/* SetObjectCharacter_vfunc01 was func_001F7DF0 (address 0x001F7DF0); evidence: analysis/naming/names.csv */
