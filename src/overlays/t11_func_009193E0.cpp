#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_00948930[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948930);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1*)D_009481A0;
    }
    return D_00873264;
}
struct O_009193E0 {
    u8 pad0[0x2FC];
    s32 state;
    f32 f300;
    u8 pad304[0x330 - 0x304];
    s32 id;
};
extern "C" f32 func_001EC4E0();
extern "C" void func_00918B20(O_009193E0* self);
extern "C" void func_00918D60(O_009193E0* self, f32 f);
extern "C" void func_009193E0(O_009193E0* self, f32 f) {
    self->f300 += func_001EC4E0();
    switch (self->state) {
    case 0:
        func_00918B20(self);
        break;
    case 1:
        func_00918D60(self, f);
        break;
    default: {
        self->state = 2;
        s32 id = self->id;
        if (id >= 0) {
            Mgr1* m = GetMgr1();
            if (m && m->on && m->impl) func_002C5000(m->impl, id, 0x41BAE, -1);
            self->id = -1;
        }
        break;
    }
    }
}
