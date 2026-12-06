#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct R00323D80 { char b[0x40]; };
extern "C" R00323D80 CSonic2PosCamera_GetEventChangeCameraInfo(void*);
extern "C" void func_001FA590(void*, const R00323D80&, const CVector&);
extern "C" s32 func_00323D80(void* self, void* x) {
    const R00323D80& r = CSonic2PosCamera_GetEventChangeCameraInfo(x);
    func_001FA590(self, r, CVector(0.0f, 0.0f, 0.0f));
    return 0;
}
