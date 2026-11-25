// Static initialiser 0x00844150 (176 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00774A70;
extern "C" char D_00774A78[];
extern "C" char D_00774A80[];
extern "C" char D_00774A90[];
extern "C" char D_00774AB0[];
extern "C" char D_00774AD0[];
extern "C" char D_00774AE0[];
extern "C" char D_00820F90[];
extern "C" char D_00822430[];
extern "C" char D_008224C0[];
extern "C" char D_008244C0[];
extern "C" void func_005BE130(void*);
extern "C" void func_005BE1A0(void*);
extern "C" void* func_005BE1D0();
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
UnkRec4 D_008224E0(D_00774AE0, (void*)func_005BE130, (void*)func_005BE1A0, func_005BE1D0());
UnkMember6 D_008224F0[5] = {
    { D_00774A78, D_00820F90, 0, 0x19, 0xC0000, 0 },
    { D_00774A80, D_00822430, 0, 0x1914, 0x180000, 0 },
    { D_00774A90, 0, 0, 0xB, 0x1C0000, 0 },
    { D_00774AB0, 0, D_00774A70, 0x318, 0x200000, 0 },
    { D_00774AD0, 0, 0, 0x20012, 0x300000, 0 },
};
CC_00553B30 D_00822570(D_00774AE0, D_008244C0, 0xB0, 0, 0, D_008224C0, 0x1, D_008224F0, 0x5, 0, 0, 0);
