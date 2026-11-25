// Static initialiser 0x0083FB90 (428 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0076EAB8;
extern "C" char D_0076E708[];
extern "C" char D_0076EAC0[];
extern "C" char D_0076EAC8[];
extern "C" char D_0076EAD0[];
extern "C" char D_0076EAD8[];
extern "C" char D_0076EAE0[];
extern "C" char D_0076EAF0[];
extern "C" char D_0076EAF8[];
extern "C" char D_0076EBD0[];
extern "C" char D_0076EBD8[];
extern "C" char D_0076EBF0[];
extern "C" char D_0076EC00[];
extern "C" char D_0081A4A0[];
extern "C" char D_0081A580[];
extern "C" char D_0081A7E0[];
extern "C" char D_0081A850[];
extern "C" char D_0081A8B0[];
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
extern CC_00553B30 D_0081A550;
extern CC_00553B30 D_0081A8E0;
CC_00553B30 D_0081A550(D_0076EBD0, 0, 0x24, 0, 0, 0, 0, D_0081A4A0, 0x7, 0, 0, 0);
CC_00553B30 D_0081A630(D_0076EBD0, 0, 0x24, 0, 0, 0, 0, D_0081A580, 0x7, 0, 0, 0);
UnkMember6 D_0076EB00[8] = {
    { D_0076E708, 0, 0, 0x1D, 0x0, 0 },
    { D_0076EAC0, &D_0081A550, 0, 0x1914, 0x40000, 0 },
    { D_0076EAC8, &D_0081A8E0, 0, 0x1914, 0x80000, 0 },
    { D_0076EAD0, 0, D_0076EAB8, 0x318, 0xC0000, 0 },
    { D_0076EAD8, 0, D_0076EAB8, 0x318, 0xD0000, 0 },
    { D_0076EAE0, 0, 0, 0x5, 0xE0000, 0 },
    { D_0076EAF0, 0, 0, 0x6, 0x100000, 0 },
    { D_0076EAF8, 0, 0, 0x6, 0x120000, 0 },
};
CC_00553B30 D_0081A820(D_0076EBD8, 0, 0x14, 0, 0, D_0081A7E0, 0x3, D_0076EB00, 0x8, 0, 0, 0);
CC_00553B30 D_0081A880(D_0076EBF0, 0, 0x8, 0, 0, 0, 0, D_0081A850, 0x2, 0, 0, 0);
CC_00553B30 D_0081A8E0(D_0076EC00, 0, 0xC, 0, 0, 0, 0, D_0081A8B0, 0x2, 0, 0, 0);
