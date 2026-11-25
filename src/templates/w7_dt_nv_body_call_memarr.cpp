// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body that calls func_@A0@(this) and a
// member array at +0 of @N1@ elements of @N0@ bytes whose destructor CD_@A1@ is out of line (MW destroys it with
// __destroy_arr(array, dtor, size, count)). Deleting path calls operator delete (__dl__FPv).
// NOTE: verification needs `__destroy_arr = 0x005396D0` in config/symbols.txt (not present yet).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self);
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ {
    u8 d[@N0@];
    ~CD_@A1@();
};
#endif
struct CD_@SELF@ {
    CD_@A1@ a[@N1@];
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(this);
}
