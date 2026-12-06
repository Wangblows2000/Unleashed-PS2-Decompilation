// near miss: 45/63, loop back-edge bnel vs bnez with a1 in delay slot
#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct S4497F0;
extern "C" void* func_001090D0(S4497F0*, u32);
struct S4497F0 {
    void* Get(u32 i) { return func_001090D0(this, i); }
    char pad0[4];
    u16 m4;
    char pad6[0x170 - 6];
    u32 m170;
    f32 m174;
    char pad178[0x198 - 0x178];
    char* m198;
};
extern "C" void func_00214DA0(void*, void*);
extern "C" void func_004497F0(S4497F0* s, f32 dt) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    s->m174 -= dt;
    if (s->m174 <= 0.0f) {
        s->m4 |= 1;
        return;
    }
    for (u32 i = 0; i < s->m170; i++) {
        func_00214DA0(s->Get(i), s->m198 + (i << 6));
    }
}
