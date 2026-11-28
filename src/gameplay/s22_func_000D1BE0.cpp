#include "common.h"
class UnkVirt_000D1BE0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual int v9(void*, void*, void*); };
struct L { int n; void* p; };
extern "C" int func_000D1BE0(UnkVirt_000D1BE0* o, L* a, L* b) {
    int i = 0;
    char* pa = (char*)a->p;
    char* pb = (char*)b->p;
    int bad = 0;
    for (; i < b->n; i++) {
        if (o->v9(pa, pb, b) < 0) bad = 1;
        pa += 0x50;
        pb += 0x14;
    }
    return bad ? -1 : 1;
}
