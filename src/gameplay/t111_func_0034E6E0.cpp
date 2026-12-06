#include "common.h"
struct Obj { char pad[0x4AC]; void* f4AC; };
struct Self { char pad[0x60]; s32 f60; char pad64[0xC]; f32 f70; f32 f74; f32 f78; char pad7C[4]; s32 f80; };
extern "C" {
extern f32 D_00873384;
Obj* func_00175BB0(Self*);
s32 func_00188BE0(Obj*);
s32 func_00167510(void* p, s32* id, f32* f, s32 n);
f32 func_00167660(s32 id);
void CPlayerSpeedPostureExternalTakeObject_ApplyTakeOnInfoTransform(Self*);
void func_00183660(Obj*);
void func_00175AD0(Self*);
}
inline f32 getp(void* q, s32 n) {
    s32 id;
    f32 f;
    f32 k;
    if (func_00167510(q, &id, &f, n)) k = f * func_00167660(id);
    else k = D_00873384;
    return k;
}
extern "C" void func_0034E6E0(Self* self) {
    Obj* p = func_00175BB0(self);
    s32 m = func_00188BE0(p);
    self->f60 = m;
    void* q = p->f4AC;
    switch (m) {
    case 0:
        self->f70 = getp(q, 0x91);
        self->f74 = getp(q, 0x92);
        self->f78 = getp(q, 0x93);
        self->f80 = 0;
        break;
    case 1:
        self->f70 = getp(q, 0x94);
        self->f74 = getp(q, 0x95);
        self->f78 = getp(q, 0x96);
        self->f80 = 0;
        break;
    case 2:
        self->f70 = 0.0f;
        self->f74 = 0.0f;
        self->f78 = 0.0f;
        self->f80 = 3;
        break;
    case 3:
        self->f70 = 0.0f;
        self->f74 = 0.0f;
        self->f78 = 0.0f;
        self->f80 = 0;
        break;
    case 4:
    case 7:
        self->f80 = 1;
        break;
    case 5:
        self->f80 = 0;
        break;
    case 6:
        self->f80 = 0;
        break;
    }
    CPlayerSpeedPostureExternalTakeObject_ApplyTakeOnInfoTransform(self);
    func_00183660(p);
    func_00175AD0(self);
}
