#include "common.h"
struct Z {};
extern "C" void func_002B8FA0(void* p, void* a, void* b, Z z);
extern "C" void func_002B99E0(char* s, void* a, void* b) {
    func_002B8FA0(*(void**)(s + 0x4C), a, b, Z());
}
