// Family template: static initialiser of a translation unit (MW library code in the Havok range) that defines
//   - D_@A2@: a 4-word record built by an inline constructor {name, 0, function @A1@, 0}, and
//   - D_@A4@: an object built by the out-of-line 13-argument constructor at 0x00553B30
//     (name, 0, size @N0@, 0, 0, 0, 0, array D_@A3@, count @N1@, 0, 0, 0); no destructor is registered.
// The name string D_@A0@ is passed to both. Data at these addresses (e.g. 0x0076D390 "hkaBoneAttachment",
// member-descriptor array of 0x18-byte entries) suggests Havok class reflection (TENTATIVE; names not used).
// Matches only with pre-3.0.1b87 compilers (3.0-011126, 3.0.1-020123, 3.0.3-020716, 3.0b22/38/50/52), not b210.
// SYMBOL: *
#include "common.h"
extern "C" char D_@A0@[];
extern "C" void func_@A1@(void*);
extern u8 D_@A3@[];
struct UnkRec4 {
    const char* a; void* b; void* c; void* d;
    UnkRec4(const char* a_, void* b_, void* c_, void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_@A2@(D_@A0@, 0, (void*)func_@A1@, 0);
CC_00553B30 D_@A4@(D_@A0@, 0, @N0@, 0, 0, 0, 0, D_@A3@, @N1@, 0, 0, 0);
