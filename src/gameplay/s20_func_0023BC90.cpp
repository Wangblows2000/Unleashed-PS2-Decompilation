#include "common.h"
extern "C" u8 func_00240C30(void* p);
extern "C" int func_00502480(void);
extern "C" void func_00240C00(void* p, int f);
extern "C" void func_00240A30(void* p);
extern "C" void func_0023BC90(int* self) {
    if (self[1]) {
        u8 s = func_00240C30((void*)self[1]);
        if (func_00502480() < 5) {
            if (!s) func_00240C00((void*)self[1], 1);
        } else {
            if (s) func_00240C00((void*)self[1], 0);
        }
        func_00240A30((void*)self[1]);
    }
}
