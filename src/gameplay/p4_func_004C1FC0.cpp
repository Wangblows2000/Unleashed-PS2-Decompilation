#include "common.h"
struct Inner {
    char pad[0xD0];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    bool Test() {
        if (b2 || b1) return true;
        return false;
    }
};
struct Outer { char pad[4]; Inner* p; };
extern "C" void func_004C1890(Inner* p);
extern "C" void func_004C1DB0(Inner* p);
extern "C" void func_004C1E60(Inner* p);
extern "C" void func_004C1FC0(Outer* o) {
    func_004C1E60(o->p);
    if (!o->p->Test()) {
        func_004C1890(o->p);
        func_004C1DB0(o->p);
    }
}
