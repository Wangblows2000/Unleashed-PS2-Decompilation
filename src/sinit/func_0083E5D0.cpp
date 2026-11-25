// Static initialiser 0x0083E5D0 (280 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_0076C8C0[];
extern "C" char D_0076C900[];
extern "C" char D_008182F0[];
extern "C" char D_008183C0[];
extern "C" char D_00818B60[];
extern "C" void func_0053E5F0(void*);
extern "C" void func_0053E600(void*);
extern "C" void func_0053E610(void*);
extern "C" void func_0053E690(void*);
extern "C" void* func_0053E6C0();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_008182E0(D_0076C8C0, (void*)func_0053E5F0, (void*)func_0053E600, 0);
CC_00553B30 D_00818380(D_0076C8C0, 0, 0x14, 0, 0, 0, 0, D_008182F0, 0x6, 0, 0, 0);
UnkRec4 D_008183B0(D_0076C900, (void*)func_0053E610, (void*)func_0053E690, func_0053E6C0());
CC_00553B30 D_008184E0(D_0076C900, D_00818B60, 0x64, 0, 0, 0, 0, D_008183C0, 0xC, 0, 0, 0);
