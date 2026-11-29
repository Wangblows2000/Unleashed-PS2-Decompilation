#include "common.h"
struct S4239C0 {
    char pad[4];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    bool busy() { if (b1 || b2 || b3) return true; return false; }
};
extern "C" void func_00423290(S4239C0* s);
extern "C" void func_00423990(S4239C0* s);
extern "C" void func_004239C0(S4239C0* s) {
    func_00423290(s);
    if (s->busy()) return;
    if (s->b0) return;
    func_00423990(s);
}
