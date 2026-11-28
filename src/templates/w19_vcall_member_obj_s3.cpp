// Family template: tail virtual call slot 3 (offset 0x14) on the object stored at *(self). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Ve_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
};
extern "C" void func_@SELF@(W19Ve_@SELF@** self) {
    (*self)->unk_v3();
}
