// Static initialiser 0x0083F920 (156 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0076DE28;
extern const void* const D_0076DF00;
extern "C" char D_0076DE30[];
extern "C" char D_0076DE38[];
extern "C" char D_0076DE40[];
extern "C" char D_0076DE50[];
extern "C" char D_0076DE70[];
extern "C" char D_0076DE80[];
extern "C" char D_0076DE90[];
extern "C" char D_0076DEA0[];
extern "C" char D_0076DEB0[];
extern "C" char D_0076DEC0[];
extern "C" char D_0076DED8[];
extern "C" char D_00819EA0[];
extern "C" char D_0081A110[];
extern "C" char D_0081A470[];
extern "C" char D_0081AED0[];
extern "C" void func_00553F50(void*);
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
extern CC_00553B30 D_00819FD0;
UnkRec4 D_00819ED0(D_0076DED8, 0, (void*)func_00553F50, 0);
UnkMember6 D_00819EE0[10] = {
    { D_0076DE30, 0, 0, 0x1D, 0x0, 0 },
    { D_0076DE38, &D_00819FD0, 0, 0x1914, 0x40000, 0 },
    { D_0076DE40, 0, 0, 0x7, 0x80000, 0 },
    { D_0076DE50, 0, 0, 0x7, 0xC0000, 0 },
    { D_0076DE70, D_0081A110, 0, 0x191A, 0x100000, 0 },
    { D_0076DE80, D_0081A470, 0, 0x191A, 0x180000, 0 },
    { D_0076DE90, 0, 0, 0x14, 0x200400, 0 },
    { D_0076DEA0, D_0081AED0, 0, 0x1914, 0x240400, 0 },
    { D_0076DEB0, 0, D_0076DE28, 0x81F, 0x280000, 0 },
    { D_0076DEC0, 0, 0, 0x7, 0x2C0000, 0 },
};
CC_00553B30 D_00819FD0(D_0076DED8, 0, 0x30, 0, 0, D_00819EA0, 0x2, D_00819EE0, 0xA, 0, 0, 0);
