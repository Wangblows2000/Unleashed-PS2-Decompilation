#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_008621F8(const C_008621F8& o);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F9760(C_008621F8* d, const C_008621F8* s);
inline C_008621F8::C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
struct M { u8 b[0x40]; };
struct Pl { u8 pad0[0xD0]; C_008621F8 pos; };
extern "C" Pl* D_00872F48;
extern "C" M func_008D1230(void* self, f32 f);
extern "C" C_008621F8 func_001F9D00(const M& m);
extern "C" C_008621F8 func_001F9C80(void* p);
extern "C" C_008621F8 func_001FA620(void* p, const C_008621F8& v);
extern "C" C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_001F93C0(C_008621F8 v);
extern "C" C_008621F8 func_001F9310(const C_008621F8& a, const C_008621F8& b);
extern "C" f32 func_001F9300(const C_008621F8& a, const C_008621F8& b);
extern "C" bool func_008D14C0(char* self, f32 w) {
    if (w < 0.0f) {
        return true;
    }
    C_008621F8 pos(D_00872F48->pos);
    pos.y += 1.0f;
    const M& ma = func_008D1230(self, 0.0f);
    C_008621F8 c = func_001F9D00(func_008D1230(self, 0.0f));
    C_008621F8 ax = func_001F9C80(self + 0x4D0);
    C_008621F8 r = func_008D0870(c, func_001FA620(self + 0x4D0, C_008621F8(0.0f, w / 2.0f, 1.0f)));
    C_008621F8 l = func_008D0870(c, func_001FA620(self + 0x4D0, C_008621F8(0.0f, -w / 2.0f, 1.0f)));
    C_008621F8 dr = func_001F93C0(C_008621F8(func_008D0AE0(pos, r)));
    C_008621F8 dl = func_001F93C0(C_008621F8(func_008D0AE0(pos, l)));
    C_008621F8 dc = func_001F93C0(C_008621F8(func_008D0AE0(pos, c)));
    C_008621F8 xr = func_001F9310(ax, dr);
    C_008621F8 xl = func_001F9310(ax, dl);
    return func_001F9300(xr, xl) < 0.0f;
}
