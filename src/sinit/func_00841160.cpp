// Static initialiser 0x00841160 (296 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_007710F0;
extern const void* const D_00773580;
extern "C" char D_00771910[];
extern "C" char D_00771920[];
extern "C" char D_00771930[];
extern "C" char D_00771940[];
extern "C" char D_00771948[];
extern "C" char D_00771960[];
extern "C" char D_00771980[];
extern "C" char D_0081DDF0[];
extern "C" char D_0081DF10[];
extern "C" char D_0081E370[];
extern "C" void func_0058EA70(void*);
extern "C" void func_0058EA80(void*);
extern "C" void func_0058EB10(void*);
extern "C" void* func_0058EB40();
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
extern CC_00553B30 D_0081DE50;
UnkRec4 D_0081DDE0(D_00771960, 0, (void*)func_0058EA70, 0);
CC_00553B30 D_0081DE50(D_00771960, 0, 0x10, 0, 0, 0, 0, D_0081DDF0, 0x4, 0, 0, 0);
UnkRec4 D_0081DE80(D_00771980, (void*)func_0058EA80, (void*)func_0058EB10, func_0058EB40());
UnkMember6 D_0081DE90[5] = {
    { D_00771910, 0, 0, 0xC16, 0x180000, 0 },
    { D_00771920, &D_0081DE50, 0, 0x1916, 0x240000, 0 },
    { D_00771930, 0, 0, 0x416, 0x300000, 0 },
    { D_00771940, 0, 0, 0xB, 0x3C0000, 0 },
    { D_00771948, 0, D_00773580, 0x418, 0x400000, 0 },
};
CC_00553B30 D_0081DF30(D_00771980, D_0081E370, 0x44, 0, 0, 0, 0, D_0081DE90, 0x5, D_0081DF10, 0, 0);
