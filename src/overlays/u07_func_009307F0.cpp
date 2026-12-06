#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
extern "C" CVector_ENM_DAY D_00945DD0[];
extern "C" CVector_ENM_DAY D_00945D80[];
struct S9307F0 { u8 p0[0xD0]; s32 uD0; u8 pD4[4]; s32 uD8; };
extern "C" CVector_ENM_DAY func_009307F0(S9307F0* s, s32 i) {
    s32 v = s->uD0 != 0;
    if (!v) v = s->uD8 != 0;
    u8 b = v;
    CVector_ENM_DAY* t = b ? D_00945DD0 : D_00945D80;
    return t[i];
}
