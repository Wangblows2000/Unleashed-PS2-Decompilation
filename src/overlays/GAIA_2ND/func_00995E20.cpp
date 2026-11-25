#include "common.h"
struct W11Tag {};
extern "C" u32 func_00681AF0(const char* s);
extern "C" void func_00993E00(void* self, u32 pos, u32 n, const char* a, const char* b, W11Tag t);
extern "C" void func_00995E20(void* self, u32 pos, u32 n, const char* s) {
    W11Tag t;
    func_00993E00(self, pos, n, s, s + func_00681AF0(s), t);
}
