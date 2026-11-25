// Static initialiser 0x00842C80 (156 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00773860;
extern "C" char D_00773868[];
extern "C" char D_00773878[];
extern "C" char D_00773888[];
extern "C" char D_00773898[];
extern "C" char D_00820BC0[];
extern "C" void func_005BAE40(void*);
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
struct UnkMember6 { const void* a; const void* b; const void* c; u32 d; u32 e; const void* f; };
UnkRec4 D_00820BE0(D_00773898, 0, (void*)func_005BAE40, 0);
UnkMember6 D_00820BF0[3] = {
    { D_00773868, 0, D_00773860, 0x318, 0x0, 0 },
    { D_00773878, 0, 0, 0xB, 0x40000, 0 },
    { D_00773888, 0, 0, 0xB, 0x80000, 0 },
};
CC_00553B30 D_00820C40(D_00773898, 0, 0xC, 0, 0, D_00820BC0, 0x1, D_00820BF0, 0x3, 0, 0, 0);
