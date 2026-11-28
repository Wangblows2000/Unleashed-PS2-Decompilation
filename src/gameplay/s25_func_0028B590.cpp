#include "common.h"
extern "C" void func_0028B610();
extern "C" void func_0028B620();
extern "C" void func_0028B710();
struct S25K { char pad[8]; s32 kind; };
extern "C" void func_0028B590(void* a, void* b, void* c, S25K** d) {
    switch ((*d)->kind) {
    case 0: func_0028B610(); break;
    case 1: func_0028B620(); break;
    case 2: func_0028B710(); break;
    default: func_0028B610(); break;
    }
}
