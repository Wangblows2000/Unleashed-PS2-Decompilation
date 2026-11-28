#include "common.h"
extern "C" void func_001F9BF0(void*, int, int);
extern "C" void func_001F9B10(void* s, int a, int b, int c) {
    func_001F9BF0(s, 0, a);
    func_001F9BF0(s, 1, b);
    func_001F9BF0(s, 2, c);
}
