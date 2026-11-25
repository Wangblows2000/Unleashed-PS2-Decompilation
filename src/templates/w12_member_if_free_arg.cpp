// Family template: member-style `if (p) func_@A0@(p);` on the second argument (this unused), e.g. an
// allocator's deallocate calling operator delete. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(void* self, void* p) {
    if (p) func_@A0@(p);
}
