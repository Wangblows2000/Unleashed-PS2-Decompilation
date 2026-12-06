// Static initialiser 0x00844320 (284 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00774C40[];
extern "C" char D_00774C60[];
extern "C" char D_008226E0[];
extern "C" char D_00822710[];
extern "C" char D_00822800[];
extern "C" char D_008244C0[];
extern "C" void func_005BE870(void*);
extern "C" void func_005BE880(void*);
extern "C" void func_005BE890(void*);
extern "C" void func_005BE8E0(void*);
extern "C" void* hkpPrismaticConstraintData_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00822700(D_00774C40, (void*)func_005BE870, (void*)func_005BE880, 0);
CC_00553B30 D_008227C0(D_00774C40, 0, 0xC0, 0, 0, D_008226E0, 0x1, D_00822710, 0x7, 0, 0, 0);
UnkRec4 D_008227F0(D_00774C60, (void*)func_005BE890, (void*)func_005BE8E0, hkpPrismaticConstraintData_Destruct());
CC_00553B30 D_00822820(D_00774C60, D_008244C0, 0xD0, 0, 0, 0, 0, D_00822800, 0x1, 0, 0, 0);
