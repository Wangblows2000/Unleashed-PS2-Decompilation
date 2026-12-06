// HeapStack_Pop (SLUS_218.46, 28 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00872C98;
extern "C" u32 D_00872C90;
extern "C" void HeapStack_Pop() {
    *(u8*)((u8*)&D_00872C90 + D_00872C98) = 0;
    D_00872C98 = (D_00872C98 + -1);
}
/* HeapStack_Pop was func_000D64A0 (address 0x000D64A0); evidence: analysis/naming/names.csv */
