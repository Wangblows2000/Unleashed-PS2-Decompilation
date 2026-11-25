// Static initialiser 0x00841B00 (272 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00772300[];
extern "C" char D_00772330[];
extern "C" char D_0081EBC0[];
extern "C" char D_0081EC50[];
extern "C" char D_0081F310[];
extern "C" void func_0059A600(void*);
extern "C" void func_0059A610(void*);
extern "C" void func_0059A690(void*);
extern "C" void* func_0059A6C0();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_0081EBB0(D_00772300, 0, (void*)func_0059A600, 0);
CC_00553B30 D_0081EC10(D_00772300, 0, 0x30, 0, 0, 0, 0, D_0081EBC0, 0x3, 0, 0, 0);
UnkRec4 D_0081EC40(D_00772330, (void*)func_0059A610, (void*)func_0059A690, func_0059A6C0());
CC_00553B30 D_0081ECD0(D_00772330, D_0081F310, 0x60, 0, 0, 0, 0, D_0081EC50, 0x5, 0, 0, 0);
