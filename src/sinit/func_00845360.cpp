// Static initialiser 0x00845360 (176 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00775A70;
extern const void* const D_00775CE8;
extern "C" char D_00775A78[];
extern "C" char D_00775A88[];
extern "C" char D_00775A98[];
extern "C" char D_00775AA8[];
extern "C" char D_00775AB8[];
extern "C" char D_00775AD0[];
extern "C" char D_00823E50[];
extern "C" char D_00824230[];
extern "C" void func_005C6A00(void*);
extern "C" void func_005C6A50(void*);
extern "C" void* hkpCallbackConstraintMotor_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
struct UnkMember6 { const void* a; const void* b; const void* c; u32 d; u32 e; const void* f; };
UnkRec4 D_00823E70(D_00775AD0, (void*)func_005C6A00, (void*)func_005C6A50, hkpCallbackConstraintMotor_Destruct());
UnkMember6 D_00823E80[5] = {
    { D_00775A78, 0, 0, 0x14, 0x140400, 0 },
    { D_00775A88, 0, D_00775A70, 0x818, 0x180000, 0 },
    { D_00775A98, 0, 0, 0x1E, 0x1C0000, 0 },
    { D_00775AA8, 0, 0, 0x1E, 0x200000, 0 },
    { D_00775AB8, 0, 0, 0x1E, 0x240000, 0 },
};
CC_00553B30 D_00823F00(D_00775AD0, D_00824230, 0x28, 0, 0, D_00823E50, 0x1, D_00823E80, 0x5, 0, 0, 0);
