#include "common.h"
class UnkVirt_001904B0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int v4(); };
extern "C" void func_001FE730(void*, int);
extern "C" int func_001FF2B0(void*, int);
extern "C" int func_001904B0(void* self, UnkVirt_001904B0* o) {
    if (o) {
        int v = o->v4();
        char b[16];
        func_001FE730(b, 0x13);
        if (func_001FF2B0(b, v)) return 1;
    }
    return 0;
}
