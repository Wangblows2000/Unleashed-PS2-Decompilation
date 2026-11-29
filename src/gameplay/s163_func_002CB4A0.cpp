#include "common.h"
class UnkVirt_002CB4A0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual int v7(); int a4; u8* p8; };
extern "C" int func_002CB4A0(UnkVirt_002CB4A0* s) {
    int r;
    if (s->v7() == -1) r = -1;
    else r = *s->p8++;
    return r;
}
