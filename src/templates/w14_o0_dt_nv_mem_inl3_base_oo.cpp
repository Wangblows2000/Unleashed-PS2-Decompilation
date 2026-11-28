// Family template (compiled at -O0): MW C++ non-virtual destructor of CD_@SELF@ with a member at +@N0@ whose class
// derives through 3 inline empty destructor level(s) from CD_@A0@ (destructor out of line, flags 0). No body.
// Deleting path calls operator delete. Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
#ifndef DEF_CD_@A0@
#define DEF_CD_@A0@
struct CD_@A0@ {
    u32 unk0;
    ~CD_@A0@();
};
#endif
struct UnkB0_@SELF@ : CD_@A0@ {
    ~UnkB0_@SELF@() {}
};
struct UnkB1_@SELF@ : UnkB0_@SELF@ {
    ~UnkB1_@SELF@() {}
};
struct UnkB2_@SELF@ : UnkB1_@SELF@ {
    ~UnkB2_@SELF@() {}
};
struct CD_@SELF@ {
    u8 unk0[@N0@];
    UnkB2_@SELF@ m;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
