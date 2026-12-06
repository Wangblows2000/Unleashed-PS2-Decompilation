#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct P3 { f32 x, y, z; };
struct O { u8 p0[0x1C0]; u8 b1C0; u8 p1C1[0x1D4 - 0x1C1]; s32 u1D4; u8 p1D8[8]; P3 a, b, c; f32 f204; u8 p208[0x228 - 0x208]; s32 u228; };
extern "C" P3 func_001F97A0(const CVector& v);
extern "C" void func_00298C10(O* o);
extern "C" void func_002988E0(O* o) {
    o->b1C0 = 0;
    o->u1D4 = 0;
    o->a = func_001F97A0(CVector(0.0f, 0.0f, 0.0f));
    o->b = func_001F97A0(CVector(0.0f, 1.0f, 0.0f));
    o->c = func_001F97A0(CVector(0.0f, 0.0f, 1.0f));
    o->f204 = -1.0f;
    func_00298C10(o);
    o->u228 = 0;
}
