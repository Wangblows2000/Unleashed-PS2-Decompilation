#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" f32 func_00229C00(int a, int b);
extern "C" void func_00229CA0(int a, f32 f, C_0084A2C0* p);
extern "C" void func_00238F60(void* self, C_0084A2C0* p);
extern "C" f32 func_00238770(void* self, C_0084A2C0* a, C_0084A2C0* b, int c);
extern "C" f32 func_00238B40(char* self, int i, int c) {
    f32 a = func_00229C00(*(int*)(self + 8), i);
    f32 b = func_00229C00(*(int*)(self + 8), i + 1);
    C_0084A2C0 v1;
    func_00229CA0(*(int*)(self + 8), a, &v1);
    func_00238F60(self, &v1);
    C_0084A2C0 v2;
    func_00229CA0(*(int*)(self + 8), b, &v2);
    func_00238F60(self, &v2);
    f32 t = func_00238770(self, &v1, &v2, c);
    return a + t * (b - a);
}
