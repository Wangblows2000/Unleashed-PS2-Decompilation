#include "common.h"
extern "C" void func_000D6BF0(void*);
class C_0084A1E0 {
public:
    char pad[0x14];
    C_0084A1E0* f14;
    virtual ~C_0084A1E0() { if (f14) { f14->v4((int)this); f14 = 0; } }
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(int);
    int f1C;
    void operator delete(void* p) { func_000D6BF0(p); }
};
class C_0084A1C0 : public C_0084A1E0 {
public:
    virtual ~C_0084A1C0();
};
C_0084A1C0::~C_0084A1C0() {
    while (f1C) v4(f1C);
}
