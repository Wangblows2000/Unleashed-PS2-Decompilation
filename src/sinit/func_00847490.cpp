// Static initialiser 0x00847490 (268 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_0077A020[];
extern "C" char D_0077A050[];
extern "C" char D_0081CF30[];
extern "C" char D_00828310[];
extern "C" char D_00828380[];
extern "C" void func_00649B00(void*);
extern "C" void func_00649B10(void*);
extern "C" void func_00649C10(void*);
extern "C" void* func_00649C40();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00828300(D_0077A020, 0, (void*)func_00649B00, 0);
CC_00553B30 D_00828340(D_0077A020, 0, 0x8, 0, 0, 0, 0, D_00828310, 0x2, 0, 0, 0);
UnkRec4 D_00828370(D_0077A050, (void*)func_00649B10, (void*)func_00649C10, func_00649C40());
CC_00553B30 D_008283A0(D_0077A050, D_0081CF30, 0x40, 0, 0x1, 0, 0, D_00828380, 0x1, 0, 0, 0);
