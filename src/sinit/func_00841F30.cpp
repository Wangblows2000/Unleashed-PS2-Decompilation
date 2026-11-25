// Static initialiser 0x00841F30 (180 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00773580;
extern "C" char D_00772738[];
extern "C" char D_00772748[];
extern "C" char D_00772758[];
extern "C" char D_00772768[];
extern "C" char D_00772770[];
extern "C" char D_00772778[];
extern "C" char D_00772780[];
extern "C" char D_00772790[];
extern "C" char D_0081F260[];
extern "C" char D_0081F310[];
extern "C" void func_0059FD50(void*);
extern "C" void func_0059FDD0(void*);
extern "C" void* func_0059FE00();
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
UnkRec4 D_0081F1A0(D_00772790, (void*)func_0059FD50, (void*)func_0059FDD0, func_0059FE00());
UnkMember6 D_0081F1B0[7] = {
    { D_00772738, 0, 0, 0x6, 0x140000, 0 },
    { D_00772748, 0, D_00773580, 0x418, 0x160000, 0 },
    { D_00772758, 0, 0, 0x4, 0x170000, 0 },
    { D_00772768, 0, 0, 0xC, 0x200000, 0 },
    { D_00772770, 0, 0, 0xC, 0x300000, 0 },
    { D_00772778, 0, 0, 0xC, 0x400000, 0 },
    { D_00772780, 0, 0, 0xC, 0x500000, 0 },
};
CC_00553B30 D_0081F280(D_00772790, D_0081F310, 0x60, 0, 0, 0, 0, D_0081F1B0, 0x7, D_0081F260, 0, 0);
