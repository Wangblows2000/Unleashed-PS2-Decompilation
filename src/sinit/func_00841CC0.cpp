// Static initialiser 0x00841CC0 (388 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_007725F0[];
extern "C" char D_00772620[];
extern "C" char D_00772650[];
extern "C" char D_0081EF00[];
extern "C" char D_0081EF90[];
extern "C" char D_0081F030[];
extern "C" char D_0081F310[];
extern "C" void func_0059DC70(void*);
extern "C" void func_0059DC80(void*);
extern "C" void func_0059DC90(void*);
extern "C" void func_0059DD10(void*);
extern "C" void* func_0059DD40();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_0081EEF0(D_007725F0, 0, (void*)func_0059DC70, 0);
CC_00553B30 D_0081EF50(D_007725F0, 0, 0xC, 0, 0, 0, 0, D_0081EF00, 0x3, 0, 0, 0);
UnkRec4 D_0081EF80(D_00772620, 0, (void*)func_0059DC80, 0);
CC_00553B30 D_0081EFF0(D_00772620, 0, 0x10, 0, 0, 0, 0, D_0081EF90, 0x4, 0, 0, 0);
UnkRec4 D_0081F020(D_00772650, (void*)func_0059DC90, (void*)func_0059DD10, func_0059DD40());
CC_00553B30 D_0081F090(D_00772650, D_0081F310, 0x100, 0, 0, 0, 0, D_0081F030, 0x4, 0, 0, 0);
