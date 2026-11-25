// Static initialiser 0x00848930 (260 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_0077ACC0[];
extern "C" char D_0077ACD8[];
extern "C" char D_00829180[];
extern "C" char D_00829810[];
extern "C" char D_00829840[];
extern "C" char D_008298B0[];
extern "C" void func_0064D210(void*);
extern "C" void func_0064D220(void*);
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00829830(D_0077ACC0, 0, (void*)func_0064D210, 0);
CC_00553B30 D_00829870(D_0077ACC0, 0, 0xC, 0, 0, 0, 0, D_00829840, 0x2, 0, 0, 0);
UnkRec4 D_008298A0(D_0077ACD8, 0, (void*)func_0064D220, 0);
CC_00553B30 D_00829970(D_0077ACD8, D_00829180, 0x70, 0, 0, D_00829810, 0x1, D_008298B0, 0x8, 0, 0, 0);
