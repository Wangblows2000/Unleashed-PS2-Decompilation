// Static initialiser 0x00848890 (156 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0077AB68;
extern "C" char D_0077AB70[];
extern "C" char D_0077AB78[];
extern "C" char D_0077AB88[];
extern "C" char D_0077AB98[];
extern "C" char D_0077ABA0[];
extern "C" char D_0077ABA8[];
extern "C" char D_00829700[];
extern "C" void func_0064D200(void*);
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
UnkRec4 D_00829720(D_0077ABA8, 0, (void*)func_0064D200, 0);
UnkMember6 D_00829730[5] = {
    { D_0077AB70, 0, D_0077AB68, 0x318, 0x0, 0 },
    { D_0077AB78, 0, 0, 0xC, 0x100000, 0 },
    { D_0077AB88, 0, 0, 0xC, 0x200000, 0 },
    { D_0077AB98, 0, 0, 0x8, 0x300000, 0 },
    { D_0077ABA0, 0, 0, 0xB, 0x340000, 0 },
};
CC_00553B30 D_008297B0(D_0077ABA8, 0, 0x40, 0, 0, D_00829700, 0x1, D_00829730, 0x5, 0, 0, 0);
