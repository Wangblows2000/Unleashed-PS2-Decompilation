#include "common.h"
class UnkVirt_00440080 {
public:
    virtual void v0();
    virtual u32 v1();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual f32 v8();
    virtual void v9();
    virtual f32 v10(u32 n);
    virtual void v11(); virtual void v12();
    virtual void v13(u32 n, f32 t, void* a, void* b, void* c);
};
struct X { char p[0x80]; s32 m80; char p84[4]; UnkVirt_00440080* m88; char p8C[4]; s32 m90; char p94[4]; UnkVirt_00440080* m98; };
extern "C" {
void* func_00170A40(void* p);
X* func_001E6A40(void* p);
}
extern "C" void func_00440080(void* o, f32* out, void* a, void* b, void* c) {
    X* x = func_001E6A40(func_00170A40(o));
    f32 t;
    u32 half;
    bool useB;
    if (x->m80 == x->m90) {
        f32 ta = x->m88->v8();
        f32 tb = x->m98->v8();
        if (ta < tb) {
            t = ta + (tb - ta) / 2.0f;
            half = x->m88->v1() >> 1;
            useB = false;
        } else {
            UnkVirt_00440080* p = x->m88;
            f32 e = p->v10(p->v1() >> 1);
            t = ta + ((tb + e) - ta) / 2.0f;
            if (t > e) {
                t = t - e;
                half = x->m98->v1() >> 1;
                useB = true;
            } else {
                half = x->m88->v1() >> 1;
                useB = false;
            }
        }
    } else {
        f32 ta = x->m88->v8();
        f32 tb = x->m98->v8();
        UnkVirt_00440080* p = x->m88;
        f32 e = p->v10(p->v1() >> 1);
        t = ta + (tb + (e - ta)) / 2.0f;
        if (t > e) {
            t = t - e;
            half = x->m98->v1() >> 1;
            useB = true;
        } else {
            half = x->m88->v1() >> 1;
            useB = false;
        }
    }
    (useB ? x->m98 : x->m88)->v13(half, t, a, b, c);
    *out = t;
}
