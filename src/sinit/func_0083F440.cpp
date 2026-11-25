// Static initialiser 0x0083F440 (388 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0076DB08;
extern "C" char D_0076DB10[];
extern "C" char D_0076DB18[];
extern "C" char D_0076DB28[];
extern "C" char D_0076DB40[];
extern "C" char D_0076DB58[];
extern "C" char D_0076DB68[];
extern "C" char D_0076DB78[];
extern "C" char D_0076DB90[];
extern "C" char D_0076DBA8[];
extern "C" char D_0076DBC0[];
extern "C" char D_0076DBF0[];
extern "C" char D_0076DC10[];
extern "C" char D_00819990[];
extern "C" char D_00819A00[];
extern "C" char D_00819A70[];
extern "C" void func_00552DB0(void*);
extern "C" void func_00552DC0(void*);
extern "C" void func_00552E20(void*);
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
UnkRec4 D_00819980(D_0076DBC0, 0, (void*)func_00552DB0, 0);
CC_00553B30 D_008199C0(D_0076DBC0, 0, 0x10, 0, 0, 0, 0, D_00819990, 0x2, 0, 0, 0);
UnkRec4 D_008199F0(D_0076DBF0, 0, (void*)func_00552DC0, 0);
CC_00553B30 D_00819A20(D_0076DBF0, 0, 0xC, 0, 0, 0, 0, D_00819A00, 0x1, 0, 0, 0);
UnkRec4 D_00819A90(D_0076DC10, 0, (void*)func_00552E20, 0);
UnkMember6 D_00819AA0[9] = {
    { D_0076DB10, 0, 0, 0x1D, 0x0, 0 },
    { D_0076DB18, 0, 0, 0x7, 0x40000, 0 },
    { D_0076DB28, 0, 0, 0x7, 0x80000, 0 },
    { D_0076DB40, 0, D_0076DB08, 0x818, 0xC0000, 0 },
    { D_0076DB58, 0, 0, 0xB, 0x100000, 0 },
    { D_0076DB68, 0, 0, 0xB, 0x140000, 0 },
    { D_0076DB78, 0, 0, 0x7, 0x180000, 0 },
    { D_0076DB90, 0, 0, 0x7, 0x1C0000, 0 },
    { D_0076DBA8, 0, 0, 0x7, 0x200000, 0 },
};
CC_00553B30 D_00819B80(D_0076DC10, 0, 0x24, 0, 0, D_00819A70, 0x1, D_00819AA0, 0x9, 0, 0, 0);
