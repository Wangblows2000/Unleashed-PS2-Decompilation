#include "common.h"
class UnkVirt_0018FB60 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int v4(); };
extern "C" void func_001FE730(void*, int);
extern "C" int func_001FF2B0(void*, int);
extern "C" int func_0018FB60(void* a, char* o) {
    UnkVirt_0018FB60* p = *(UnkVirt_0018FB60**)(o + 0x20);
    if (p) {
        int r = p->v4();
        char buf[16];
        func_001FE730(buf, 1);
        if (func_001FF2B0(buf, r)) return 1;
    }
    return 0;
}
