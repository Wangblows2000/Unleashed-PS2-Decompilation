// Static initialiser 0x00841440 (292 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_00771C00[];
extern "C" char D_00771C30[];
extern "C" char D_00819C30[];
extern "C" char D_0081DD70[];
extern "C" char D_0081E230[];
extern "C" char D_0081E300[];
extern "C" void func_00591370(void*);
extern "C" void func_005913A0(void*);
extern "C" void func_00591400(void*);
extern "C" void func_00591430(void*);
extern "C" void* func_005913D0();
extern "C" void* func_00591460();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_0081E220(D_00771C00, (void*)func_00591370, (void*)func_005913A0, func_005913D0());
CC_00553B30 D_0081E2C0(D_00771C00, D_00819C30, 0x50, 0, 0, 0, 0, D_0081E230, 0x6, 0, 0, 0);
UnkRec4 D_0081E2F0(D_00771C30, (void*)func_00591400, (void*)func_00591430, func_00591460());
CC_00553B30 D_0081E320(D_00771C30, D_0081DD70, 0x70, 0, 0, 0, 0, D_0081E300, 0x1, 0, 0, 0);
