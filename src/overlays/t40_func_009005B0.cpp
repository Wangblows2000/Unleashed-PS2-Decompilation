#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
struct V4 { f32 x, y, z, w; };
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_00900440(void* s);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& a);
extern "C" void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
extern "C" V4 func_001F8E60(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b, const CVector_ENM_NIGH& c);
struct O_009005B0 {
    u8 p0[0x520]; CVector_ENM_NIGH u520; V4 u530; u8 p1[0x6A0 - 0x540];
    CVector_ENM_NIGH u6a0; CVector_ENM_NIGH u6b0; CVector_ENM_NIGH u6c0; CVector_ENM_NIGH u6d0; CVector_ENM_NIGH u6e0; CVector_ENM_NIGH u6f0;
};
extern "C" void func_009005B0(O_009005B0* s) {
    func_008D0250(s->u6a0, s->u6b0);
    func_008D0250(s->u6b0, func_00900440(s));
    func_008D0250(s->u6d0, s->u6c0);
    func_008D0250(s->u6f0, s->u6e0);
    func_008D0250(s->u6e0, func_008D2A00(s->u6b0, s->u520));
    func_008D0250(s->u6e0, func_001F93C0(s->u6e0));
    func_001F94D0(&s->u6e0, 2.0f);
    func_008D0250(s->u6c0, func_008D1D10(s->u6e0, s->u6d0));
    func_008D0250(s->u6c0, func_001F93C0(s->u6c0));
    func_001F94D0(&s->u6c0, 15.0f);
    if (s->u6c0.y > 2.0f) {
        s->u6c0.y = 2.0f;
    } else if (s->u6c0.y < -2.0f) {
        s->u6c0.y = -2.0f;
    }
    {
        const V4& r = func_001F8E60(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), s->u6c0, CVector_ENM_NIGH(0.0f, 1.0f, 0.0f));
        s->u530 = r;
    }
}
