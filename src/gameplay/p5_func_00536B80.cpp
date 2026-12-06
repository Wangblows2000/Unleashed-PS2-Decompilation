#include "common.h"
extern "C" {
void func_00536CA0(f32 a, f32 b, f32 c, f32 d);
void func_00536BF0(f32 a, f32 b, f32 c, f32 d);
void func_00536CD0(s32 a);
extern u32 D_008A4324[];
}
extern "C" void func_00536B80(void) {
    func_00536CA0(0.0f, 0.0f, 1.0f, 1.0f);
    func_00536BF0(1.0f, 10000.0f, 0.0f, 255.0f);
    func_00536CD0(1);
    D_008A4324[0] = 0x300EC000;
}
