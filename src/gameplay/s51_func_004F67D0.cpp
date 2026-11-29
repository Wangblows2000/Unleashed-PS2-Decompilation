#include "common.h"
extern "C" void func_00280180(void*, int);
class UnkVirt_004F67D0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void*); };
extern "C" UnkVirt_004F67D0* func_0028DEE0();
class B_004F67D0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(void*);
};
class C_0085D4F0 : public B_004F67D0 {
public:
    char pad[0xC];
    void* m;
    virtual ~C_0085D4F0();
    void operator delete(void* p) { func_0028DEE0()->v4(p); }
};
C_0085D4F0::~C_0085D4F0() {
    if (m) { v7(m); m = 0; }
    func_00280180(this, 0);
}
