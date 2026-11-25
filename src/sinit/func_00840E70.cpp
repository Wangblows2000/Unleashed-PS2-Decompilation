// Static initialiser 0x00840E70 (272 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00771540[];
extern "C" char D_00771558[];
extern "C" char D_0081D8A0[];
extern "C" char D_0081D940[];
extern "C" char D_0081E370[];
extern "C" void func_0058D5F0(void*);
extern "C" void func_0058D600(void*);
extern "C" void func_0058D630(void*);
extern "C" void* func_0058D660();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_0081D890(D_00771540, 0, (void*)func_0058D5F0, 0);
CC_00553B30 D_0081D900(D_00771540, 0, 0x10, 0, 0, 0, 0, D_0081D8A0, 0x4, 0, 0, 0);
UnkRec4 D_0081D930(D_00771558, (void*)func_0058D600, (void*)func_0058D630, func_0058D660());
CC_00553B30 D_0081D9A0(D_00771558, D_0081E370, 0x70, 0, 0, 0, 0, D_0081D940, 0x4, 0, 0, 0);
