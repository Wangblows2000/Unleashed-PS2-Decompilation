#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" void func_001F9760(C_0084A2C0* v);
extern "C" void func_004E3B30(void* t, C_0084A2C0* v, f32 a, f32 b);
extern "C" void func_0041BD50(char* t, f32 a, f32 b) {
    C_0084A2C0 v;
    func_001F9760(&v);
    func_004E3B30(t + 8, &v, a, b);
}
