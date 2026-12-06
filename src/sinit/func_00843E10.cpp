// Static initialiser 0x00843E10 (284 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00774740[];
extern "C" char D_00774760[];
extern "C" char D_00822070[];
extern "C" char D_008220A0[];
extern "C" char D_00822130[];
extern "C" char D_008244C0[];
extern "C" void func_005BC140(void*);
extern "C" void func_005BC150(void*);
extern "C" void func_005BC160(void*);
extern "C" void func_005BC1B0(void*);
extern "C" void* hkpHingeConstraintData_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_00822090(D_00774740, (void*)func_005BC140, (void*)func_005BC150, 0);
CC_00553B30 D_008220F0(D_00774740, 0, 0xA0, 0, 0, D_00822070, 0x1, D_008220A0, 0x3, 0, 0, 0);
UnkRec4 D_00822120(D_00774760, (void*)func_005BC160, (void*)func_005BC1B0, hkpHingeConstraintData_Destruct());
CC_00553B30 D_00822150(D_00774760, D_008244C0, 0xB0, 0, 0, 0, 0, D_00822130, 0x1, 0, 0, 0);
