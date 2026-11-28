#include "common.h"
extern "C" void func_0028E300(void* a, void* b, void* c, void* d);
extern "C" void func_0028E420(void* a, void* b, void* c, void* d);
struct S25K { char pad[4]; s32 kind; };
extern "C" void func_0028E290(void* a, S25K* b, void* c, void* d) {
    switch (b->kind) {
    case 0: func_0028E300(a, b, c, d); break;
    case 1: func_0028E300(a, b, c, d); break;
    case 2: func_0028E420(a, b, c, d); break;
    }
}
