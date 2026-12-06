#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct O { char pad[0x60]; s32 id; };
extern "C" void* func_00175BB0();
extern "C" s32 func_00188BD0(void* p);
extern "C" s32 func_001856C0(void* p, s32 k);
extern "C" void CPlayerSpeedPostureExternalTakeObject_ApplyTakeOnInfoTransform(void* p);
extern "C" void func_00183660(void* p);
extern "C" void func_001832D0(void* p, CVector* v);
extern "C" void func_0034E8E0(O* o) {
    void* p = func_00175BB0();
    if (o->id != -1) {
        if (func_00188BD0(p)) {
            if (func_001856C0(p, 0x35)) CPlayerSpeedPostureExternalTakeObject_ApplyTakeOnInfoTransform(o);
            func_00183660(p);
            CVector v(0.0f, 0.0f, 0.0f);
            func_001832D0(p, &v);
        }
    }
}
