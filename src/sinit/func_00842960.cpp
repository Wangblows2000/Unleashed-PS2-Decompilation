// Static initialiser 0x00842960 (220 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00773030[];
extern "C" char D_00773050[];
extern "C" char D_0081FDB0[];
extern "C" void func_005A8B30(void*);
extern "C" void func_005A8B60(void*);
extern "C" void* hkpSingleShapeContainer_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
CC_00553B30 D_0081FD70(D_00773030, 0, 0x4, 0, 0x1, 0, 0, 0, 0, 0, 0, 0);
UnkRec4 D_0081FDA0(D_00773050, (void*)func_005A8B30, (void*)func_005A8B60, hkpSingleShapeContainer_Destruct());
CC_00553B30 D_0081FDD0(D_00773050, &D_0081FD70, 0x8, 0, 0, 0, 0, D_0081FDB0, 0x1, 0, 0, 0);
