#include "common.h"
class UnkVirt_004F6420 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual int v9(void*, void*, void*);
};
extern "C" void func_004F6930(void*);
extern "C" int func_004F6420(UnkVirt_004F6420* self, char* a, char* b) {
    int i = 0;
    char* p = *(char**)(a + 4);
    char* q = *(char**)(b + 4);
    int bad = 0;
    goto test;
body:
    if (self->v9(p, q, b) < 0) bad = 1;
    p += 0x50;
    q += 0x14;
    i++;
test:
    if (i < *(int*)b) goto body;
    func_004F6930(self);
    return bad ? -1 : 1;
}
