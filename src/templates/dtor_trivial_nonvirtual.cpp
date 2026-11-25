// Family template: empty non-virtual destructor of a class without a vptr or destructible members:
// MW emits only the null check and the deleting path (operator delete when flags > 0).
// The class is a placeholder named after the destructor's own address (CD_<address>).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
struct CD_@SELF@ {
    s32 unk0;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
