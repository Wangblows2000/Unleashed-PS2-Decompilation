#include "common.h"
struct W { char b[0x40]; };
struct O { char pad0[4]; u16 fl; char pad1[0x1F0 - 6]; char w1f0[1]; };
extern "C" void func_001FA490(W* o, void* p);
extern "C" void func_001FA090(W* o, f32 a, f32 b, f32 c);
extern "C" void func_002AF3C0(void* a);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void* a, void (*b)(), void* c);
extern "C" void func_002AF780(void* a, int b, W* c, int d, int e);
extern "C" void func_00398210(void* a, int n);
extern "C" void* D_00873234;
extern "C" char D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_00890EC0[];
extern "C" int func_003987B0(O* self) {
    W w;
    func_001FA490(&w, self->w1f0);
    if (!(self->fl & 1)) {
        func_001FA090(&w, 3.0f, 3.0f, 3.0f);
        if (!D_00873234) {
            if (!D_00872CEC) {
                func_002AF3C0(D_0087C600);
                func_00539F80(D_0087C600, func_002AF400, D_00890EC0);
                D_00872CEC = 1;
            }
            D_00873234 = D_0087C600;
        }
        func_002AF780(D_00873234, 0x10B, &w, 0, 1);
        func_00398210(self, 2);
        self->fl |= 1;
    }
    return 1;
}
