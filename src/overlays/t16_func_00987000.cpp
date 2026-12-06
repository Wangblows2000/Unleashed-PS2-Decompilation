#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
struct Nd { Nd* prev; Nd* next; };
struct It { Nd* p; It(Nd* q) : p(q) {} It(const It& o) : p(o.p) {} };
struct L;
extern "C" void func_00995170(L* l);
extern "C" It func_009950D0(L* l, It a, It b);
struct L {
    s32 a; Nd n;
    L() { func_00995170(this); }
    ~L() { func_009950D0(this, It(n.next), It(&n)); }
};
extern "C" f32 func_001F94F0(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
struct E { u8 p[0xD40]; CVector_PHOENIX c; f32 d50; f32 d54; };
struct T16O7000 {
    u8 p0[0xA04]; s32 ua04; u8 p1[0xA70 - 0xA08]; s32 ua70; u8 p2[0xA88 - 0xA74]; s32 ua88;
    u8 p3[0xB50 - 0xA8C]; CVector_PHOENIX ub50; u8 p4[0xD40 - 0xB60]; u8 ed40[0xC0];
};
extern "C" s32 func_00987000(T16O7000* s) {
    L l;
    for (s32 i = 0; i < 6; i++) {
        E* e = (E*)((char*)s + (i << 5));
        f32 d = func_001F94F0(s->ub50, e->c);
        f32 r = e->d50;
        if (s->ua70 == i - 3 && (s->ua04 == 3 || s->ua88 == 0)) r += 7.5f;
        if (d < r) {
            f32 lo = e->c.y - 1.0f;
            f32 hi = e->c.y + e->d54;
            f32 v = s->ub50.y;
            if (v >= lo && v <= hi) return i;
        }
    }
    return -1;
}
