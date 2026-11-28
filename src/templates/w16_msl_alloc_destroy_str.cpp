// Family template: allocator<string>::destroy(p) (TENTATIVE): `p->~basic_string()` for a possibly-null p
// (explicit destructor call through the pointer: two `this` checks), the long-form buffer is freed with operator
// delete. MSL string two-form layout as in w16_tree_erase_* (bit 0 of word 0, data at +8).
// SYMBOL: func_@SELF@
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_STR
#define DEF_W16_STR
struct W16Str {
    u32 w0;
    u32 w4;
    char* data;
    ~W16Str() {
        if (w0 & 1) operator delete(data);
    }
};
#endif
extern "C" void func_@SELF@(void* alloc, W16Str* p) {
    if (p) p->~W16Str();
}
