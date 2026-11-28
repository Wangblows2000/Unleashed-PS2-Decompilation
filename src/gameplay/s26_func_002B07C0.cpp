#include "common.h"
struct M { int w[16]; };
extern "C" M func_001FA6C0();
extern "C" void func_002437A0(int, M);
extern "C" void func_002B07C0(char* a0, int a1) {
    if (a1) {
        M t = func_001FA6C0();
        if (*(u8*)a0) func_002437A0(*(int*)(a0 + 4), t);
    }
}
