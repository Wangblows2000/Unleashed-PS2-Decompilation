// Family template (single layout): MW C++ non-virtual destructor of CD_@SELF@ with members CD_@A0@ at +0x2C and
// +0x58 (out of line, flags -1) and, at +0xD4, a polymorphic C_@A1@ : CD_@A2@ (vptr at +8 inside; inline destructor
// body: if the buffer at +0xC is set, delete[] it through an inline helper taking the pointer by reference and
// clear the count at +0x10; then the base destructor, flags 0). Deleting path: __dl__FPv. Placeholder names.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
static inline void W7SafeDeleteArray(u8*& p) {
    if (p) {
        delete[] p;
        p = 0;
    }
}
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ { s32 unk0; ~CD_@A0@(); };
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    u8 unk0[8];
    virtual ~CD_@A2@();
};
#endif
#ifndef DEF_C_@A1@
#define DEF_C_@A1@
struct C_@A1@ : CD_@A2@ {
    u8* buf;
    s32 n;
    virtual ~C_@A1@() {
        if (buf) {
            W7SafeDeleteArray(buf);
            n = 0;
        }
    }
};
#endif
struct CD_@SELF@ {
    u8 pad0[0x2C];
    CD_@A0@ a;
    u8 pad1[0x28];
    CD_@A0@ b;
    u8 pad2[0x78];
    C_@A1@ c;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
