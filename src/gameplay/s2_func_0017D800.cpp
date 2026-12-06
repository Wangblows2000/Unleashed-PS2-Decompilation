#include "common.h"
struct V { s32 p0; s32 n; char* b; };
struct A {};
extern "C" void StdVector_AssignRange_Elem4(V* d, char* b, char* e, A a);
extern "C" V* func_0017D800(V* self, V* o) {
    A a;
    if (self != o) {
        StdVector_AssignRange_Elem4(self, o->b, o->b + o->n * 4, a);
    }
    return self;
}
