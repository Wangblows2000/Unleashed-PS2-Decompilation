#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };

extern "C" void func_001F92E0(C_0084A2C0*, char*);
extern "C" C_0084A2C0 func_0016F6F0(C_0084A2C0*, f32);
extern "C" C_0084A2C0 func_000DB420(char*, const C_0084A2C0&);
extern "C" void func_002537A0(int* p, int arg) {
    char* c = (char*)p;
    int n = p[0];
    int h = (p[1] + 1) % n;
    p[1] = h;
    func_000DB420(c + (h << 4) + 0x10, *(const C_0084A2C0*)arg);
    C_0084A2C0 sum(0.0f, 0.0f, 0.0f);
    int i = 0;
    goto test;
body:
    func_001F92E0(&sum, c + (i << 4) + 0x10);
    i++;
test:
    if (i < p[0]) goto body;
    func_000DB420(c + 0x110, func_0016F6F0(&sum, (f32)p[0]));
}
