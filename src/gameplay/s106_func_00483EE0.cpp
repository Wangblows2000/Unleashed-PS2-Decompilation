#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFA30(void* mgr, s32 handle, void* m);
extern "C" u8* func_002D6230(int);
extern "C" void func_001EF2E0(void*, int);
extern "C" C_0084A2C0 func_001D7570(void*);
extern "C" void func_001F9D70(void*, const C_0084A2C0&);
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_008980A0[];
struct Mt { char b[0x40]; };
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            __register_global_object(D_0087C600, (void*)func_002AF400, D_008980A0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_00483EE0(u8* self) {
    if (*(s32*)(self + 0x28) != -1) {
        u8* o = func_002D6230(*(s32*)(self + 0x20));
        Mt m;
        func_001EF2E0(&m, *(s32*)(o + 0xD0));
        func_001F9D70(&m, func_001D7570(o));
        func_002AFA30(mgr(), *(s32*)(self + 0x28), &m);
    }
}
