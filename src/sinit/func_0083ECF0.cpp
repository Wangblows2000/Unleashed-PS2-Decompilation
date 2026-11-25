// Static initialiser 0x0083ECF0 (376 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_0076D0E0[];
extern "C" char D_0076D110[];
extern "C" char D_0076D140[];
extern "C" char D_00818D60[];
extern "C" char D_00818DF0[];
extern "C" char D_00818EC0[];
extern "C" void func_00541920(void*);
extern "C" void func_00541930(void*);
extern "C" void func_00541940(void*);
extern "C" void func_00541950(void*);
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00818D50(D_0076D0E0, 0, (void*)func_00541920, 0);
CC_00553B30 D_00818DB0(D_0076D0E0, 0, 0x40, 0, 0, 0, 0, D_00818D60, 0x3, 0, 0, 0);
UnkRec4 D_00818DE0(D_0076D110, 0, (void*)func_00541930, 0);
CC_00553B30 D_00818E80(D_0076D110, 0, 0x70, 0, 0, 0, 0, D_00818DF0, 0x6, 0, 0, 0);
UnkRec4 D_00818EB0(D_0076D140, (void*)func_00541940, (void*)func_00541950, 0);
CC_00553B30 D_00818F50(D_0076D140, 0, 0x30, 0, 0, 0, 0, D_00818EC0, 0x6, 0, 0, 0);
