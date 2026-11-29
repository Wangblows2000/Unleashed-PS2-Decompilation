#include "common.h"
extern "C" s32 func_00119AD0(s32 x);
extern "C" void func_002C2510(void* self);
extern "C" void func_002C2570(void* self, s32 flags);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C1FC0(s32 a, s32 b, s32 c);
extern "C" void func_002C0BE0(s32 a, s32 b, s32 c);
struct UnkS117 { s32 p0; s32 p4; s32 unk8; };
extern "C" UnkS117* D_00873264;
extern "C" u8 D_00874A00[];
extern "C" s8 D_00872C2C;
extern "C" u8 D_00890BF8[];
inline UnkS117* s117_get() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            __register_global_object(D_00874A00, (void*)func_002C2570, D_00890BF8);
            D_00872C2C = 1;
        }
        D_00873264 = (UnkS117*)D_00874A00;
    }
    return D_00873264;
}
struct S117Obj { char pad[0xA040]; s32 state; };
extern "C" s32 func_00371300(S117Obj* self, s32 id) {
    if (func_00119AD0(id) == 1) {
        if (self->state != 1) {
            func_002C1FC0(s117_get()->unk8, 9, 0);
            self->state = 0;
            func_002C0BE0(s117_get()->unk8, 0x43, 0);
            self->state = 1;
        }
        return 0;
    }
    return -1;
}
