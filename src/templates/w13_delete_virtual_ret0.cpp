// Family template: if (p) delete p; return 0; where p's class has its virtual destructor in the first slot of a
// vtable at +0 (the null test appears twice: user test and delete's). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W13_DELETE_VIRTUAL_RET0
#define DEF_W13_DELETE_VIRTUAL_RET0
struct W13VObj0 {
    virtual ~W13VObj0();
};
#endif
extern "C" s32 func_@SELF@(W13VObj0* p) {
    if (p) delete p;
    return 0;
}
