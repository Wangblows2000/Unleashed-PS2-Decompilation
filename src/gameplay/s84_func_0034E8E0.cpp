#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct O { char pad[0x60]; s32 id; };
extern "C" void* func_00175BB0();
extern "C" s32 func_00188BD0(void* p);
extern "C" s32 func_001856C0(void* p, s32 k);
extern "C" void func_0034E9C0(void* p);
extern "C" void func_00183660(void* p);
extern "C" void func_001832D0(void* p, C_0084A2C0* v);
extern "C" void func_0034E8E0(O* o) {
    void* p = func_00175BB0();
    if (o->id != -1) {
        if (func_00188BD0(p)) {
            if (func_001856C0(p, 0x35)) func_0034E9C0(o);
            func_00183660(p);
            C_0084A2C0 v(0.0f, 0.0f, 0.0f);
            func_001832D0(p, &v);
        }
    }
}
