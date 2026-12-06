#include "common.h"
extern "C" void func_001F9760(void* d, void* s);
extern "C" char* D_00872F48;
class CVector {
public:
    char pad[0xC];
    CVector() {}
    CVector(void* s) { func_001F9760(this, s); }
    virtual ~CVector() {}
};
extern "C" CVector func_001F9D00(void* p);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" f32 func_001F93A0(const CVector& a);
extern "C" void func_00485710(char* t) {
    CVector a(D_00872F48 + 0xF0);
    f32 d = func_001F93A0(func_000ED2F0(a, func_001F9D00(t + 0xC0)));
    if (d <= *(f32*)(t + 0x1A0)) {
        t[0x218] = 1;
        t[0x219] = 0;
    }
}
