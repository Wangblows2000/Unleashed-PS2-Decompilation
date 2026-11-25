// Static initialiser 0x0083FAD0 (180 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0076DE28;
extern const void* const D_0076DF00;
extern const void* const D_0076E638;
extern const void* const D_0076E640;
extern "C" char D_0076E648[];
extern "C" char D_0076E650[];
extern "C" char D_0076E658[];
extern "C" char D_0076E660[];
extern "C" char D_0076E668[];
extern "C" char D_0076E670[];
extern "C" char D_0076E680[];
extern "C" char D_0076E688[];
extern "C" char D_0076E690[];
extern "C" char D_0076E6A0[];
extern "C" char D_00819FD0[];
extern "C" char D_0081A110[];
extern "C" char D_0081A340[];
extern "C" char D_0081AED0[];
extern "C" void func_00554650(void*);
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
UnkRec4 D_0081A380(D_0076E6A0, 0, (void*)func_00554650, 0);
UnkMember6 D_0081A390[9] = {
    { D_0076E648, 0, 0, 0x1D, 0x0, 0 },
    { D_0076E650, D_00819FD0, 0, 0x1914, 0x40000, 0 },
    { D_0076E658, D_0081A110, 0, 0x1914, 0x80000, 0 },
    { D_0076E660, 0, D_0076E638, 0x418, 0xC0000, 0 },
    { D_0076E668, 0, D_0076E638, 0x418, 0xD0000, 0 },
    { D_0076E670, 0, 0, 0x5, 0xE0000, 0 },
    { D_0076E680, 0, D_0076E640, 0x61F, 0x100000, 0 },
    { D_0076E688, 0, 0, 0x6, 0x120000, 0 },
    { D_0076E690, D_0081AED0, 0, 0x1914, 0x140000, 0 },
};
CC_00553B30 D_0081A470(D_0076E6A0, 0, 0x18, 0, 0, D_0081A340, 0x3, D_0081A390, 0x9, 0, 0, 0);
