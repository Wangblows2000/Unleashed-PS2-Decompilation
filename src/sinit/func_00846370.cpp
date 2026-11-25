// Static initialiser 0x00846370 (120 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00776DA8;
extern "C" char D_00776DB0[];
extern "C" char D_00776DC0[];
extern "C" char D_00776DE0[];
extern "C" char D_00776E00[];
extern "C" char D_00776E10[];
extern "C" char D_00776E28[];
extern "C" char D_00776E40[];
extern "C" char D_00776E50[];
extern "C" char D_00776E70[];
extern "C" char D_00776E90[];
extern "C" char D_00776EA0[];
extern "C" char D_00776EB8[];
extern "C" char D_00819C30[];
extern "C" char D_0081B6E0[];
extern "C" char D_008251F0[];
extern "C" char D_008253A0[];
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
UnkMember6 D_008253C0[11] = {
    { D_00776DB0, 0, D_00776DA8, 0x418, 0x80000, 0 },
    { D_00776DC0, 0, 0, 0x4, 0x90000, 0 },
    { D_00776DE0, 0, 0, 0x20006, 0xA0000, 0 },
    { D_00776E00, D_0081B6E0, 0, 0x19, 0x100000, 0 },
    { D_00776E10, 0, 0, 0xC, 0xC00000, 0 },
    { D_00776E28, 0, 0, 0xC, 0xD00000, 0 },
    { D_00776E40, 0, 0, 0xC, 0xE00000, 0 },
    { D_00776E50, 0, 0, 0x2000C, 0xF00000, 0 },
    { D_00776E70, 0, 0, 0x20008, 0x1100000, 0 },
    { D_00776E90, D_008251F0, 0, 0x1914, 0x1180000, 0 },
    { D_00776EA0, 0, 0, 0x6, 0x11C0000, 0 },
};
CC_00553B30 D_008254D0(D_00776EB8, D_00819C30, 0x120, 0, 0, D_008253A0, 0x1, D_008253C0, 0xB, 0, 0, 0);
