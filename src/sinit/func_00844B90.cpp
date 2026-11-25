// Static initialiser 0x00844B90 (280 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00775400[];
extern "C" char D_00775430[];
extern "C" char D_008232B0[];
extern "C" char D_00823380[];
extern "C" char D_00823460[];
extern "C" char D_008237C0[];
extern "C" void func_005C2390(void*);
extern "C" void func_005C23A0(void*);
extern "C" void func_005C23D0(void*);
extern "C" void* func_005C2400();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_008232A0(D_00775400, 0, (void*)func_005C2390, 0);
CC_00553B30 D_00823340(D_00775400, 0, 0x50, 0, 0, 0, 0, D_008232B0, 0x6, 0, 0, 0);
UnkRec4 D_00823370(D_00775430, (void*)func_005C23A0, (void*)func_005C23D0, func_005C2400());
CC_00553B30 D_008234A0(D_00775430, D_008237C0, 0x40, 0, 0, 0, 0, D_00823380, 0x9, D_00823460, 0, 0);
