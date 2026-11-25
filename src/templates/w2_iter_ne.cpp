// Family template: inequality of two one-word objects (iterator operator!=): `return a.p != b.p;` compiled as
// lw/lw/xor/sltu. Owners unknown; address-based free function.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkIter {
    void* p;
};
extern "C" bool func_@SELF@(const UnkIter& a, const UnkIter& b) {
    return a.p != b.p;
}
