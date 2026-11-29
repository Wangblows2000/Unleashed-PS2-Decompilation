#include "common.h"
class UnkVirt_00475160 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(s32 a, s32 b, s32 c, f32 d); };
class S : public UnkVirt_00475160 { public: char pad2[0x364 - 0x20]; f32 f364; char pad3[0x55C - 0x368]; s32 n55C; f32 f560; };
extern "C" void func_00474BE0(S* s, s32 n);
extern "C" void func_00475160(S* self) {
    if (self->n55C < 4) {
        self->n55C = 4;
        self->v26(0x12, 0, 0, 0.2f);
        self->f364 = 1.0f;
        self->f560 = 120.0f;
        func_00474BE0(self, 1);
    }
}
