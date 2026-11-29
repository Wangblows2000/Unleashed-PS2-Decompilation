#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Loc { char b[0x40]; };
extern S509 D_0087C600;
extern W19B D_008985A0;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern s16 D_0080386C[8];
extern int D_00872F48;
extern "C" void func_002AF400();
extern "C" void func_002AF3C0(S509*);
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_002AF780(S509*, int, void*, int, int);
extern "C" void func_001F8130(int, int);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" int func_001ED970(int);
extern "C" void func_003AF450(int, int, int);
#define SING() if (!D_00873234) { if (!D_00872CEC) { func_002AF3C0(&D_0087C600); func_00539F80(&D_0087C600, func_002AF400, &D_008985A0); D_00872CEC = 1; } D_00873234 = &D_0087C600; }
extern "C" void func_004C5B60(char* self) {
    int i = 0;
    goto test;
body:
    func_001F8130(*(int*)(self + i * 4 + 0x19C), 1);
    i++;
test:
    if (i < *(u8*)(self + 0x262)) goto body;
    Loc l;
    func_001FA490(&l, self + 0xC0);
    func_001FA090(&l, 3.0f, 3.0f, 3.0f);
    int id = D_0080386C[0];
    SING();
    func_002AF780(D_00873234, id, &l, 0, 1);
    func_003AF450(func_001ED970(D_00872F48), *(u8*)(self + 0x262), 0);
    *(u8*)(self + 0x261) += 1;
}
