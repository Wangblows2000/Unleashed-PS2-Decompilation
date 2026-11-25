// Static initialiser 0x0083F9C0 (272 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0076DF00;
extern "C" char D_0076DF10[];
extern "C" char D_0076DF18[];
extern "C" char D_0076DF20[];
extern "C" char D_0076DF30[];
extern "C" char D_0076DF40[];
extern "C" char D_0076DF50[];
extern "C" char D_0081A010[];
extern "C" char D_0081A040[];
extern "C" char D_0081AED0[];
extern "C" void func_005541A0(void*);
extern "C" void func_005541B0(void*);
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
extern CC_00553B30 D_0081A070;
UnkRec4 D_0081A030(D_0076DF40, 0, (void*)func_005541A0, 0);
CC_00553B30 D_0081A070(D_0076DF40, 0, 0x8, 0, 0, 0, 0, D_0081A040, 0x2, 0, 0, 0);
UnkRec4 D_0081A0A0(D_0076DF50, 0, (void*)func_005541B0, 0);
UnkMember6 D_0081A0B0[4] = {
    { D_0076DF10, 0, 0, 0x1D, 0x0, 0 },
    { D_0076DF18, &D_0081A070, 0, 0x191A, 0x40000, 0 },
    { D_0076DF20, D_0081AED0, 0, 0x1914, 0xC0000, 0 },
    { D_0076DF30, 0, D_0076DF00, 0x81F, 0x100000, 0 },
};
CC_00553B30 D_0081A110(D_0076DF50, 0, 0x14, 0, 0, D_0081A010, 0x1, D_0081A0B0, 0x4, 0, 0, 0);
