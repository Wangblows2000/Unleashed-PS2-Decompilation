#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_0087C600;
extern W19B D_00898570;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern s16 D_008037A0[8];
extern "C" void func_002AF400();
extern "C" void func_002AF3C0(S509*);
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_004C4DE0(void*, int);
extern "C" int func_002AF780(S509*, int, void*, int, int);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_003D82C0(void*, int);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D84C0(void*, f32);
#define SING() if (!D_00873234) { if (!D_00872CEC) { func_002AF3C0(&D_0087C600); func_00539F80(&D_0087C600, func_002AF400, &D_00898570); D_00872CEC = 1; } D_00873234 = &D_0087C600; }
extern "C" void func_004C4970(char* self) {
    func_004C4DE0(self, 1);
    func_003D82B0(self + 0x1DC, 1);
    func_003D83D0(self + 0x1DC, 0.0f);
    func_003D82C0(self + 0x1DC, 0);
    func_003D84C0(self + 0x1DC, 1.0f);
    int id = D_008037A0[1];
    SING();
    func_002AF780(D_00873234, id, self + 0xC0, 0, 1);
    int id2 = D_008037A0[2];
    SING();
    *(int*)(self + 0x268) = func_002AF780(D_00873234, id2, self + 0xC0, 0, 0);
    *(u8*)(self + 0x265) += 1;
}
