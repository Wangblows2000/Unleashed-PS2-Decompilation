#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct B { char pad[0x37C]; void* st; };
extern "C" s32 func_001788D0(void* p, s32 k);
extern "C" CVector func_0016E6F0(B* b);
extern "C" CVector func_0016E680(B* b);
extern "C" CVector func_00190210(B* b) {
    if (func_001788D0(b->st, 1)) {
        CVector v = func_0016E6F0(b);
        if (v.y * v.y > v.x * v.x + v.z * v.z) {
            return func_0016E680(b);
        }
        return func_0016E6F0(b);
    }
    return func_0016E680(b);
}
