/* t26: ENM_NIGH 0x008F1170, 424 bytes. Cast a short ray downward from a point; on a hit snap the vector at +0xAE0 to the hit point and return 1, otherwise refresh the height at +0xAE4 when far enough above ground and return 0; roles TENTATIVE. */
#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_NIGH(const CVector_ENM_NIGH* in);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F94C0(CVector_ENM_NIGH* out);
extern "C" void func_001F9760(CVector_ENM_NIGH* out, const CVector_ENM_NIGH* in);
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const CVector_ENM_NIGH* in) { func_001F9760(this, in); }
extern "C" void* D_00872F48;
extern "C" s32 D_00872FAC;
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(s32* r, void* p);
extern "C" s32 func_00201E90(s32* r, CVector_ENM_NIGH* n, CVector_ENM_NIGH* p, CVector_ENM_NIGH* s, CVector_ENM_NIGH* e, s32 m);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008F0CC0(u8* self);
extern "C" s32 func_008F1170(u8* self, const CVector_ENM_NIGH* from) {
    s32 r;
    CVector_ENM_NIGH p;
    CVector_ENM_NIGH n;
    CVector_ENM_NIGH s(from);
    s.y += 0.5f;
    CVector_ENM_NIGH e = func_008D1D10(s, CVector_ENM_NIGH(0.0f, -3.0f, 0.0f));
    func_00201E80(&r, func_001ECFA0(D_00872F48));
    if (func_00201E90(&r, &n, &p, &s, &e, D_00872FAC)) {
        func_008D0250(self + 0xAE0, n);
    } else {
        bool b = *(f32*)(self + 0x524) - func_008F0CC0(self).y >= 2.5f;
        if (b) {
            *(f32*)(self + 0xAE4) = func_008F0CC0(self).y;
        }
        return 0;
    }
    return 1;
}
