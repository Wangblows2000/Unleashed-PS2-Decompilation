// Family template: factory `return new T(arg);` -- operator new(@N0@) then, if non-null, the out-of-line
// constructor at @A0@ (which returns `this`) with the single pointer argument. Written as an explicit
// operator new call plus a call of the constructor through its address-based name, because the class and
// its constructor signature are unknown (only default constructors verify as CC_<addr>).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* self, void* arg);
extern "C" void* func_@SELF@(void* arg) {
    void* p = ::operator new(@N0@);
    if (p) {
        p = func_@A0@(p, arg);
    }
    return p;
}
