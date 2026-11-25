// Static initialiser 0x00849230 (156 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0077B238;
extern "C" char D_0077B240[];
extern "C" char D_0077B250[];
extern "C" char D_0077B260[];
extern "C" char D_0077B270[];
extern "C" char D_0077B288[];
extern "C" char D_0077B290[];
extern "C" char D_0082A2A0[];
extern "C" void func_0064D310(void*);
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
UnkRec4 D_0082A2C0(D_0077B290, 0, (void*)func_0064D310, 0);
UnkMember6 D_0082A2D0[5] = {
    { D_0077B240, 0, D_0077B238, 0x318, 0x0, 0 },
    { D_0077B250, 0, 0, 0x61A, 0x40000, 0 },
    { D_0077B260, 0, 0, 0x81A, 0xC0000, 0 },
    { D_0077B270, 0, 0, 0x8, 0x140000, 0 },
    { D_0077B288, 0, 0, 0x8, 0x180000, 0 },
};
CC_00553B30 D_0082A350(D_0077B290, 0, 0x1C, 0, 0, D_0082A2A0, 0x1, D_0082A2D0, 0x5, 0, 0, 0);
