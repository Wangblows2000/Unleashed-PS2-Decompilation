// Static initialiser 0x00846610 (272 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_007770B0[];
extern "C" char D_007770E0[];
extern "C" char D_008256F0[];
extern "C" char D_00825730[];
extern "C" char D_00825790[];
extern "C" void func_005DC070(void*);
extern "C" void func_005DC080(void*);
extern "C" void func_005DC100(void*);
extern "C" void* func_005DC130();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00825720(D_007770B0, 0, (void*)func_005DC070, 0);
CC_00553B30 D_00825750(D_007770B0, 0, 0x4, 0, 0, 0, 0, D_00825730, 0x1, 0, 0, 0);
UnkRec4 D_00825780(D_007770E0, (void*)func_005DC080, (void*)func_005DC100, func_005DC130());
CC_00553B30 D_008257B0(D_007770E0, D_008256F0, 0x160, 0, 0, 0, 0, D_00825790, 0x1, 0, 0, 0);
