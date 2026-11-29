#include "common.h"
extern "C" char D_007ACE00[];
extern "C" char D_007ACE20[];
extern "C" char D_007ACE68[];
class UnkVirt_0015C8A0 {
public:
    virtual void v0();
    virtual void write(void* p, s32 n);
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual s32 ok();
};
extern "C" s32 func_001199F0(void* L, s32 i, UnkVirt_0015C8A0** out, u32 tag);
extern "C" s32 func_0011AB80(void* L, const char* s);
extern "C" void func_00119170(void* L, s32 i, s32* out);
extern "C" void func_001191F0(void* L, s32 i, f32* out);
extern "C" double func_00688688(f32 f);
extern "C" s32 func_0015C8A0(void* L) {
    UnkVirt_0015C8A0* s = 0;
    if (func_001199F0(L, 1, &s, 0x80000000) < 0) return func_0011AB80(L, D_007ACE00);
    if (!s->ok()) return func_0011AB80(L, D_007ACE20);
    s32 type;
    func_00119170(L, 3, &type);
    s32 v;
    f32 fv;
    switch (type) {
    case 'l': {
        func_00119170(L, 2, &v);
        s32 x = v;
        s->write(&x, 4);
        break;
    }
    case 'i': {
        func_00119170(L, 2, &v);
        s32 x = v;
        s->write(&x, 4);
        break;
    }
    case 's': {
        func_00119170(L, 2, &v);
        s16 x = v;
        s->write(&x, 2);
        break;
    }
    case 'w': {
        func_00119170(L, 2, &v);
        u16 x = v;
        s->write(&x, 2);
        break;
    }
    case 'c': {
        func_00119170(L, 2, &v);
        s8 x = v;
        s->write(&x, 1);
        break;
    }
    case 'b': {
        func_00119170(L, 2, &v);
        u8 x = v;
        s->write(&x, 1);
        break;
    }
    case 'f': {
        func_001191F0(L, 2, &fv);
        f32 x = fv;
        s->write(&x, 4);
        break;
    }
    case 'd': {
        func_001191F0(L, 2, &fv);
        double x = func_00688688(fv);
        s->write(&x, 8);
        break;
    }
    default:
        return func_0011AB80(L, D_007ACE68);
    }
    return 0;
}
