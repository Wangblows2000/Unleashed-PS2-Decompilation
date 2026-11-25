// Static initialiser 0x00841290 (428 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00771AC0[];
extern "C" char D_00771AF0[];
extern "C" char D_00771B20[];
extern "C" char D_00819C30[];
extern "C" char D_0081D760[];
extern "C" char D_0081DFF0[];
extern "C" char D_0081E0C0[];
extern "C" char D_0081E160[];
extern "C" void func_005903C0(void*);
extern "C" void func_005903F0(void*);
extern "C" void func_00590450(void*);
extern "C" void func_00590480(void*);
extern "C" void func_005904E0(void*);
extern "C" void func_00590510(void*);
extern "C" void* func_00590420();
extern "C" void* func_005904B0();
extern "C" void* func_00590540();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_0081DFE0(D_00771AC0, (void*)func_005903C0, (void*)func_005903F0, func_00590420());
CC_00553B30 D_0081E080(D_00771AC0, D_00819C30, 0x50, 0, 0, 0, 0, D_0081DFF0, 0x6, 0, 0, 0);
UnkRec4 D_0081E0B0(D_00771AF0, (void*)func_00590450, (void*)func_00590480, func_005904B0());
CC_00553B30 D_0081E120(D_00771AF0, D_00819C30, 0x38, 0, 0, 0, 0, D_0081E0C0, 0x4, 0, 0, 0);
UnkRec4 D_0081E150(D_00771B20, (void*)func_005904E0, (void*)func_00590510, func_00590540());
CC_00553B30 D_0081E190(D_00771B20, D_0081D760, 0xE0, 0, 0, 0, 0, D_0081E160, 0x2, 0, 0, 0);
