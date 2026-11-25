// Static initialiser 0x00841760 (180 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00773580;
extern "C" char D_00771EF0[];
extern "C" char D_00771F00[];
extern "C" char D_00771F10[];
extern "C" char D_00771F28[];
extern "C" char D_00771F38[];
extern "C" char D_00771F48[];
extern "C" char D_00771F60[];
extern "C" char D_00771F78[];
extern "C" char D_00771F90[];
extern "C" char D_00771FB0[];
extern "C" char D_0081E550[];
extern "C" char D_0081E720[];
extern "C" char D_00827310[];
extern "C" void func_00594270(void*);
extern "C" void func_005942A0(void*);
extern "C" void* func_005942D0();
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
UnkRec4 D_0081E630(D_00771FB0, (void*)func_00594270, (void*)func_005942A0, func_005942D0());
UnkMember6 D_0081E640[9] = {
    { D_00771EF0, 0, 0, 0xC, 0x400000, 0 },
    { D_00771F00, 0, 0, 0xC, 0x500000, 0 },
    { D_00771F10, 0, 0, 0xC, 0x600000, 0 },
    { D_00771F28, 0, 0, 0xB, 0x700000, 0 },
    { D_00771F38, 0, D_00773580, 0x418, 0x740000, 0 },
    { D_00771F48, 0, 0, 0x14, 0x780400, 0 },
    { D_00771F60, 0, 0, 0x7, 0x7C0000, 0 },
    { D_00771F78, 0, 0, 0x7, 0x800000, 0 },
    { D_00771F90, D_00827310, 0, 0x1916, 0x840000, 0 },
};
CC_00553B30 D_0081E750(D_00771FB0, D_0081E550, 0x90, 0, 0x1, 0, 0, D_0081E640, 0x9, D_0081E720, 0, 0);
