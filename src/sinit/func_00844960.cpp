// Static initialiser 0x00844960 (272 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_007751F0[];
extern "C" char D_00775220[];
extern "C" char D_00822FE0[];
extern "C" char D_00823050[];
extern "C" char D_008237C0[];
extern "C" void func_005C0950(void*);
extern "C" void func_005C0960(void*);
extern "C" void func_005C0990(void*);
extern "C" void* func_005C09C0();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00822FD0(D_007751F0, 0, (void*)func_005C0950, 0);
CC_00553B30 D_00823010(D_007751F0, 0, 0x20, 0, 0, 0, 0, D_00822FE0, 0x2, 0, 0, 0);
UnkRec4 D_00823040(D_00775220, (void*)func_005C0960, (void*)func_005C0990, func_005C09C0());
CC_00553B30 D_008230E0(D_00775220, D_008237C0, 0x34, 0, 0, 0, 0, D_00823050, 0x6, 0, 0, 0);
