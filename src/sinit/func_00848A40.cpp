// Static initialiser 0x00848A40 (156 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0077AD98;
extern "C" char D_0077ADA0[];
extern "C" char D_0077ADA8[];
extern "C" char D_0077ADB0[];
extern "C" char D_0077ADC0[];
extern "C" char D_008299D0[];
extern "C" void func_0064D230(void*);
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
UnkRec4 D_008299F0(D_0077ADC0, 0, (void*)func_0064D230, 0);
UnkMember6 D_00829A00[3] = {
    { D_0077ADA0, 0, 0, 0x1D, 0x0, 0 },
    { D_0077ADA8, 0, D_0077AD98, 0x418, 0x40000, 0 },
    { D_0077ADB0, 0, 0, 0x41A, 0x80000, 0 },
};
CC_00553B30 D_00829A50(D_0077ADC0, 0, 0x10, 0, 0, D_008299D0, 0x1, D_00829A00, 0x3, 0, 0, 0);
