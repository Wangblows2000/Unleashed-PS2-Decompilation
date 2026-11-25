// Static initialiser 0x00840B80 (596 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_007710F0;
extern const void* const D_007710F8;
extern const void* const D_00773580;
extern "C" char D_00771100[];
extern "C" char D_00771110[];
extern "C" char D_00771130[];
extern "C" char D_00771150[];
extern "C" char D_00771170[];
extern "C" char D_00771188[];
extern "C" char D_00771198[];
extern "C" char D_007711B0[];
extern "C" char D_007711C8[];
extern "C" char D_007711D8[];
extern "C" char D_007711E8[];
extern "C" char D_007711F8[];
extern "C" char D_00771208[];
extern "C" char D_00771218[];
extern "C" char D_00771228[];
extern "C" char D_00771240[];
extern "C" char D_00771258[];
extern "C" char D_007712B0[];
extern "C" char D_007712C8[];
extern "C" char D_007712D0[];
extern "C" char D_007712E0[];
extern "C" char D_007712F0[];
extern "C" char D_00771308[];
extern "C" char D_00771318[];
extern "C" char D_00771328[];
extern "C" char D_00771340[];
extern "C" char D_00771360[];
extern "C" char D_00771370[];
extern "C" char D_00771380[];
extern "C" char D_007713A0[];
extern "C" char D_007713D0[];
extern "C" char D_00771400[];
extern "C" char D_0081D2C0[];
extern "C" char D_0081D4F0[];
extern "C" char D_0081D560[];
extern "C" char D_0081D730[];
extern "C" char D_0081E370[];
extern "C" void func_0058C110(void*);
extern "C" void func_0058C120(void*);
extern "C" void func_0058C130(void*);
extern "C" void func_0058C150(void*);
extern "C" void func_0058C180(void*);
extern "C" void* func_0058C1B0();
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
extern CC_00553B30 D_0081D520;
extern CC_00553B30 D_0081D5E0;
UnkRec4 D_0081D300(D_00771380, 0, (void*)func_0058C110, 0);
UnkMember6 D_0081D310[7] = {
    { D_00771100, 0, D_007710F8, 0x318, 0x0, 0 },
    { D_00771110, 0, D_007710F0, 0x318, 0x10000, 0 },
    { D_00771130, 0, 0, 0x5, 0x20000, 0 },
    { D_00771150, 0, 0, 0x14, 0x40400, 0 },
    { D_00771170, 0, 0, 0x6, 0x80000, 0 },
    { D_00771188, 0, 0, 0x6, 0xA0000, 0 },
    { D_00771198, 0, 0, 0x14, 0xC0400, 0 },
};
CC_00553B30 D_0081D3C0(D_00771380, 0, 0x10, 0, 0, 0, 0, D_0081D310, 0x7, 0, 0, 0);
UnkRec4 D_0081D3F0(D_007713A0, 0, (void*)func_0058C120, 0);
UnkMember6 D_0081D400[10] = {
    { D_007711B0, 0, 0, 0x7, 0x100000, 0 },
    { D_007711C8, 0, 0, 0x14, 0x140400, 0 },
    { D_007711D8, 0, 0, 0x7, 0x180000, 0 },
    { D_007711E8, 0, 0, 0x7, 0x1C0000, 0 },
    { D_007711F8, 0, 0, 0xC, 0x200000, 0 },
    { D_00771208, 0, 0, 0x14, 0x300400, 0 },
    { D_00771218, 0, 0, 0x7, 0x340000, 0 },
    { D_00771228, 0, D_007710F0, 0x318, 0x380000, 0 },
    { D_00771240, 0, 0, 0x3, 0x390000, 0 },
    { D_00771258, 0, 0, 0x7, 0x3C0000, 0 },
};
CC_00553B30 D_0081D520(D_007713A0, &D_0081D3C0, 0x40, 0, 0, 0, 0, D_0081D400, 0xA, D_0081D4F0, 0, 0);
UnkRec4 D_0081D550(D_007713D0, 0, (void*)func_0058C130, 0);
CC_00553B30 D_0081D5E0(D_007713D0, &D_0081D3C0, 0x80, 0, 0, 0, 0, D_0081D560, 0x5, 0, 0, 0);
UnkRec4 D_0081D610(D_00771400, (void*)func_0058C150, (void*)func_0058C180, func_0058C1B0());
UnkMember6 D_0081D620[11] = {
    { D_007712B0, 0, 0, 0x7, 0x180000, 0 },
    { D_007712C8, 0, 0, 0xC, 0x200000, 0 },
    { D_007712D0, 0, 0, 0xC, 0x300000, 0 },
    { D_007712E0, 0, 0, 0xC, 0x400000, 0 },
    { D_007712F0, &D_0081D520, 0, 0x191A, 0x500000, 0 },
    { D_00771308, &D_0081D5E0, 0, 0x191A, 0x580000, 0 },
    { D_00771318, 0, 0, 0x616, 0x600000, 0 },
    { D_00771328, 0, D_00773580, 0x418, 0x6C0000, 0 },
    { D_00771340, &D_0081D520, 0, 0x19, 0x700000, 0 },
    { D_00771360, 0, 0, 0xB, 0xB00000, 0 },
    { D_00771370, 0, 0, 0x30007, 0xB40400, 0 },
};
CC_00553B30 D_0081D760(D_00771400, D_0081E370, 0xC0, 0, 0, D_0081D2C0, 0x3, D_0081D620, 0xB, D_0081D730, 0, 0);
