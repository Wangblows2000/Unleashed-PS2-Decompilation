#include "common.h"
class CVector_ENM_NIGH { public: f32 x, y, z; virtual ~CVector_ENM_NIGH() {} };
extern "C" CVector_ENM_NIGH func_008D2A00(void* a, void* b);
extern "C" f32 func_001F93A0(CVector_ENM_NIGH* v);
struct Elem {
    u8 state;
    char pad[0xF];
    char a[0x10];
    char b[0x70];
    bool active() { return state != 0; }
    f32 dist() {
        if (state == 0) return 0.0f;
        CVector_ENM_NIGH t = func_008D2A00(b, a);
        return func_001F93A0(&t);
    }
};
struct S {
    char pad[0x238];
    f32 range;
    char pad1[0x250 - 0x23C];
    Elem e[32];
};
extern "C" void func_00937240(S* s) {
    for (int i = 0; i < 32; i++) {
        s32 a = s->e[i].active();
        if (a) {
            if (s->e[i].dist() > s->range) s->e[i].state = 2;
        }
    }
}
