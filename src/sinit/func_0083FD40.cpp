// Static initialiser 0x0083FD40 (428 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0076EAB8;
extern const void* const D_0076EFF8;
extern "C" char D_0076EC10[];
extern "C" char D_0076EC80[];
extern "C" char D_0076EC98[];
extern "C" char D_0076F000[];
extern "C" char D_0076F008[];
extern "C" char D_0076F010[];
extern "C" char D_0076F018[];
extern "C" char D_0076F020[];
extern "C" char D_0076F030[];
extern "C" char D_0076F138[];
extern "C" char D_0076F140[];
extern "C" char D_0076F150[];
extern "C" char D_0076F160[];
extern "C" char D_0081A910[];
extern "C" char D_0081AA30[];
extern "C" char D_0081ACD0[];
extern "C" char D_0081AD40[];
extern "C" char D_0081ADA0[];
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
extern CC_00553B30 D_0081AA00;
extern CC_00553B30 D_0081AE00;
CC_00553B30 D_0081AA00(D_0076F138, 0, 0x30, 0, 0, 0, 0, D_0081A910, 0xA, 0, 0, 0);
CC_00553B30 D_0081AB20(D_0076F138, 0, 0x30, 0, 0, 0, 0, D_0081AA30, 0xA, 0, 0, 0);
UnkMember6 D_0076F040[9] = {
    { D_0076EC10, 0, 0, 0x1D, 0x0, 0 },
    { D_0076F000, &D_0081AA00, 0, 0x1914, 0x40000, 0 },
    { D_0076F008, &D_0081AE00, 0, 0x1914, 0x80000, 0 },
    { D_0076F010, 0, D_0076EFF8, 0x318, 0xC0000, 0 },
    { D_0076F018, 0, D_0076EFF8, 0x318, 0xD0000, 0 },
    { D_0076F020, 0, 0, 0x5, 0xE0000, 0 },
    { D_0076EC98, 0, 0, 0x6, 0x100000, 0 },
    { D_0076F030, 0, 0, 0x6, 0x120000, 0 },
    { D_0076EC80, 0, 0, 0x14, 0x140000, 0 },
};
CC_00553B30 D_0081AD10(D_0076F140, 0, 0x18, 0, 0, D_0081ACD0, 0x3, D_0076F040, 0x9, 0, 0, 0);
CC_00553B30 D_0081AD70(D_0076F150, 0, 0x8, 0, 0, 0, 0, D_0081AD40, 0x2, 0, 0, 0);
CC_00553B30 D_0081AE00(D_0076F160, 0, 0x14, 0, 0, 0, 0, D_0081ADA0, 0x4, 0, 0, 0);
