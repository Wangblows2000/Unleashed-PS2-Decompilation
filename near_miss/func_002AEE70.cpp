// near miss: 45/82 words, collected from session-12 Phase 4 worker drafts
#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" f32 func_001F94F0(const C_0084A2C0*, const C_0084A2C0*);
struct O_2AEE70 {
    char pad0[0x60];
    C_0084A2C0 pos;
    char pad70[0x110 - 0x70];
    f32 u110;
    bool inRange(f32 y, f32 h) {
        if (y <= pos.y + h && !(y < pos.y - h)) return true;
        return false;
    }
    bool near(const C_0084A2C0& p, f32 a) {
        C_0084A2C0 q(pos);
        f32 d = func_001F94F0(&q, &p);
        if (a == 0.0f) a = u110;
        return d <= a;
    }
};
extern "C" s32 func_002AEC70(O_2AEE70*, C_0084A2C0*, f32);
extern "C" bool func_002AEE70(O_2AEE70* o, const C_0084A2C0* v, f32 a, f32 b, f32 c) {
    if (o->inRange(v->y, c / 2.0f)) {
        C_0084A2C0 p(*v);
        p.y = o->pos.y;
        if (o->near(p, a) && func_002AEC70(o, &p, b)) return true;
        return false;
    }
    return false;
}
