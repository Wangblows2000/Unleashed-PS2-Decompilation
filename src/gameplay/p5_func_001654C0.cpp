#include "common.h"
#pragma inline_depth(6)
struct N1654C0 { char pad[0x10]; N1654C0* child; char pad2[4]; s32 key; };
extern "C" inline s32 func_00165380(s32* p) { return *p; }
extern "C" inline N1654C0* func_00165390(N1654C0** p) { return *p; }
extern "C" inline N1654C0* func_001653A0(N1654C0** p) { return *p; }
extern "C" inline bool func_001654C0(N1654C0* n, s32 key) {
    s32 k = func_00165380(&n->key);
    if (k == key) return true;
    if (func_00165390(&n->child)) return func_001654C0(func_001653A0(&n->child), key);
    return false;
}
// Taking the address forces an out-of-line copy of the recursive inline function.
void* p5_ref_001654C0 = (void*)&func_001654C0;
