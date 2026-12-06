// Static initialiser 0x00844CB0 (284 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00775500[];
extern "C" char D_00775520[];
extern "C" char D_00823520[];
extern "C" char D_00823550[];
extern "C" char D_008235F0[];
extern "C" char D_008244C0[];
extern "C" void func_005C26D0(void*);
extern "C" void func_005C26E0(void*);
extern "C" void hkpRagdollLimitsData_Destruct(void*);
extern "C" void func_005C2790(void*);
extern "C" void* func_005C27C0();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00823540(D_00775500, (void*)func_005C26D0, (void*)func_005C26E0, 0);
CC_00553B30 D_008235B0(D_00775500, 0, 0xB0, 0, 0, D_00823520, 0x1, D_00823550, 0x4, 0, 0, 0);
UnkRec4 D_008235E0(D_00775520, (void*)hkpRagdollLimitsData_Destruct, (void*)func_005C2790, func_005C27C0());
CC_00553B30 D_00823610(D_00775520, D_008244C0, 0xC0, 0, 0, 0, 0, D_008235F0, 0x1, 0, 0, 0);
