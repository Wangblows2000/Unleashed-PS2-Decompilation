// Static initialiser 0x00843F30 (284 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00774850[];
extern "C" char D_00774880[];
extern "C" char D_008221D0[];
extern "C" char D_00822200[];
extern "C" char D_008222D0[];
extern "C" char D_008244C0[];
extern "C" void func_005BC5D0(void*);
extern "C" void func_005BC5E0(void*);
extern "C" void func_005BC5F0(void*);
extern "C" void func_005BC640(void*);
extern "C" void* hkpLimitedHingeConstraintData_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_008221F0(D_00774850, (void*)func_005BC5D0, (void*)func_005BC5E0, 0);
CC_00553B30 D_00822290(D_00774850, 0, 0xD0, 0, 0, D_008221D0, 0x1, D_00822200, 0x6, 0, 0, 0);
UnkRec4 D_008222C0(D_00774880, (void*)func_005BC5F0, (void*)func_005BC640, hkpLimitedHingeConstraintData_Destruct());
CC_00553B30 D_008222F0(D_00774880, D_008244C0, 0xE0, 0, 0, 0, 0, D_008222D0, 0x1, 0, 0, 0);
