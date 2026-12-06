#include "common.h"
class CVector;
extern "C" void func_001F9760(CVector* d, const CVector* s);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" CVector func_003ECCF0(char* in) {
    CVector t(*(f32*)(in + 8), 0.0f, *(f32*)(in + 0xC));
    return t;
}
