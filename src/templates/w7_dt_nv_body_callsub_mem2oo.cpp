// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that calls func_@A0@(&member at
// +@N0@); members (out-of-line destructors, flags -1): CD_@A2@ at +0 and CD_@A1@ at +@N0@.
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* sub);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    s32 unk0;
    ~CD_@A1@();
};
#endif
#ifndef DEF_CD_@A2@
#define DEF_CD_@A2@
struct CD_@A2@ {
    s32 unk0;
    ~CD_@A2@();
};
#endif
struct CD_@SELF@ {
    CD_@A2@ m0;
    u8 pad[@N0@ - 4];
    CD_@A1@ m1;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(&m1);
}
