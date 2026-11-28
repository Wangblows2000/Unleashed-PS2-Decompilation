#include "common.h"
extern "C" void func_001F94C0(void* a);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(int a);
extern "C" void func_003D4EA0(C_0084A2C0* v, int a, int b, const C_0084A2C0& c);
extern "C" void func_003D5500(C_0084A2C0* v, int a, int b);
extern "C" void func_003D5660(int a, int b, int c, int d) {
    C_0084A2C0 v;
    func_003D4EA0(&v, a, b, func_001F9D00(d));
    func_003D5500(&v, c, d);
}
