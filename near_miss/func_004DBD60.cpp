// near miss: 60/79, vector-init store vs a0 move order after D_0087398C reset
#include "common.h"
struct Ent { s32 a; s32 b; };
struct Blk { Ent e[5]; };
struct Data {
    char pad[0xDC];
    u32 count;
    u32 nblk;
    Blk blk[1];
};
struct DataF { char pad[0x198]; f32 f198; f32 f19C; };
extern "C" void* func_00164070(void*);
extern "C" void* func_0018A420(void*);
extern "C" void func_0018A3D0(void*, f32, f32);
extern "C" void func_00185AB0(void*, f32);
extern "C" void func_0027D0E0(void*, void*);
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D71D0(void* v, s32* pos, s32 n, const s32* val);
extern "C" u32 D_0087398C;
struct Vec {
    s32 cap; u32 size; s32* data;
    Vec() : cap(0), size(0), data(0) {}
    ~Vec() { if (data) func_000D6BF0(data); }
    void push(const s32& v) { func_000D71D0(this, data + size, 1, &v); }
};
struct Prm { f32 f; Vec v; };
struct Self { char pad[0x5C]; s32 f5C; s32 f60; };
extern "C" void func_004DBD60(Self* self) {
    u32 i;
    void* o = func_00164070(func_00164070(self));
    func_0018A3D0(o, ((DataF*)func_00164070(self))->f198, -1.0f);
    self->f60 = 0;
    Data* dd = (Data*)func_00164070(self);
    if (D_0087398C >= dd->nblk) D_0087398C = 0;
    Prm prm;
    prm.f = ((DataF*)func_00164070(self))->f19C;
    i = 0;
    do {
        Data* d = (Data*)func_00164070(self);
        prm.v.push(d->blk[D_0087398C].e[i].a);
        u32 c = ((Data*)func_00164070(self))->count;
        i++;
        if (!(i < c)) break;
    } while (1);
    func_0027D0E0(func_0018A420(o), &prm);
    func_00185AB0(o, -1.0f);
    self->f5C = 0;
}
