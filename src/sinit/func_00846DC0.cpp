// Static initialiser 0x00846DC0 (388 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00779550[];
extern "C" char D_00779570[];
extern "C" char D_00779588[];
extern "C" char D_00819C30[];
extern "C" char D_008272E0[];
extern "C" char D_00827350[];
extern "C" char D_008273B0[];
extern "C" void func_0062DAA0(void*);
extern "C" void func_0062DAB0(void*);
extern "C" void func_0062DAC0(void*);
extern "C" void func_0062DB00(void*);
extern "C" void* hkpMoppCode_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_008272D0(D_00779550, 0, (void*)func_0062DAA0, 0);
CC_00553B30 D_00827310(D_00779550, 0, 0x8, 0, 0, 0, 0, D_008272E0, 0x2, 0, 0, 0);
UnkRec4 D_00827340(D_00779570, 0, (void*)func_0062DAB0, 0);
CC_00553B30 D_00827370(D_00779570, 0, 0x10, 0, 0, 0, 0, D_00827350, 0x1, 0, 0, 0);
UnkRec4 D_008273A0(D_00779588, (void*)func_0062DAC0, (void*)func_0062DB00, hkpMoppCode_Destruct());
CC_00553B30 D_008273E0(D_00779588, D_00819C30, 0x30, 0, 0, 0, 0, D_008273B0, 0x2, 0, 0, 0);
