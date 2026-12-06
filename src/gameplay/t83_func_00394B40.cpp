#include "common.h"
class CVector {
public:
    f32 x, y, z;
    virtual ~CVector() {}
};
struct O {
    char pad0[0xC0];
    char pC0[0x1F0 - 0xC0];
    char p1F0[8];
    u8 idx;
    void GimSonicBobsleigh_StateSendTakeOn();
    void func_00394DD0();
    void func_00394F30();
    void func_003951E0();
};
typedef void (O::*PM)();
extern "C" CVector func_001F9D00(const void* s);
extern "C" void func_00388EA0(void* d, const CVector* v);
extern "C" void func_003953F0(O* o);
extern "C" void func_00394B40(O* o) {
    PM tab[4] = { &O::GimSonicBobsleigh_StateSendTakeOn, &O::func_00394DD0, &O::func_00394F30, &O::func_003951E0 };
    (o->*tab[o->idx])();
    func_00388EA0(o->p1F0, &func_001F9D00(o->pC0));
    func_003953F0(o);
}
