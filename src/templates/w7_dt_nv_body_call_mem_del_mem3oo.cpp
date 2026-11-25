// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that calls func_@A0@(word at +@N2@);
// members, destroyed in reverse order: CD_@A3@ at +0, CD_@A3@ at +@N0@, CD_@A2@ at +@N1@ (out-of-line destructors,
// flags -1) and, at +@N2@, an owner whose inline destructor calls func_@A1@(p, 1) on its pointer.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* p, s32 n);
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ { s32 unk0; ~CD_@A2@(); };
#endif
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ { s32 unk0; ~CD_@A3@(); };
#endif
struct W7Owner_@A1@ {
    void* p;
    ~W7Owner_@A1@() { func_@A1@(p, 1); }
};
struct CD_@SELF@ {
    CD_@A3@ a;
    u8 pad0[@N0@ - 4];
    CD_@A3@ b;
    u8 pad1[@N1@ - @N0@ - 4];
    CD_@A2@ c;
    u8 pad2[@N2@ - @N1@ - 4];
    W7Owner_@A1@ d;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(d.p);
}
