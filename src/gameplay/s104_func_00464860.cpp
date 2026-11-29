#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct V { char pad[0x40]; };
extern S509 D_0087C600;
extern W19B D_00897E10;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern f32 D_008708A4;
extern f32 D_00870068;
extern "C" void func_001FA490(V*, void*);
extern "C" void func_001FA0D0(V*, f32, f32, f32);
extern "C" void func_001F9F90(V*, f32);
extern "C" void func_002AF3C0(S509*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_002AFA30(S509*, int, V*);
extern "C" void func_00464860(char* self) {
    if (*(int*)(self + 0x264) == -1) return;
    V v;
    func_001FA490(&v, self + 0xC0);
    func_001FA0D0(&v, 0.0f, 0.0f, D_008708A4);
    func_001F9F90(&v, D_00870068);
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00897E10);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    func_002AFA30(D_00873234, *(int*)(self + 0x264), &v);
}
