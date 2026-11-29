#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct E { f32 x, y, z, w; };
extern "C" C_0084A2C0 func_001F9C50(E* a, int i) {
    int j = i << 4;
    E& e = *(E*)(j + (int)a);
    return C_0084A2C0(e.x, e.y, e.z);
}
