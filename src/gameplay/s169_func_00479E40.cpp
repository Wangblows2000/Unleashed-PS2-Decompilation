#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
extern "C" void func_001F9760(C_0084A2C0*);
extern "C" void func_00479E90(char*, C_0084A2C0*);
extern "C" void func_00479E40(char* s) {
    C_0084A2C0 v;
    func_001F9760(&v);
    func_00479E90(s + 0x1B0, &v);
}
