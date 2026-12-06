// Static initialiser 0x008460B0 (268 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00776BD0[];
extern "C" char D_00776BF0[];
extern "C" char D_008254D0[];
extern "C" void func_005D3330(void*);
extern "C" void func_005D3380(void*);
extern "C" void func_005D3410(void*);
extern "C" void func_005D3460(void*);
extern "C" void* hkpKeyframedRigidMotion_Destruct();
extern "C" void* hkpMaxSizeMotion_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_008251A0(D_00776BF0, (void*)func_005D3330, (void*)func_005D3380, hkpKeyframedRigidMotion_Destruct());
CC_00553B30 D_008251B0(D_00776BF0, D_008254D0, 0x120, 0, 0, 0, 0, 0, 0, 0, 0, 0);
UnkRec4 D_008251E0(D_00776BD0, (void*)func_005D3410, (void*)func_005D3460, hkpMaxSizeMotion_Destruct());
CC_00553B30 D_008251F0(D_00776BD0, &D_008251B0, 0x120, 0, 0, 0, 0, 0, 0, 0, 0, 0);
