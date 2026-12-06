// Static initialiser 0x00843CF0 (280 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00774690[];
extern "C" char D_007746C0[];
extern "C" char D_00821F80[];
extern "C" char D_00821FF0[];
extern "C" char D_008244C0[];
extern "C" void func_005BBEA0(void*);
extern "C" void func_005BBEB0(void*);
extern "C" void func_005BBEC0(void*);
extern "C" void func_005BBF10(void*);
extern "C" void* hkpBallAndSocketConstraintData_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00821F70(D_00774690, (void*)func_005BBEA0, (void*)func_005BBEB0, 0);
CC_00553B30 D_00821FB0(D_00774690, 0, 0x40, 0, 0, 0, 0, D_00821F80, 0x2, 0, 0, 0);
UnkRec4 D_00821FE0(D_007746C0, (void*)func_005BBEC0, (void*)func_005BBF10, hkpBallAndSocketConstraintData_Destruct());
CC_00553B30 D_00822010(D_007746C0, D_008244C0, 0x50, 0, 0, 0, 0, D_00821FF0, 0x1, 0, 0, 0);
