#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
extern "C" const CVector D_007C2DD0;
extern "C" char* func_00164070();
extern "C" f32 func_00184230(char*);
extern "C" f32 func_001E3400(char*);
extern "C" f32 func_001646F0(void*);
extern "C" CVector func_000DB420(CVector*, const CVector&);
extern "C" CVector func_0016E680(char*);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" void func_0016E840(char*, const CVector&);
extern "C" void func_002F6DC0(void* self) {
    char* h = func_00164070();
    CVector v;
    f32 a = func_00184230(h);
    if (a > func_001E3400(h)) {
        func_000DB420(&v, D_007C2DD0);
    } else {
        func_000DB420(&v, func_0016E680(h));
    }
    func_0016E840(h, func_0016F6D0(v, func_001646F0(self)));
}
