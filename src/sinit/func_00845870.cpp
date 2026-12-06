// Static initialiser 0x00845870 (176 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_00776268;
extern const void* const D_00776DA8;
extern "C" char D_00776270[];
extern "C" char D_00776278[];
extern "C" char D_00776280[];
extern "C" char D_00776298[];
extern "C" char D_007762A8[];
extern "C" char D_007762B8[];
extern "C" char D_007762C8[];
extern "C" char D_007762D0[];
extern "C" char D_007762E0[];
extern "C" char D_007762F0[];
extern "C" char D_00819C30[];
extern "C" char D_00821D50[];
extern "C" char D_008244C0[];
extern "C" char D_00824550[];
extern "C" char D_00824C80[];
extern "C" void func_005CAAF0(void*);
extern "C" void func_005CAB30(void*);
extern "C" void* hkpConstraintInstance_Destruct();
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
UnkRec4 D_008245A0(D_007762F0, (void*)func_005CAAF0, (void*)func_005CAB30, hkpConstraintInstance_Destruct());
UnkMember6 D_008245B0[9] = {
    { D_00776270, 0, 0, 0x14, 0x80400, 0 },
    { D_00776278, D_008244C0, 0, 0x1914, 0xC0000, 0 },
    { D_00776280, D_00821D50, 0, 0x1914, 0x100000, 0 },
    { D_00776298, D_00824C80, 0, 0x21914, 0x140000, 0 },
    { D_007762A8, 0, D_00776268, 0x418, 0x1C0000, 0 },
    { D_007762B8, 0, 0, 0x1, 0x1D0000, 0 },
    { D_007762C8, 0, 0, 0x1D, 0x200000, 0 },
    { D_007762D0, 0, 0, 0x1E, 0x240000, 0 },
    { D_007762E0, 0, 0, 0x14, 0x280400, 0 },
};
CC_00553B30 D_00824690(D_007762F0, D_00819C30, 0x2C, 0, 0, D_00824550, 0x4, D_008245B0, 0x9, 0, 0, 0);
