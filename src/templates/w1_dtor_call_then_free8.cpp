// Family template: non-virtual destructor of CD_@SELF@ whose body calls func_@A0@(this) and then deletes the
// raw buffer pointer held at +@N0@ (null-checked). Callee name unknown (address-based extern "C").
// Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void func_@A0@(void* self);
struct CD_@SELF@ {
    u8 unk0[@N0@];
    s32* buf;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    func_@A0@(this);
    if (buf != 0) {
        delete buf;
    }
}
