#include "common.h"
extern "C" void func_001F9760(void*, void*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} C_0084A2C0(void* p) { func_001F9760(this, p); } };
extern "C" void func_004E44D0(void*, const C_0084A2C0&, f32, f32);
extern "C" void func_004E6150(const C_0084A2C0&);
extern void* D_00873998;
extern int D_0087F7C8[8];
extern "C" void func_004E3B30(int, void* p, f32 x, f32 y) {
    func_004E44D0(D_00873998, C_0084A2C0(p), x, y);
    if (y / x > 0.0f) {
        int m = D_0087F7C8[0];
        if (m == 0 || m == 1 || m == 5) {
            func_004E6150(C_0084A2C0(p));
        }
    }
}
