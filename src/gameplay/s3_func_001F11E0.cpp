#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" void func_0016F6D0(void*, CVector*, f32);
extern "C" int func_001F11E0(void* a, f32* v) {
    CVector l(v[0], v[1], v[2]);
    func_0016F6D0(a, &l, 1.0f);
    return 0;
}
