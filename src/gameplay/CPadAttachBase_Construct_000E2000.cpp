#include "common.h"
extern "C" void func_000E20E0(void*);
struct Ent { u8 a; int b, c, d; };
class CPadAttachBase {
public:
    char pad[0xF8];
    int f8;
    u8 fc, fd, fe, ff; int f100;
    Ent e[1];
    CPadAttachBase();
    virtual void v0();
};
CPadAttachBase::CPadAttachBase() {
    f8 = -1;
    fc = 0; fd = 0; fe = 0;
    Ent* p = e;
    do { p->a = 0; p->b = 0; p->c = 0; p->d = 0; p++; } while ((char*)p < (char*)&e[1]);
    func_000E20E0(this);
}
