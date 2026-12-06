#include "common.h"
extern "C" void func_001F9760(void*, void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector(void* p) { func_001F9760(this, p); } };
extern "C" void func_004E44D0(void*, const CVector&, f32, f32);
extern "C" void func_004E6150(const CVector&);
extern void* D_00873998;
extern int D_0087F7C8[8];
extern "C" void func_004E3B30(int, void* p, f32 x, f32 y) {
    func_004E44D0(D_00873998, CVector(p), x, y);
    if (y / x > 0.0f) {
        int m = D_0087F7C8[0];
        if (m == 0 || m == 1 || m == 5) {
            func_004E6150(CVector(p));
        }
    }
}
