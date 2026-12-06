// Static initialiser 0x00842550 (272 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00772DE0[];
extern "C" char D_00772E00[];
extern "C" char D_0081F9C0[];
extern "C" char D_0081FA30[];
extern "C" char D_0081FD20[];
extern "C" void func_005A70B0(void*);
extern "C" void func_005A70C0(void*);
extern "C" void func_005A7110(void*);
extern "C" void* hkpMultiRayShape_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_0081F9B0(D_00772DE0, 0, (void*)func_005A70B0, 0);
CC_00553B30 D_0081F9F0(D_00772DE0, 0, 0x20, 0, 0, 0, 0, D_0081F9C0, 0x2, 0, 0, 0);
UnkRec4 D_0081FA20(D_00772E00, (void*)func_005A70C0, (void*)func_005A7110, hkpMultiRayShape_Destruct());
CC_00553B30 D_0081FA60(D_00772E00, D_0081FD20, 0x20, 0, 0, 0, 0, D_0081FA30, 0x2, 0, 0, 0);
