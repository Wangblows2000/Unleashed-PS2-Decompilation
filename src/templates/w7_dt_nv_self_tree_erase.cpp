// Family template: MW C++ non-virtual destructor of CD_@SELF@ (a container) with a user body that erases its
// contents when the word returned by func_@A0@(this) is non-zero: if (*func_@A0@(this)) func_@A1@(this, *...).
// Deleting path calls operator delete (__dl__FPv). Class names are placeholders.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern "C" void** func_@A0@(void* self);
extern "C" void func_@A1@(void* self, void* node);
struct CD_@SELF@ {
    s32 unk0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (*func_@A0@(this) != 0) {
        func_@A1@(this, *func_@A0@(this));
    }
}
