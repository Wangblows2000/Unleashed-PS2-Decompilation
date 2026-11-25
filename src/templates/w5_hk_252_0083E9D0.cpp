// Family template (generated from the seed 0x0083E9D0, then checked by match_family.py): static initialiser of an
// MW library translation unit in the Havok range. It defines, in this order, 4-word records built by an inline
// constructor (UnkRec4) and objects built by the out-of-line 13-argument constructor at 0x00553B30 (no destructor
// registered). Data at the referenced addresses (class-name strings such as "hkaBoneAttachment", 0x18-byte member
// descriptor arrays) suggests Havok class reflection (TENTATIVE; no Havok names used).
// Matches only with pre-3.0.1b87 compilers (3.0-011126, 3.0.1-020123, 3.0.3-020716, 3.0b22/38/50/52), not b210;
// recorded with mwcps2-3.0b52-030722.
// SYMBOL: *
#include "common.h"
extern "C" char D_@A0@[];
extern "C" char D_@A1@[];
extern "C" char D_@A2@[];
extern "C" char D_@A3@[];
extern "C" void func_@A4@(void*);
extern "C" void func_@A5@(void*);
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_@A6@(D_@A0@, 0, (void*)func_@A4@, 0);
CC_00553B30 D_@A7@(D_@A0@, 0, @N0@, 0, 0, 0, 0, D_@A2@, @N1@, 0, 0, 0);
UnkRec4 D_@A8@(D_@A1@, 0, (void*)func_@A5@, 0);
CC_00553B30 D_@A9@(D_@A1@, 0, @N2@, 0, 0, 0, 0, D_@A3@, @N3@, 0, 0, 0);
