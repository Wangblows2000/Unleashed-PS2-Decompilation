// Static initialiser 0x008456E0 (280 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00775DA0[];
extern "C" char D_00775DC0[];
extern "C" char D_008242A0[];
extern "C" char D_00824310[];
extern "C" char D_008244C0[];
extern "C" void func_005C72F0(void*);
extern "C" void func_005C7300(void*);
extern "C" void func_005C7310(void*);
extern "C" void func_005C7360(void*);
extern "C" void* hkpPulleyConstraintData_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00824290(D_00775DA0, (void*)func_005C72F0, (void*)func_005C7300, 0);
CC_00553B30 D_008242D0(D_00775DA0, 0, 0x70, 0, 0, 0, 0, D_008242A0, 0x2, 0, 0, 0);
UnkRec4 D_00824300(D_00775DC0, (void*)func_005C7310, (void*)func_005C7360, hkpPulleyConstraintData_Destruct());
CC_00553B30 D_00824330(D_00775DC0, D_008244C0, 0x80, 0, 0, 0, 0, D_00824310, 0x1, 0, 0, 0);
