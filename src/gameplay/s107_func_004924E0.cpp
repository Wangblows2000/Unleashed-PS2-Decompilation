#include "common.h"
struct M10 { char b[16]; } __attribute__((aligned(16)));
struct T { char pad[0x12C0]; u8 b12c0; u8 pad1; u8 b12c2; char pad2[0x1470 - 0x12C3]; u8 b1470; };
struct Self { char pad[0xB0]; u8 b; };
extern "C" T* func_00164070(void* a);
extern "C" void func_0049E3D0(void* a);
extern "C" void func_0016E2C0(void* a, s32 b);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_0016E760(void* a, void* b);
extern "C" void func_000D2760(void* d, s32 f);
extern "C" f32* func_00164090(void* a);
extern "C" void func_0049F7F0(void* a, f32 f);
extern "C" void func_0049C900(void* a, s32 b, f32 f);
extern s32 D_00872450, D_00872454;
extern "C" void func_004924E0(Self* self) {
    M10 l1, l2;
    T* s0 = func_00164070(self);
    func_0049E3D0(s0);
    if (s0->b12c0 == 0) {
        func_0016E2C0(s0, 1);
        func_000DCC90(&l1, (void*)D_00872450);
        func_0016E760(s0, &l1);
        func_000D2760(&l1, -1);
    } else if (s0->b12c2 == 0) {
        func_000DCC90(&l2, (void*)D_00872454);
        func_0016E760(s0, &l2);
        func_000D2760(&l2, -1);
    } else {
        func_0049F7F0(s0, *func_00164090(self));
        if (self->b == 0 && s0->b1470 != 0) {
            self->b = 1;
            func_0016E2C0(s0, 10);
            func_0049C900(s0, 4, 1.0f);
        }
    }
}
