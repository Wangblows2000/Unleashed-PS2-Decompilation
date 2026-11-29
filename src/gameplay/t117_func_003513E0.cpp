#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" u8 D_0087C600[];
extern "C" u8 D_00886AC0[];
extern "C" u32 D_00872F94;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*);
inline void* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            __register_global_object(D_0087C600, (void*)func_002AF400, D_00886AC0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
class UnkVirt_003513E0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(u32);
};
struct Col { char b[16]; };
extern "C" void func_001F8120(void*);
extern "C" UnkVirt_003513E0* func_001090D0(void*, s32);
extern "C" UnkVirt_003513E0* func_00109540(void*, s32);
extern "C" Col* func_001FE7A0(Col*, s32, s32);
extern "C" Col* func_001FE6E0(Col*);
extern "C" Col* func_001FE690(Col*);
extern "C" Col* func_001FE9D0(Col*, s32, s32);
extern "C" u32 func_001FEE70(Col*, Col*);
extern "C" void func_00350DB0(void*, s32);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" void func_002AFBD0(void*, s32);
struct S { char pad0[0xC0]; char mC0[0x1A0 - 0xC0]; s32 m1A0; };
extern "C" void func_003513E0(S* self, s32 on) {
    func_001F8120(self);
    if (on) {
        Col t0, t1, t2, t3;
        UnkVirt_003513E0* o = func_001090D0(self, 0);
        Col* a = func_001FE7A0(&t0, 9, 0);
        o->v3(func_001FEE70(a, func_001FE6E0(&t1)));
        o = func_00109540(self, 0);
        a = func_001FE690(&t2);
        o->v3(func_001FEE70(a, func_001FE9D0(&t3, 0x10, 0xF)));
    } else {
        func_001090D0(self, 0)->v3(D_00872F94);
        func_00109540(self, 0)->v3(D_00872F94);
    }
    if (on) {
        func_00350DB0(self, 1);
        if (self->m1A0 == -1) self->m1A0 = func_002AF780(inst(), 0x11B, self->mC0, 0, 0);
    } else {
        func_00350DB0(self, 0);
        if (self->m1A0 != -1) {
            func_002AFBD0(inst(), self->m1A0);
            self->m1A0 = -1;
        }
    }
}
