#include "common.h"
struct Prm { char pad[0x2C]; s32 id; char pad2[4]; };
struct S { char pad[0x19C]; s32 id; f32 lim; void* obj; f32 acc; };
extern "C" void func_00265C10(Prm* p, s32 n, u32 k, void* q);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* GimEvilBox_Construct(void* m, Prm* p);
extern "C" s32 func_004D07C0(void* o);
extern "C" void func_004D07D0(void* o);
extern "C" void func_004CDFC0(S* s, f32 dt) {
    if (s->obj == 0) {
        Prm p;
        func_00265C10(&p, 0x34, 0x1003001A, (char*)s + 0xC0);
        p.id = s->id;
        void* m = func_000D6BD0(0x270);
        if (m) m = GimEvilBox_Construct(m, &p);
        s->obj = m;
    }
    if (func_004D07C0(s->obj) == 0) return;
    s->acc += dt;
    if (s->acc >= s->lim) {
        s->acc = 0.0f;
        func_004D07D0(s->obj);
    }
}
