// Static initialiser 0x00847910 (428 bytes) of an MW library translation unit in the Havok range: global
// definitions only (UnkRec4 records built inline, objects built by the 13-argument constructor at 0x00553B30).
// Matches only with pre-3.0.1b87 compilers (e.g. mwcps2-3.0b52-030722), not the game-code default b210.
#include "common.h"
extern const void* const D_0077A3C8;
extern "C" char D_0077A3D0[];
extern "C" char D_0077A3D8[];
extern "C" char D_0077A3E0[];
extern "C" char D_0077A3E8[];
extern "C" char D_0077A3F0[];
extern "C" char D_0077A400[];
extern "C" char D_0077A410[];
extern "C" char D_0077A420[];
extern "C" char D_0077A438[];
extern "C" char D_0077A448[];
extern "C" char D_0077A450[];
extern "C" char D_0077A460[];
extern "C" char D_0077A470[];
extern "C" char D_0077A488[];
extern "C" char D_0077A490[];
extern "C" char D_0077A4B0[];
extern "C" char D_0077A4D0[];
extern "C" char D_00819C30[];
extern "C" char D_0081B4C0[];
extern "C" char D_00821090[];
extern "C" char D_00824C80[];
extern "C" char D_008287B0[];
extern "C" char D_00828820[];
extern "C" char D_008288D0[];
extern "C" void func_0064BAE0(void*);
extern "C" void func_0064BAF0(void*);
extern "C" void func_0064BB10(void*);
extern "C" void func_0064BB20(void*);
extern "C" void func_0064BB50(void*);
extern "C" void func_0064BBB0(void*);
extern "C" void* func_0064BBE0();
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
extern CC_00553B30 D_008287E0;
UnkRec4 D_008287A0(D_0077A490, (void*)func_0064BAE0, (void*)func_0064BAF0, 0);
CC_00553B30 D_008287E0(D_0077A490, 0, 0x18, 0, 0, 0, 0, D_008287B0, 0x2, 0, 0, 0);
UnkRec4 D_00828810(D_0077A4B0, (void*)func_0064BB10, (void*)func_0064BB20, 0);
CC_00553B30 D_00828850(D_0077A4B0, &D_008287E0, 0x20, 0, 0, 0, 0, D_00828820, 0x2, 0, 0, 0);
UnkRec4 D_008288F0(D_0077A4D0, (void*)func_0064BB50, (void*)func_0064BBB0, func_0064BBE0());
UnkMember6 D_00828900[14] = {
    { D_0077A3D0, D_00824C80, 0, 0x1914, 0x80000, 0 },
    { D_0077A3D8, D_00824C80, 0, 0x1914, 0xC0000, 0 },
    { D_0077A3E0, 0, 0, 0x1E, 0x100000, 0 },
    { D_0077A3E8, 0, 0, 0x1E, 0x140000, 0 },
    { D_0077A3F0, 0, 0, 0x1, 0x180000, 0 },
    { D_0077A400, 0, D_0077A3C8, 0x318, 0x190000, 0 },
    { D_0077A410, D_00821090, 0, 0x19, 0x200000, 0 },
    { D_0077A420, 0, 0, 0x416, 0x500000, 0 },
    { D_0077A438, D_0081B4C0, 0, 0x1916, 0x5C0000, 0 },
    { D_0077A448, 0, 0, 0x416, 0x680000, 0 },
    { D_0077A450, 0, 0, 0x800004, 0x740000, 0 },
    { D_0077A460, &D_008287E0, 0, 0x19, 0xF40000, 0 },
    { D_0077A470, 0, 0, 0x40004, 0x10C0000, 0 },
    { D_0077A488, 0, 0, 0x8, 0x1100000, 0 },
};
CC_00553B30 D_00828A50(D_0077A4D0, D_00819C30, 0x120, 0, 0, D_008288D0, 0x1, D_00828900, 0xE, 0, 0, 0);
