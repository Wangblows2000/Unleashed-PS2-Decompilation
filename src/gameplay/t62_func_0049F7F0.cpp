#include "common.h"
#define V(n) virtual void v##n();
#define V10(n) V(n##0) V(n##1) V(n##2) V(n##3) V(n##4) V(n##5) V(n##6) V(n##7) V(n##8) V(n##9)
class UnkVirt_0049F7F0 {
public:
    V10() V10(1) V10(2) V10(3) V(40) V(41) V(42) V(43) V(44) V(45) V(46) V(47)
    virtual void v48();
    char pad4[0x12C3 - 4];
    bool b12C3;
    bool b12C4;
    char pad12C5[0x12CC - 0x12C5];
    f32 f12CC;
    char pad12D0[0x13D8 - 0x12D0];
    f32 f13D8;
    char pad13DC[0x14D4 - 0x13DC];
    s32 i14D4;
};
extern "C" void func_001DA840(UnkVirt_0049F7F0* s, s32 n);
extern "C" void func_0049F7F0(UnkVirt_0049F7F0* s, f32 dt) {
    bool c = s->b12C3 && s->b12C4;
    if (!c) {
        s->f12CC = 0.0f;
        return;
    }
    s32 n = 0;
    s->f12CC += dt;
    while (s->f12CC >= s->f13D8) {
        n++;
        s->f12CC -= s->f13D8;
    }
    if (n != 0) {
        s->i14D4 = 0;
        func_001DA840(s, -n);
        s->v48();
    }
}
