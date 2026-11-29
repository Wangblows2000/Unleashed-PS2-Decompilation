#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M40 { f32 m[16]; };
class O {
public:
    u8 p0[0x210];
    u8 state;
    void func_0040A080();
    void func_0040A1B0();
    void func_0040A310();
    void func_0040A440();
};
typedef void (O::*PM)();
extern "C" char D_007F6E20[];
extern "C" void func_003D7DF0(void*, void*, M40*, void*);
extern "C" void* func_001090D0(O*, int);
extern "C" void* func_00109540(O*, int);
extern "C" void func_002152F0(void*, M40*);
extern "C" C_0084A2C0 func_00409620(int);
extern "C" void func_001FA0B0(M40*, const C_0084A2C0&);
extern "C" void func_001FE260(void*, M40*);
extern "C" void func_0040ABD0(O*);
extern "C" void func_00409F20(O* s) {
    PM tab[4] = { &O::func_0040A080, &O::func_0040A1B0, &O::func_0040A310, &O::func_0040A440 };
    M40 m;
    (s->*tab[s->state])();
    func_003D7DF0(s->p0 + 0x1AC, D_007F6E20, &m, s->p0 + 0xC0);
    func_002152F0(func_001090D0(s, 0), &m);
    func_001FA0B0(&m, func_00409620(*(int*)(s->p0 + 0x19C)));
    func_001FE260(func_00109540(s, 0), &m);
    func_0040ABD0(s);
}
