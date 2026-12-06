// Static initialiser 0x00845D60 (272 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00776AD0[];
extern "C" char D_00776B00[];
extern "C" char D_00824E80[];
extern "C" char D_00824EF0[];
extern "C" char D_00824F60[];
extern "C" void func_005D1B90(void*);
extern "C" void func_005D1BA0(void*);
extern "C" void func_005D1BF0(void*);
extern "C" void* hkpSpatialRigidBodyDeactivator_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00824EE0(D_00776AD0, 0, (void*)func_005D1B90, 0);
CC_00553B30 D_00824F20(D_00776AD0, 0, 0x20, 0, 0, 0, 0, D_00824EF0, 0x2, 0, 0, 0);
UnkRec4 D_00824F50(D_00776B00, (void*)func_005D1BA0, (void*)func_005D1BF0, hkpSpatialRigidBodyDeactivator_Destruct());
CC_00553B30 D_00825010(D_00776B00, D_00824E80, 0x70, 0, 0, 0, 0, D_00824F60, 0x7, 0, 0, 0);
