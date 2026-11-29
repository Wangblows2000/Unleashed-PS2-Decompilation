#include "common.h"
extern "C" int func_00680488(void);
extern "C" void func_0027D730(void* p);
extern "C" void func_0027D4F0(void* self, s32 v, s32 z);
extern "C" s32 D_0075E240[];
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_0027D290 {
public:
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8)
    virtual void v36(s32 a);
};
struct S27D290 {
    char pad0[0x26];
    u8 b26;
    u8 b27;
    char pad28[0x30 - 0x28];
    UnkVirt_0027D290* obj;
    f32 f34;
    char pad38[0x3C - 0x38];
    u32 count;
    s32* arr;
    f32 f44;
    char ex48[0x54 - 0x48];
    s32 n54;
};
extern "C" void func_0027D290(S27D290* self) {
    func_0027D730(self->ex48);
    for (u32 i = 0; i < self->count; i++) {
        if (self->arr[i] == 3) {
            self->arr[i] = func_00680488() & 3;
        } else if (self->arr[i] == 2) {
            self->arr[i] = (func_00680488() & 1) + 2;
        }
        self->arr[i] = D_0075E240[self->arr[i]];
    }
    self->f44 = self->f34;
    self->n54 = 0;
    self->b26 = 0;
    self->b27 = 0;
    func_0027D4F0(self, self->arr[self->n54], 0);
    self->obj->v36(0x12);
}
