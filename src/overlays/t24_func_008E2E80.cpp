#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_00948650[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948650);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1*)D_009481A0;
    }
    return D_00873264;
}
struct V8E2E80 { f32 v[3]; };
struct O8E2E80 {
    u8 pad0[0x520];
    u8 unk520[0xB04 - 0x520];
    s32 unkB04;
    s32 unkB08;
};
extern "C" V8E2E80 func_001F97A0(void* a);
extern "C" s32 func_002C5D30(s32 id, V8E2E80* p, s32 a, s32 b, f32 f);
extern "C" void func_008E2E80(O8E2E80* self, s32 state) {
    V8E2E80 p;
    p = func_001F97A0(self->unk520);
    if (self->unkB04 == state) return;
    self->unkB04 = state;
    s32 id = self->unkB08;
    if (id != -1) {
        Mgr1* m = GetMgr1();
        if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
        self->unkB08 = -1;
    }
    switch (self->unkB04) {
    case 0:
        self->unkB08 = -1;
        break;
    case 1:
        self->unkB08 = func_002C5D30(0x12BAE, &p, 0, 0, 300.0f);
        break;
    case 2:
        self->unkB08 = func_002C5D30(0x2BAE, &p, 0, 0, 300.0f);
        break;
    case 3:
        self->unkB08 = func_002C5D30(0x31BAE, &p, 0, 0, 300.0f);
        break;
    }
}
