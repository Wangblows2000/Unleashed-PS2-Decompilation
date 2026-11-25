// Static initialiser 0x00841010 (332 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_007716B0;
extern const void* const D_00773580;
extern "C" char D_007716B8[];
extern "C" char D_007716C8[];
extern "C" char D_007716D8[];
extern "C" char D_007716E8[];
extern "C" char D_007716F8[];
extern "C" char D_00771710[];
extern "C" char D_00771730[];
extern "C" char D_00771740[];
extern "C" char D_00771758[];
extern "C" char D_00771770[];
extern "C" char D_00771790[];
extern "C" char D_007717A8[];
extern "C" char D_007717C0[];
extern "C" char D_007717D8[];
extern "C" char D_007717E8[];
extern "C" char D_007717F8[];
extern "C" char D_00771800[];
extern "C" char D_00771818[];
extern "C" char D_00771828[];
extern "C" char D_00771838[];
extern "C" char D_00771848[];
extern "C" char D_00771850[];
extern "C" char D_00771860[];
extern "C" char D_00771878[];
extern "C" char D_0081DA70[];
extern "C" char D_0081DC20[];
extern "C" char D_0081DD50[];
extern "C" char D_0081E370[];
extern "C" void func_0058E210(void*);
extern "C" void func_0058E220(void*);
extern "C" void func_0058E250(void*);
extern "C" void* func_0058E280();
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
extern CC_00553B30 D_0081DC60;
UnkRec4 D_0081DAA0(D_00771860, 0, (void*)func_0058E210, 0);
UnkMember6 D_0081DAB0[15] = {
    { D_007716B8, 0, 0, 0x14, 0x400, 0 },
    { D_007716C8, 0, 0, 0x7, 0x40000, 0 },
    { D_007716D8, 0, 0, 0x7, 0x80000, 0 },
    { D_007716E8, 0, 0, 0x14, 0xC0400, 0 },
    { D_007716F8, 0, D_007716B0, 0x318, 0x100000, 0 },
    { D_00771710, 0, D_007716B0, 0x318, 0x110000, 0 },
    { D_00771730, 0, 0, 0x7, 0x140000, 0 },
    { D_00771740, 0, 0, 0x7, 0x180000, 0 },
    { D_00771758, 0, 0, 0x7, 0x1C0000, 0 },
    { D_00771770, 0, 0, 0x14, 0x200400, 0 },
    { D_00771790, 0, 0, 0x7, 0x240000, 0 },
    { D_007717A8, 0, 0, 0x14, 0x280400, 0 },
    { D_007717C0, 0, 0, 0x7, 0x2C0000, 0 },
    { D_007717D8, 0, 0, 0x7, 0x300000, 0 },
    { D_007717E8, 0, 0, 0x7, 0x340000, 0 },
};
CC_00553B30 D_0081DC60(D_00771860, 0, 0x38, 0, 0, 0, 0, D_0081DAB0, 0xF, D_0081DC20, 0, 0);
UnkRec4 D_0081DC90(D_00771878, (void*)func_0058E220, (void*)func_0058E250, func_0058E280());
UnkMember6 D_0081DCA0[7] = {
    { D_007717F8, 0, 0, 0xC, 0x200000, 0 },
    { D_00771800, 0, 0, 0x7, 0x300000, 0 },
    { D_00771818, &D_0081DC60, 0, 0x1916, 0x340000, 0 },
    { D_00771828, 0, 0, 0x616, 0x400000, 0 },
    { D_00771838, 0, D_00773580, 0x418, 0x4C0000, 0 },
    { D_00771848, 0, 0, 0xB, 0x500000, 0 },
    { D_00771850, 0, 0, 0x30007, 0x540000, 0 },
};
CC_00553B30 D_0081DD70(D_00771878, D_0081E370, 0x60, 0, 0, D_0081DA70, 0x2, D_0081DCA0, 0x7, D_0081DD50, 0, 0);
