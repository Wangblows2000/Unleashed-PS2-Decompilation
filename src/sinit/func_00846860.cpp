// Static initialiser 0x00846860 (164 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_007777C0[];
extern "C" char D_00819C30[];
extern "C" char D_00825C40[];
extern "C" char D_00825CF0[];
extern "C" void func_005EC100(void*);
extern "C" void func_005EC140(void*);
extern "C" void* hkpPhysicsSystem_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00825C30(D_007777C0, (void*)func_005EC100, (void*)func_005EC140, hkpPhysicsSystem_Destruct());
CC_00553B30 D_00825D10(D_007777C0, D_00819C30, 0x44, 0, 0, 0, 0, D_00825C40, 0x7, D_00825CF0, 0, 0);
