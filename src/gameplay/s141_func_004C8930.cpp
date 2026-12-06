#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_000D6BD0(int n);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" int func_001099E0(void*, int);
extern "C" void GimAdsorbRing_Construct(void*, void*, f32, f32, int);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" int func_001F81F0(const C_0084A2C0&, f32);
extern "C" int func_001ED790(int, int, int);
extern "C" int func_0016B850(int);
extern "C" int func_00100740(int, int);
extern "C" void GimRingGet_Construct(void*, const C_0084A2C0&, int);
extern "C" void func_0041DC30(void*, int);
extern int D_00872F48;
extern u8 D_00872748;
extern int D_00872744;
struct O1C0 { char pad[0x1C0]; O1C0(void* a, f32 b, f32 c, int d) { GimAdsorbRing_Construct(this, a, b, c, d); } };
struct O180 { char pad[0x180]; O180(const C_0084A2C0& v, int d) { GimRingGet_Construct(this, v, d); } };
extern "C" void func_004C8930(char* self) {
    if (func_001099E0(self, 1)) {
        new O1C0(self + 0x174, *(f32*)(self + 0x1A4), *(f32*)(self + 0x1A8), 0);
        *(u16*)(self + 4) |= 1;
    } else {
        if (func_001F81F0(func_001F9D00(self + 0xC0), *(f32*)(self + 0x1A8))) {
            int b = func_0016B850(func_001ED790(D_00872F48, 0, 0));
            if (D_00872748) {
                if (func_00100740(b, D_00872744)) {
                    new O180(func_001F9D00(self + 0xC0), 0);
                    func_0041DC30(self, 0);
                }
            }
            *(u16*)(self + 4) |= 1;
        }
    }
}
