#include "common.h"
extern f32 D_00872E84; extern f32 D_00872E80; extern f32 D_00870D0C; extern f32 D_00870D08;
extern "C" void* func_00170A40(void* a);
extern "C" u8 func_001856C0(void* a, s32 b);
extern "C" void func_001856E0(void* a, s32 b);
extern "C" s32 func_001D8910(void* a);
extern "C" void func_0018B060(void* a, f32 f);
extern "C" void func_0018B2B0(void* a, f32 f);
extern "C" void func_001856D0(void* a, s32 b);

extern "C" void func_0019CB30(u8* self) {
    void* o = func_00170A40(self);
    self[0x5C] = func_001856C0(func_00170A40(self), 0);
    func_001856E0(func_00170A40(self), 0);
    if (func_001D8910(o)) {
        func_0018B060(o, D_00870D0C);
        func_0018B2B0(o, D_00870D08);
    } else {
        func_0018B060(o, D_00872E84);
        func_0018B2B0(o, D_00872E80);
    }
    func_001856D0(o, 5);
}
