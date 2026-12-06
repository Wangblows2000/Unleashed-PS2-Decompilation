#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };

extern "C" void func_001F92E0(CVector*, char*);
extern "C" CVector func_0016F6F0(CVector*, f32);
extern "C" CVector func_000DB420(char*, const CVector&);
extern "C" void func_002537A0(int* p, int arg) {
    char* c = (char*)p;
    int n = p[0];
    int h = (p[1] + 1) % n;
    p[1] = h;
    func_000DB420(c + (h << 4) + 0x10, *(const CVector*)arg);
    CVector sum(0.0f, 0.0f, 0.0f);
    int i = 0;
    goto test;
body:
    func_001F92E0(&sum, c + (i << 4) + 0x10);
    i++;
test:
    if (i < p[0]) goto body;
    func_000DB420(c + 0x110, func_0016F6F0(&sum, (f32)p[0]));
}
