#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct E { f32 x, y, z, w; };
extern "C" CVector func_001F9C50(E* a, int i) {
    int j = i << 4;
    E& e = *(E*)(j + (int)a);
    return CVector(e.x, e.y, e.z);
}
