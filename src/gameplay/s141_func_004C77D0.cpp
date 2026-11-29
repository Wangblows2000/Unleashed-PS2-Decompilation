#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Loc { char b[0x40]; };
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern S509 D_0087C600;
extern W19B D_00898600;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF400();
extern "C" void func_002AF3C0(S509*);
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_001FA490(void*);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" void func_001FA0B0(void*, const C_0084A2C0&);
extern "C" void func_001F9F00(void*, f32);
extern "C" void func_002AFA30(S509*, int, void*);
#define SING() if (!D_00873234) { if (!D_00872CEC) { func_002AF3C0(&D_0087C600); func_00539F80(&D_0087C600, func_002AF400, &D_00898600); D_00872CEC = 1; } D_00873234 = &D_0087C600; }
extern "C" void func_004C77D0(char* self, f32 a, f32 b) {
    int s0 = *(int*)(self + 0x1B4);
    Loc l;
    func_001FA490(&l);
    func_001FA090(&l, 1.0f, a / b, 1.0f);
    if (*(int*)(self + 0x19C) == 1) {
        func_001FA0B0(&l, C_0084A2C0(0.0f, 21.5f, 0.0f));
        func_001F9F00(&l, 3.1415927f);
    }
    SING();
    func_002AFA30(D_00873234, s0, &l);
}
