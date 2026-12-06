#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct M { u8 b[0x40]; };
struct Pl { u8 pad0[0xD0]; CVector_ENM_DAY pos; };
extern "C" Pl* D_00872F48;
extern "C" M func_008D1230(void* self, f32 f);
extern "C" CVector_ENM_DAY func_001F9D00(const M& m);
extern "C" CVector_ENM_DAY func_001F9C80(void* p);
extern "C" CVector_ENM_DAY func_001FA620(void* p, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_001F93C0(CVector_ENM_DAY v);
extern "C" CVector_ENM_DAY func_001F9310(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" f32 func_001F9300(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" bool func_008D14C0(char* self, f32 w) {
    if (w < 0.0f) {
        return true;
    }
    CVector_ENM_DAY pos(D_00872F48->pos);
    pos.y += 1.0f;
    const M& ma = func_008D1230(self, 0.0f);
    CVector_ENM_DAY c = func_001F9D00(func_008D1230(self, 0.0f));
    CVector_ENM_DAY ax = func_001F9C80(self + 0x4D0);
    CVector_ENM_DAY r = func_008D0870(c, func_001FA620(self + 0x4D0, CVector_ENM_DAY(0.0f, w / 2.0f, 1.0f)));
    CVector_ENM_DAY l = func_008D0870(c, func_001FA620(self + 0x4D0, CVector_ENM_DAY(0.0f, -w / 2.0f, 1.0f)));
    CVector_ENM_DAY dr = func_001F93C0(CVector_ENM_DAY(func_008D0AE0(pos, r)));
    CVector_ENM_DAY dl = func_001F93C0(CVector_ENM_DAY(func_008D0AE0(pos, l)));
    CVector_ENM_DAY dc = func_001F93C0(CVector_ENM_DAY(func_008D0AE0(pos, c)));
    CVector_ENM_DAY xr = func_001F9310(ax, dr);
    CVector_ENM_DAY xl = func_001F9310(ax, dl);
    return func_001F9300(xr, xl) < 0.0f;
}
