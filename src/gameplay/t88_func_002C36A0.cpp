#include "common.h"
extern "C" void func_000D6BF0(void* p);
class UnkVirt_002C36A0 {
public:
    char pad[8];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(s8 i);
};
class CD_000E45D0 {
public:
    char pad[0x1C];
    virtual ~CD_000E45D0();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class C_00852D80;
struct Mgr { char pad[0x1AC]; C_00852D80* a[1]; };
extern "C" void* func_000E7FB0();
extern "C" Mgr* func_000E7FA0(void* p);
inline Mgr* mgr() { return func_000E7FA0(func_000E7FB0()); }
class C_00852D80 : public CD_000E45D0 {
public:
    s8 b20;
    char pad2[0x148 - 0x21];
    s32 x148;
    virtual ~C_00852D80();
};
inline C_00852D80*& slot(Mgr* m, C_00852D80* t, s32 o) { return *(C_00852D80**)((char*)m + (t->b20 << 2) + o); }
extern "C" void func_002C3A80(C_00852D80* t, s32 f);
extern "C" UnkVirt_002C36A0* func_002C3480(C_00852D80* t);
C_00852D80::~C_00852D80() {
    func_002C3A80(this, 1);
    UnkVirt_002C36A0* p = func_002C3480(this);
    if (p) p->v10(b20);
    if (x148 == 1) {
        if (slot(mgr(), this, 0x1AC) == this) slot(mgr(), this, 0x1AC) = 0;
    } else if (x148 == 0) {
        if (slot(mgr(), this, 0x1B0) == this) slot(mgr(), this, 0x1B0) = 0;
    }
}
