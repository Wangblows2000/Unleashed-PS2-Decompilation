// near miss: 45/60, vector copy stores emitted z,y,x instead of x,y,z
#include "common.h"
struct V3_004EB800 {
    f32 x, y, z;
    V3_004EB800& operator=(const V3_004EB800& o) {
        f32 a = o.x; f32 b = o.y; f32 c = o.z;
        z = c; y = b; x = a;
        return *this;
    }
};
struct V2_004EB800 {
    f32 x, y;
};
extern V2_004EB800 D_008739A8;
extern V3_004EB800 D_008A4618;
struct S004EB800 {
    char pad0[0x514];
    V2_004EB800 from;
    V2_004EB800 to;
    f32 speed;
    f32 t;
    char pad52C[0x7B8 - 0x52C];
    V3_004EB800 prev;
    V3_004EB800 cur;
};
extern "C" void func_004E7920(S004EB800*);
extern "C" void func_004E7B50(S004EB800*, s32);
extern "C" void func_004EB800(S004EB800* s) {
    bool done;
    f32 t = s->t;
    if (!(t < 1.0f)) {
        done = true;
        D_008739A8.x = s->to.x;
        D_008739A8.y = s->to.y;
    } else {
        done = false;
        D_008739A8.x = s->from.x + t * (s->to.x - s->from.x);
        D_008739A8.y = s->from.y + t * (s->to.y - s->from.y);
        s->t = t + s->speed;
    }
    if (done) {
        s->prev = s->cur;
        s->cur = D_008A4618;
    }
    func_004E7920(s);
    func_004E7B50(s, 0);
}
