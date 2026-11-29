#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct V4 { char b[16]; };
struct L { V4 b[4]; V4 a[4]; };
extern V4 D_007C2DE0;
extern S509 D_0087C600;
extern W19B D_008912D0;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern f32 D_008708C8;
extern f32 D_008708CC;
extern f32 D_008708D0;
extern "C" void func_001FA490(V4*, V4*);
extern "C" void func_001FA0D0(V4*, f32, f32, f32);
extern "C" void func_001FA090(V4*, f32, f32, f32);
extern "C" void func_002AF3C0(S509*);
extern "C" void func_002AF400();
extern "C" void func_002AF780(S509*, int, V4*, int, int);
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_003D1B70(char* t) {
    V4 a[4];
    V4 b[4];
    *(int*)(t + 0x218) = 1;
    func_001FA490(a, &D_007C2DE0);
    func_001FA490(b, &D_007C2DE0);
    func_001FA0D0(a, D_008708C8, -123.0f, 48.5f);
    func_001FA0D0(b, D_008708CC, -123.0f, D_008708D0);
    func_001FA090(a, 2.0f, 2.0f, 2.0f);
    func_001FA090(b, 2.0f, 2.0f, 2.0f);
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_008912D0);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    func_002AF780(D_00873234, 0x17, a, 0, 1);
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_008912D0);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    func_002AF780(D_00873234, 0x17, b, 0, 1);
}
