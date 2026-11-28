/*
 * func_000E1B50 -- SLUS_218.46, 0x000E1B50, 92 bytes. Names are placeholders.
 * Loop i = 0..3 calling e[i].v2(), e = elements of 0x300 bytes at self.
 * TENTATIVE: parameter type; class layout; meaning of slot 2.
 */
#include "common.h"
class B { public: char pad[0x110]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
class E : public B { public: char pad2[0x300-0x114]; };
extern "C" void func_000E1B50(void* self) {
    E* e = (E*)self;
    for (int i = 0; i < 4; i++) {
        e[i].v2();
    }
}
