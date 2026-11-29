#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" void func_002383A0(int a, int b, C_0084A2C0* p, C_0084A2C0* q);
extern "C" C_0084A2C0 func_001F9310(C_0084A2C0* a, C_0084A2C0* b);
extern "C" void func_0022DBD0(void* a, int b, int c, C_0084A2C0* d);
extern "C" int func_0022D760(char* self, int a, int b) {
    C_0084A2C0 v1;
    C_0084A2C0 v2;
    func_002383A0(*(int*)(self + 4), b, &v1, &v2);
    C_0084A2C0 r = func_001F9310(&v1, &v2);
    func_0022DBD0(self, b, a, &r);
    return 1;
}
