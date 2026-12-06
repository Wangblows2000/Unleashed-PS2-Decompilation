// Static initialiser 0x008447A0 (280 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00774FF0[];
extern "C" char D_00775020[];
extern "C" char D_00822D80[];
extern "C" char D_00822DF0[];
extern "C" char D_008244C0[];
extern "C" void func_005BF890(void*);
extern "C" void func_005BF8A0(void*);
extern "C" void func_005BF8B0(void*);
extern "C" void func_005BF900(void*);
extern "C" void* hkpRotationalConstraintData_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00822D70(D_00774FF0, (void*)func_005BF890, (void*)func_005BF8A0, 0);
CC_00553B30 D_00822DB0(D_00774FF0, 0, 0x80, 0, 0, 0, 0, D_00822D80, 0x2, 0, 0, 0);
UnkRec4 D_00822DE0(D_00775020, (void*)func_005BF8B0, (void*)func_005BF900, hkpRotationalConstraintData_Destruct());
CC_00553B30 D_00822E10(D_00775020, D_008244C0, 0x90, 0, 0, 0, 0, D_00822DF0, 0x1, 0, 0, 0);
