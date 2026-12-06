// Static initialiser 0x00844560 (280 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00774E20[];
extern "C" char D_00774E50[];
extern "C" char D_00822A90[];
extern "C" char D_00822B00[];
extern "C" char D_008244C0[];
extern "C" void func_005BF1D0(void*);
extern "C" void func_005BF1E0(void*);
extern "C" void func_005BF1F0(void*);
extern "C" void func_005BF240(void*);
extern "C" void* hkpStiffSpringConstraintData_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00822A80(D_00774E20, (void*)func_005BF1D0, (void*)func_005BF1E0, 0);
CC_00553B30 D_00822AC0(D_00774E20, 0, 0x40, 0, 0, 0, 0, D_00822A90, 0x2, 0, 0, 0);
UnkRec4 D_00822AF0(D_00774E50, (void*)func_005BF1F0, (void*)func_005BF240, hkpStiffSpringConstraintData_Destruct());
CC_00553B30 D_00822B20(D_00774E50, D_008244C0, 0x50, 0, 0, 0, 0, D_00822B00, 0x1, 0, 0, 0);
