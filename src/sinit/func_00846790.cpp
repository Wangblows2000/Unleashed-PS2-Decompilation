// Static initialiser 0x00846790 (196 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00777420;
extern const void* const D_007774A8;
extern "C" char D_007774B0[];
extern "C" char D_007774C0[];
extern "C" char D_007774D8[];
extern "C" char D_007774E8[];
extern "C" char D_00777500[];
extern "C" char D_00777520[];
extern "C" char D_00777540[];
extern "C" char D_00777560[];
extern "C" char D_00777578[];
extern "C" char D_00819C30[];
extern "C" char D_00825960[];
extern "C" char D_00826AF0[];
extern "C" void func_005E05A0(void*);
extern "C" void func_005E05E0(void*);
extern "C" void* hkpSimulation_Destruct();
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
UnkRec4 D_00825990(D_00777578, (void*)func_005E05A0, (void*)func_005E05E0, hkpSimulation_Destruct());
UnkMember6 D_008259A0[8] = {
    { D_007774B0, D_00826AF0, 0, 0x1914, 0x80000, 0 },
    { D_007774C0, 0, D_007774A8, 0x418, 0xC0000, 0 },
    { D_007774D8, 0, 0, 0xB, 0x100000, 0 },
    { D_007774E8, 0, 0, 0xB, 0x140000, 0 },
    { D_00777500, 0, 0, 0xB, 0x180000, 0 },
    { D_00777520, 0, 0, 0xB, 0x1C0000, 0 },
    { D_00777540, 0, 0, 0xB, 0x200000, 0 },
    { D_00777560, 0, D_00777420, 0x418, 0x240000, 0 },
};
CC_00553B30 D_00825A60(D_00777578, D_00819C30, 0x28, 0, 0, D_00825960, 0x2, D_008259A0, 0x8, 0, 0, 0x1);
