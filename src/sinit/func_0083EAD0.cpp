// Static initialiser 0x0083EAD0 (120 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0076CE38;
extern "C" char D_0076CE40[];
extern "C" char D_0076CE48[];
extern "C" char D_0076CE58[];
extern "C" char D_0076CE70[];
extern "C" char D_0076CE80[];
extern "C" char D_0076CEA0[];
extern "C" char D_00818A60[];
extern "C" char D_00818AC0[];
extern "C" char D_00819070[];
extern "C" char D_00819C30[];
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
UnkMember6 D_00818AE0[5] = {
    { D_0076CE40, 0, D_0076CE38, 0x718, 0x80000, 0 },
    { D_0076CE48, 0, 0, 0xB, 0xC0000, 0 },
    { D_0076CE58, 0, 0, 0x7, 0x100000, 0 },
    { D_0076CE70, D_00819070, 0, 0x1914, 0x140000, 0 },
    { D_0076CE80, D_00818A60, 0, 0x141A, 0x180000, 0 },
};
CC_00553B30 D_00818B60(D_0076CEA0, D_00819C30, 0x20, 0, 0, D_00818AC0, 0x1, D_00818AE0, 0x5, 0, 0, 0);
