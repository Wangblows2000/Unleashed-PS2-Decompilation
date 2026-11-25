// Family template: static initialiser (MW library code in the Havok range) defining
//   - D_@A2@: 4-word record built by an inline constructor {name, function @A1@, function @A5@, result of
//     func_@A6@()} (the call is made first), and
//   - D_@A4@: object built by the out-of-line 13-argument constructor at 0x00553B30
//     (name, D_@A7@, size @N0@, 0, 0, 0, 0, array D_@A3@, count @N1@, 0, 0, 0); no destructor registered.
// Matches only with pre-3.0.1b87 compilers (see w5_sinit_rec4_cc553b30_136.cpp).
// SYMBOL: *
#include "common.h"
extern "C" char D_@A0@[];
extern "C" void func_@A1@(void*);
extern "C" void func_@A5@(void*);
extern "C" void* func_@A6@();
extern u8 D_@A3@[];
extern u8 D_@A7@[];
struct UnkRec4 {
    const char* a; void* b; void* c; void* d;
    UnkRec4(const char* a_, void* b_, void* c_, void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_@A2@(D_@A0@, (void*)func_@A1@, (void*)func_@A5@, func_@A6@());
CC_00553B30 D_@A4@(D_@A0@, D_@A7@, @N0@, 0, 0, 0, 0, D_@A3@, @N1@, 0, 0, 0);
