// Static initialiser 0x0083E920 (164 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0076CCC8;
extern "C" char D_0076CCD0[];
extern "C" char D_0076CCE0[];
extern "C" char D_0076CD00[];
extern "C" char D_0076CD10[];
extern "C" char D_00818900[];
extern "C" char D_00818B60[];
extern "C" void func_00540CB0(void*);
extern "C" void func_00540CC0(void*);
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
UnkRec4 D_00818920(D_0076CD10, (void*)func_00540CB0, (void*)func_00540CC0, 0);
UnkMember6 D_00818930[3] = {
    { D_0076CCD0, D_00818B60, 0, 0x1914, 0x0, 0 },
    { D_0076CCE0, 0, 0, 0x51A, 0x40000, 0 },
    { D_0076CD00, 0, D_0076CCC8, 0x318, 0xC0000, 0 },
};
CC_00553B30 D_00818980(D_0076CD10, 0, 0x10, 0, 0, D_00818900, 0x1, D_00818930, 0x3, 0, 0, 0);
