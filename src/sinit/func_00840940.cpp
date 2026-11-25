// Static initialiser 0x00840940 (120 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00770C28;
extern "C" char D_00770C30[];
extern "C" char D_00770C38[];
extern "C" char D_00770C40[];
extern "C" char D_00819C30[];
extern "C" char D_0081CEE0[];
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
UnkMember6 D_0081CF00[2] = {
    { D_00770C30, 0, D_00770C28, 0x818, 0x200100, 0 },
    { D_00770C38, 0, 0, 0x30008, 0x240000, 0 },
};
CC_00553B30 D_0081CF30(D_00770C40, D_00819C30, 0x30, 0, 0x4, D_0081CEE0, 0x1, D_0081CF00, 0x2, 0, 0, 0);
