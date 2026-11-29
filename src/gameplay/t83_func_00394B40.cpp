#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct O {
    char pad0[0xC0];
    char pC0[0x1F0 - 0xC0];
    char p1F0[8];
    u8 idx;
    void func_00394C60();
    void func_00394DD0();
    void func_00394F30();
    void func_003951E0();
};
typedef void (O::*PM)();
extern "C" C_0084A2C0 func_001F9D00(const void* s);
extern "C" void func_00388EA0(void* d, const C_0084A2C0* v);
extern "C" void func_003953F0(O* o);
extern "C" void func_00394B40(O* o) {
    PM tab[4] = { &O::func_00394C60, &O::func_00394DD0, &O::func_00394F30, &O::func_003951E0 };
    (o->*tab[o->idx])();
    func_00388EA0(o->p1F0, &func_001F9D00(o->pC0));
    func_003953F0(o);
}
