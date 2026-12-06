#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~C_0084A2C0() {}
};
extern "C" s32 func_001F8160(void* p);
extern "C" s32 func_001F8300(C_0084A2C0* v, void* q);
extern "C" void func_001F8130(void* p, s32 a);
struct T_004F6290 {
    char pad0[0xC0];
    char mC0[0xDC];
    f32 x, y, z;
    void* list[3];
    void* m1B4;
    void* m1B8;
};
extern "C" void func_004F6290(T_004F6290* self) {
    C_0084A2C0 v(self->x, self->y, self->z);
    if (self->m1B4 != 0) {
        if (!func_001F8160(self->m1B4)) return;
        for (s32 i = 0; i < 3; i++) {
            void* p = self->list[i];
            if (p && func_001F8160(p)) return;
        }
        if (!func_001F8300(&v, self->mC0)) return;
        func_001F8130(self->m1B8, 1);
        return;
    }
    return;
}
