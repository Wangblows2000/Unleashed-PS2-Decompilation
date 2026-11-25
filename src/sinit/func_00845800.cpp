// Static initialiser 0x00845800 (100 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_007760E0[];
extern "C" char D_00819C30[];
extern "C" char D_00824480[];
extern "C" char D_008244A0[];
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
CC_00553B30 D_008244C0(D_007760E0, D_00819C30, 0xC, 0, 0, D_00824480, 0x1, D_008244A0, 0x1, 0, 0, 0);
