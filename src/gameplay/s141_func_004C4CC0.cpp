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
extern "C" void func_002AFBD0(S509*, int);
extern "C" void func_002AF780(S509*, int, void*, int, int);
extern "C" void func_001F8130(int, int);
#define SING() if (!D_00873234) { if (!D_00872CEC) { func_002AF3C0(&D_0087C600); func_00539F80(&D_0087C600, func_002AF400, &D_00898570); D_00872CEC = 1; } D_00873234 = &D_0087C600; }
extern "C" void func_004C4CC0(char* self) {
    func_004C4DE0(self, 2);
    SING();
    func_002AFBD0(D_00873234, *(int*)(self + 0x268));
    int id = D_008037A0[3];
    SING();
    func_002AF780(D_00873234, id, self + 0xC0, 0, 1);
    func_001F8130(*(int*)(self + 0x1A0), 1);
    *(u8*)(self + 0x264) = 0;
    *(u8*)(self + 0x265) = 0;
}
