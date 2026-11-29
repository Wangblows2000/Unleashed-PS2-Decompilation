#include "common.h"
extern "C" {
void func_003D7C40(void* p);
void func_0029E220(void* a, void* b, void* c);
void func_0029E480(void* a, void* b);
void* func_000D6550(s32 n, s32 a, s32 b, s32 c);
void func_0051CF00(void* a, void* b);
}
struct S94I { char pad[0x28]; s32 f28; char pad2[8]; s32 f34; };
struct S94O { char pad[4]; S94I* f4; char f8[4]; char fC[4]; void* f10; void* f14; void* f18; };
extern "C" void func_003D7B70(S94O* self, void* a, s32 flag) {
    func_003D7C40(self);
    func_0029E220(&self->f4, self->f8, a);
    func_0029E480(self->fC, a);
    self->f10 = func_000D6550(self->f4->f34 << 6, 0, 0, 0);
    self->f14 = func_000D6550(self->f4->f28 << 2, 0, 0, 0);
    if (flag) {
        self->f18 = func_000D6550(self->f4->f28 * 3 << 4, 0, 0, 0);
        func_0051CF00(self->f18, self->f4);
    }
}
