#include "common.h"
extern "C" int func_00119AD0();
extern "C" void func_00118F20(void* s);
extern "C" void func_00116C00(void* s, int a, int b);
extern "C" int func_0011A500(void* s, int a);
extern "C" void func_00119AE0(void* s, int a);
extern "C" int func_001173B0(void* s, int a);
extern "C" void func_001F48E0(void* s, int a);
extern "C" void func_00119630(void* s, int a, int b);
extern "C" void func_00119B90(void* s, int a, int b);
extern "C" void func_00119B60(void* s, int a);
extern "C" int func_001F4170(void* s, void* x, int y, int z, int w) {
    int r = func_00119AD0();
    func_00118F20(s);
    func_00116C00(s, z, -1);
    if (w) {
        func_00116C00(s, w, -1);
        if (func_0011A500(s, -3) < 0) {
            func_00119AE0(s, r);
            return 0;
        }
    }
    if (func_001173B0(s, w != 0) < 0) {
        func_00119AE0(s, r);
        return 0;
    }
    func_001F48E0(x, -1);
    func_00119630(s, -1, y);
    func_00119B90(s, -3, 0);
    func_00119B60(s, 1);
    return 1;
}
