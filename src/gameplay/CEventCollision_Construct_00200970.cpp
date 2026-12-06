#include "common.h"
class CC_CPhantomUnit_2 { public: virtual void v0() {} CC_CPhantomUnit_2(void* a, int b, int c); };
extern "C" void func_00201C40(void* self, void* p);
extern "C" char* func_001FBBF0(void* self);
class CEventCollision : public CC_CPhantomUnit_2 {
public:
    virtual void v0() {}
    CEventCollision(void* a, void* p, int b, int c);
};
CEventCollision::CEventCollision(void* a, void* p, int b, int c) : CC_CPhantomUnit_2(a, b, c) {
    func_00201C40(this, p);
    char* s = (char*)p;
    if (*(u32*)s & 1) s = *(char**)(s + 8);
    else s = s + 1;
    *(char**)(func_001FBBF0(this) + 0x70) = s;
}
