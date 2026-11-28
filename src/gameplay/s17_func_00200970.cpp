#include "common.h"
class CC_001FB490 { public: virtual void v0() {} CC_001FB490(void* a, int b, int c); };
extern "C" void func_00201C40(void* self, void* p);
extern "C" char* func_001FBBF0(void* self);
class C_0084F630 : public CC_001FB490 {
public:
    virtual void v0() {}
    C_0084F630(void* a, void* p, int b, int c);
};
C_0084F630::C_0084F630(void* a, void* p, int b, int c) : CC_001FB490(a, b, c) {
    func_00201C40(this, p);
    char* s = (char*)p;
    if (*(u32*)s & 1) s = *(char**)(s + 8);
    else s = s + 1;
    *(char**)(func_001FBBF0(this) + 0x70) = s;
}
