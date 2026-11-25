// Static initialiser 0x00845120 (260 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00775820[];
extern "C" char D_00775850[];
extern "C" char D_00823AD0[];
extern "C" char D_00823B70[];
extern "C" void func_005C5640(void*);
extern "C" void func_005C5650(void*);
extern "C" void func_005C5680(void*);
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00823AC0(D_00775820, 0, (void*)func_005C5640, 0);
CC_00553B30 D_00823B30(D_00775820, 0, 0x10, 0, 0, 0, 0, D_00823AD0, 0x4, 0, 0, 0);
UnkRec4 D_00823B60(D_00775850, (void*)func_005C5650, (void*)func_005C5680, 0);
CC_00553B30 D_00823BF0(D_00775850, 0, 0x40, 0, 0, 0, 0, D_00823B70, 0x5, 0, 0, 0);
