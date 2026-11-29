#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_002C7090(void* p);
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_00539F80(void* obj, void (*d)(void*), void* chain);
class UnkVirt_002C6CB0 {
public:
    char pad[8];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(s32 id);
};
struct Q { char pad[0x1A8]; UnkVirt_002C6CB0* r; char pad2[0x1B8 - 0x1AC]; void* tab[1]; };
struct Mgr { char pad[8]; Q* q; };
extern "C" Mgr* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00885A90[];
static inline Mgr* inst() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00885A90);
            D_00872C2C = 1;
        }
        D_00873264 = (Mgr*)D_00874A00;
    }
    return D_00873264;
}
struct CD_000E45D0 { char pad[0x1C]; virtual ~CD_000E45D0(); };
class C_00852DB0 : public CD_000E45D0 {
public:
    char pad2[4];
    s32 id;
    virtual ~C_00852DB0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
C_00852DB0::~C_00852DB0() {
    func_002C7090(this);
    UnkVirt_002C6CB0* r = inst()->q->r;
    if (r) r->v10(id);
    if (inst()->q->tab[id] == this) inst()->q->tab[id] = 0;
}
