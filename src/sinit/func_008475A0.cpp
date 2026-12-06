// Static initialiser 0x008475A0 (388 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern "C" char D_0077A0F0[];
extern "C" char D_0077A110[];
extern "C" char D_0077A130[];
extern "C" char D_00819C30[];
extern "C" char D_00828400[];
extern "C" char D_00828470[];
extern "C" char D_00828500[];
extern "C" void func_0064A150(void*);
extern "C" void func_0064A160(void*);
extern "C" void func_0064A170(void*);
extern "C" void func_0064A1B0(void*);
extern "C" void* hkpPoweredChainMapper_Destruct();
struct UnkRec4 {
    const void* a; const void* b; const void* c; const void* d;
    UnkRec4(const void* a_, const void* b_, const void* c_, const void* d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct CC_00553B30 {
    u8 unk[0x30];
    CC_00553B30(const char* name, const void* p2, int size, const void* p4, int n5, const void* p6, int n7,
                const void* members, int nmembers, const void* p10, const void* p11, u32 p12);
};
UnkRec4 D_008283F0(D_0077A0F0, 0, (void*)func_0064A150, 0);
CC_00553B30 D_00828430(D_0077A0F0, 0, 0x8, 0, 0, 0, 0, D_00828400, 0x2, 0, 0, 0);
UnkRec4 D_00828460(D_0077A110, 0, (void*)func_0064A160, 0);
CC_00553B30 D_008284C0(D_0077A110, 0, 0xC, 0, 0, 0, 0, D_00828470, 0x3, 0, 0, 0);
UnkRec4 D_008284F0(D_0077A130, (void*)func_0064A170, (void*)func_0064A1B0, hkpPoweredChainMapper_Destruct());
CC_00553B30 D_00828550(D_0077A130, D_00819C30, 0x2C, 0, 0, 0, 0, D_00828500, 0x3, 0, 0, 0);
