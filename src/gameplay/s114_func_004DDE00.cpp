#include "common.h"
class UnkVirt_004DDE00 { public: virtual void v0(); virtual void v1(); virtual void v2(void*); };
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_0067EB10(void*, void*, int);
extern "C" int func_00681AF0(void*);
extern "C" int func_00681DD8(void*, void*, int);
extern char D_00805B80[];
extern "C" void func_004DDE00(char* self, char* a) {
    char buf[0x80];
    char* nm = D_00805B80;
    int i;
    void* r;
    int n;
    r = 0;
    n = *(s32*)(a + 0x1C);
    i = 0;
    goto test;
body:
    func_0067EB10(buf, *(void**)(func_000FDA10(a, i) + 8), 0x80);
    if (func_00681DD8(nm, buf + (func_00681AF0(buf) - 3), 3) == 0) {
        r = *(void**)(func_000FDA10(a, i) + 0x14);
        goto done;
    }
    i++;
test:
    if (i < n) goto body;
done:
    if (r) (*(UnkVirt_004DDE00**)(self + 0x5C))->v2(r);
}
