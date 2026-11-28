#include "common.h"
extern "C" char* func_00164070();
extern "C" char* func_002EDED0();
extern "C" void func_00380150(void* s, void* a, int b, f32 f);
extern "C" s32 func_0037E670(void* s, void* a, f32 f);
extern "C" void func_0037E400(void* s, void* a);
extern "C" char D_007EDAA8[];
extern "C" void func_00386740(char* t) {
    char* s = func_00164070();
    char* p = func_002EDED0();
    func_00380150(s, t + 0x60, 0x38E, *(f32*)(p + 0xC));
    if (func_0037E670(s, t + 0x60, 1.0f) == 0) {
        *(s32*)(s + 0xA40) = 1;
        func_0037E400(s, D_007EDAA8);
    }
}
