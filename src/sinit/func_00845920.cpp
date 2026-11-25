// Static initialiser 0x00845920 (516 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_007767D0[];
extern "C" char D_00776800[];
extern "C" char D_00776820[];
extern "C" char D_00776840[];
extern "C" char D_008248C0[];
extern "C" char D_008248F0[];
extern "C" char D_00824980[];
extern "C" char D_00824A20[];
extern "C" char D_00824A90[];
extern "C" char D_00824C30[];
extern "C" char D_00826C00[];
extern "C" void func_005CFE10(void*);
extern "C" void func_005CFE20(void*);
extern "C" void func_005CFE30(void*);
extern "C" void func_005CFED0(void*);
extern "C" void func_005CFF00(void*);
extern "C" void* func_005CFF30();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_008248E0(D_007767D0, 0, (void*)func_005CFE10, 0);
CC_00553B30 D_00824940(D_007767D0, 0, 0x8, 0, 0, 0, 0, D_008248F0, 0x3, 0, 0, 0);
UnkRec4 D_00824970(D_00776800, 0, (void*)func_005CFE20, 0);
CC_00553B30 D_008249E0(D_00776800, 0, 0x8, 0, 0, 0, 0, D_00824980, 0x4, 0, 0, 0);
UnkRec4 D_00824A10(D_00776820, 0, (void*)func_005CFE30, 0);
CC_00553B30 D_00824A50(D_00776820, 0, 0x10, 0, 0, 0, 0, D_00824A20, 0x2, 0, 0, 0);
UnkRec4 D_00824A80(D_00776840, (void*)func_005CFED0, (void*)func_005CFF00, func_005CFF30());
CC_00553B30 D_00824C80(D_00776840, D_00826C00, 0x200, 0, 0, D_008248C0, 0x1, D_00824A90, 0x11, D_00824C30, 0, 0);
