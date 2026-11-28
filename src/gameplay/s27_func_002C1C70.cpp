#include "common.h"
extern "C" void* func_002C0890(void*, int);
extern "C" void func_002C3B70(void*);
extern "C" void func_002C1C70(void* self, int flag) {
    if (flag) {
        void* p = func_002C0890(self, 0);
        if (p) func_002C3B70(p);
    }
    if (flag) {
        void* p = func_002C0890(self, 0);
        if (p) func_002C3B70(p);
    }
}
