#include "common.h"
class CPadAttachBase {
public:
    char pad[0x114];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(CPadAttachBase*, void*, int);
    virtual void v7(CPadAttachBase*);
};
struct En { char pad[0xC]; int mask; char pad2[0xC]; };
struct H { char pad[8]; En* arr; };
extern "C" void func_000E28F0(CPadAttachBase* s, H* h, char* o, int idx) {
    En* e = &h->arr[idx];
    if (((u8)o[0xE9]) & e->mask) s->v6(s, e, 7);
    else s->v7(s);
}
