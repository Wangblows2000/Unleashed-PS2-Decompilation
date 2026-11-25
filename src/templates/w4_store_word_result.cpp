// Family template: `*out = func_@A0@();` for a one-word struct returned by value (hidden result pointer to a
// stack temporary, then copied). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4WORD1
#define DEF_W4WORD1
struct W4Word1 {
    u32 v;
};
#endif
extern "C" W4Word1 func_@A0@(void);
extern "C" void func_@SELF@(W4Word1* out) {
    *out = func_@A0@();
}
