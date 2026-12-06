#include "common.h"
class CVector;
extern "C" void func_001F9760(CVector* d, const CVector* s);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct Opt { u8 valid; char pad[0xF]; CVector v; };
extern "C" CVector D_007C2DD0;
extern "C" CVector func_0043CCC0(const Opt* o) {
    if (o->valid) return o->v;
    return D_007C2DD0;
}
