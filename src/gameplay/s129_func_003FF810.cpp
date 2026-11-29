#include "common.h"
extern "C" f32 func_001F7E30();
extern "C" void func_003D8670(void* a, f32 f);
class O {
public:
    char pad[0x229]; u8 idx;
    void func_003FF960(); void func_003FF9C0(); void func_003FFA00();
    void func_003FFA90(); void func_003FFAD0(); void func_003FFB40();
};
typedef void (O::*PM)();
struct Tbl {
    PM p[6];
    Tbl() { char* q = (char*)this; int n = 0x48; if (q) { do { *q++ = 0; } while (--n); } }
};
extern "C" void func_003FF810(O* self) {
    Tbl t;
    t.p[0] = &O::func_003FF960;
    t.p[1] = &O::func_003FF9C0;
    t.p[2] = &O::func_003FFA00;
    t.p[3] = &O::func_003FFA90;
    t.p[4] = &O::func_003FFAD0;
    t.p[5] = &O::func_003FFB40;
    (self->*t.p[self->idx])();
    func_003D8670((char*)self + 0x218, 4.0f * func_001F7E30());
}
