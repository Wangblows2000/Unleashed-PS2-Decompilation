// Static initialiser 0x00840470 (260 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_0076FAB0[];
extern "C" char D_0076FAD0[];
extern "C" char D_0081BB80[];
extern "C" char D_0081BBD0[];
extern "C" char D_0081BC00[];
extern "C" char D_0081BD00[];
extern "C" void func_0055A350(void*);
extern "C" void func_0055A360(void*);
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_0081BBF0(D_0076FAB0, 0, (void*)func_0055A350, 0);
CC_00553B30 D_0081BCC0(D_0076FAB0, 0, 0x28, 0, 0, 0, 0, D_0081BC00, 0x8, 0, 0, 0);
UnkRec4 D_0081BCF0(D_0076FAD0, 0, (void*)func_0055A360, 0);
CC_00553B30 D_0081BD90(D_0076FAD0, D_0081BB80, 0x4C, 0, 0, D_0081BBD0, 0x1, D_0081BD00, 0x6, 0, 0, 0);
