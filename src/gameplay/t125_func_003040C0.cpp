#include "common.h"
class UnkVirt_003040C0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7();
    virtual s32 has(s32 key);
};
extern "C" s32 D_00873310;
extern "C" void func_00201CB0(UnkVirt_003040C0* s, s32 key, void* out);
struct Obj {
    s32 k[11];
    s32 n2C; s32 n30; s32 n34; s32 b38; s32 b3C; s32 b40; s32 b44; s32 b48; s32 n4C; s32 b50; s32 n54;
};
extern "C" s32 func_003040C0(Obj* self, UnkVirt_003040C0* s) {
    s32 t = 0;
    s32 r = 0;
    if (s->has(self->k[0])) { func_00201CB0(s, self->k[0], &self->n2C); r = 1; }
    if (s->has(self->k[1])) { func_00201CB0(s, self->k[1], &self->n30); r = 1; }
    if (s->has(self->k[2])) {
        func_00201CB0(s, self->k[2], &self->n34);
        r = 1;
        if (!self->n34) self->n34 = D_00873310;
    }
    if (s->has(self->k[3])) { func_00201CB0(s, self->k[3], &t); r = 1; self->b38 = (t == 0); }
    if (s->has(self->k[4])) { func_00201CB0(s, self->k[4], &t); r = 1; self->b3C = (t == 0); }
    if (s->has(self->k[5])) { func_00201CB0(s, self->k[5], &t); r = 1; self->b40 = (t != 0); }
    if (s->has(self->k[6])) { func_00201CB0(s, self->k[6], &t); r = 1; self->b44 = (t != 0); }
    if (s->has(self->k[7])) { func_00201CB0(s, self->k[7], &t); r = 1; self->b48 = (t != 0); }
    if (s->has(self->k[8])) { func_00201CB0(s, self->k[8], &self->n4C); r = 1; }
    if (s->has(self->k[9])) { func_00201CB0(s, self->k[9], &t); r = 1; self->b50 = (t != 0); }
    if (s->has(self->k[10])) { func_00201CB0(s, self->k[10], &self->n54); r = 1; }
    return r;
}
