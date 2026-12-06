#include "common.h"
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90(void*, s32);
extern "C" void* func_00539F80(void* obj, void* dtor, void* node);
extern "C" void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_00877260[];
static inline void* Mgr() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00877260);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
struct Obj;
class UnkVirt_000D2B00 {
public:
    char pad[0x18];
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(Obj* o);
    virtual void v4(Obj* o);
};
struct Obj {
    char pad0[8];
    s32 w8;
    char padC[8];
    UnkVirt_000D2B00* p14;
};
extern "C" UnkVirt_000D2B00* func_000D3110(void* m, s32 key);
static inline bool attach(Obj* o, UnkVirt_000D2B00* p, s32 v) {
    if (o->p14) o->p14->v4(o);
    if (p) {
        o->w8 = v;
        p->v3(o);
        return true;
    }
    return false;
}
extern "C" bool func_000D2B00(Obj* o, s32 key, s32 v) {
    UnkVirt_000D2B00* p = func_000D3110(Mgr(), key);
    if (p) return attach(o, p, v);
    return false;
}
