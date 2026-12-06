#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" int func_001F2890(void*, void*, int, int, int);
extern "C" CVector func_000DB420(int, void*);
extern "C" int func_001F2790(void* s, int a, int b, int c, int d, int e) {
    struct P { CVector a; CVector b; char pad[0x10]; } p;
    if (func_001F2890(s, &p.a, c, d, e)) {
        func_000DB420(a, &p.b);
        func_000DB420(b, &p.a);
        return 1;
    }
    return 0;
}
