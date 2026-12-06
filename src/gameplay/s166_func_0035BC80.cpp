#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct M { f32 m[16]; };
extern "C" M CEvil2PosCamera_QueryEventChangeCameraInfo();
extern "C" void func_001FA590(void* out, const M& m, const CVector& v);
extern "C" int func_0035BC80(void* self) {
    const M& m = CEvil2PosCamera_QueryEventChangeCameraInfo();
    func_001FA590(self, m, CVector(0.0f, 0.0f, 0.0f));
    return 0;
}
