// Static initialiser 0x00847D10 (384 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_0077A6B0[];
extern "C" char D_0077A6D0[];
extern "C" char D_0077A6F0[];
extern "C" char D_00828C80[];
extern "C" char D_00828D10[];
extern "C" char D_00828D80[];
extern "C" void func_0064C1B0(void*);
extern "C" void func_0064C1C0(void*);
extern "C" void func_0064C1D0(void*);
extern "C" void func_0064C230(void*);
extern "C" void func_0064C240(void*);
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00828C70(D_0077A6B0, 0, (void*)func_0064C1B0, 0);
CC_00553B30 D_00828CD0(D_0077A6B0, 0, 0x50, 0, 0, 0, 0, D_00828C80, 0x3, 0, 0, 0);
UnkRec4 D_00828D00(D_0077A6D0, (void*)func_0064C1C0, (void*)func_0064C1D0, 0);
CC_00553B30 D_00828D40(D_0077A6D0, 0, 0x10, 0, 0, 0, 0, D_00828D10, 0x2, 0, 0, 0);
UnkRec4 D_00828D70(D_0077A6F0, (void*)func_0064C230, (void*)func_0064C240, 0);
CC_00553B30 D_00828DB0(D_0077A6F0, 0, 0x18, 0, 0, 0, 0, D_00828D80, 0x2, 0, 0, 0);
