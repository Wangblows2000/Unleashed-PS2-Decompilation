// Static initialiser 0x0083E790 (396 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_0076CC20[];
extern "C" char D_0076CC50[];
extern "C" char D_0076CC80[];
extern "C" char D_008185E0[];
extern "C" char D_00818700[];
extern "C" char D_008187D0[];
extern "C" char D_00818B60[];
extern "C" void func_00540B40(void*);
extern "C" void func_00540B50(void*);
extern "C" void func_00540B60(void*);
extern "C" void func_00540B70(void*);
extern "C" void func_00540BF0(void*);
extern "C" void* func_00540C20();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_008185D0(D_0076CC20, 0, (void*)func_00540B40, 0);
CC_00553B30 D_008186C0(D_0076CC20, 0, 0x20, 0, 0, 0, 0, D_008185E0, 0x9, 0, 0, 0);
UnkRec4 D_008186F0(D_0076CC50, (void*)func_00540B50, (void*)func_00540B60, 0);
CC_00553B30 D_00818790(D_0076CC50, 0, 0x14, 0, 0, 0, 0, D_00818700, 0x6, 0, 0, 0);
UnkRec4 D_008187C0(D_0076CC80, (void*)func_00540B70, (void*)func_00540BF0, func_00540C20());
CC_00553B30 D_008188C0(D_0076CC80, D_00818B60, 0x5C, 0, 0, 0, 0, D_008187D0, 0xA, 0, 0, 0);
