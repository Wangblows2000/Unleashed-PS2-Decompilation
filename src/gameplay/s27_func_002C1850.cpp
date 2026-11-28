#include "common.h"
extern "C" void* func_002C0860(void*, int);
extern "C" void* func_002C0890(void*, int);
extern "C" void func_002C3A80(void*, int);
extern "C" void func_002C1850(void* self) {
    void* p = func_002C0860(self, 0);
    if (p) func_002C3A80(p, 0);
    for (int i = 0; i < 2; i++) {
        void* q = func_002C0890(self, i);
        if (q) func_002C3A80(q, 0);
    }
}
