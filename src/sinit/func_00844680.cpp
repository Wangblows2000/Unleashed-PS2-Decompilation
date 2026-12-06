// Static initialiser 0x00844680 (284 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00774F70[];
extern "C" char D_00774F90[];
extern "C" char D_00822BA0[];
extern "C" char D_00822BD0[];
extern "C" char D_00822CC0[];
extern "C" char D_008244C0[];
extern "C" void func_005BF5F0(void*);
extern "C" void func_005BF600(void*);
extern "C" void func_005BF610(void*);
extern "C" void func_005BF660(void*);
extern "C" void* hkpWheelConstraintData_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00822BC0(D_00774F70, (void*)func_005BF5F0, (void*)func_005BF600, 0);
CC_00553B30 D_00822C80(D_00774F70, 0, 0x130, 0, 0, D_00822BA0, 0x1, D_00822BD0, 0x7, 0, 0, 0);
UnkRec4 D_00822CB0(D_00774F90, (void*)func_005BF610, (void*)func_005BF660, hkpWheelConstraintData_Destruct());
CC_00553B30 D_00822D10(D_00774F90, D_008244C0, 0x160, 0, 0, 0, 0, D_00822CC0, 0x3, 0, 0, 0);
