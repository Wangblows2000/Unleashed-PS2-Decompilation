// loop 3..15 query and call
// Names unknown.
#include "common.h"
extern "C" void* func_000E5920();
extern "C" void* func_000E5540(void* a, int i);
extern "C" void func_000E4710(void* p);
extern "C" void func_00482080() {
    for (int i = 3; i < 16; i++) {
        void* p = func_000E5540(func_000E5920(), i);
        if (p) func_000E4710(p);
    }
}
