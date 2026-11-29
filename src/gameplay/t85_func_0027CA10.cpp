#include "common.h"
// Toggle-style setup (TENTATIVE): when +0x4C is clear, resolves n ids through func_00260540(res, id) into
// the vector at +0x40 (grow func_005484A0), resets the transform state and sets +0x4C; otherwise clears it.
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Hd { void* p; Hd(void* q) : p(q) {} };
struct T85V { Hd* data; u32 size; u32 cap : 30; u32 fl : 2; };
struct T85O_0027CA10 {
    f32 f0;
    s32 x4, x8, xC;
    char pad10[0x20];
    f32 f30;
    char pad34[0xC];
    T85V v;
    s32 x4C;
    u32 x50;
    s32 x54;
    char pad58[8];
    char m60[0x10];
};
extern "C" void* func_00260540(void* res, u32 id);
extern "C" void func_005484A0(T85V* v, s32 n);
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
extern "C" u8 D_007C2DD0[];
extern "C" void func_0027CA10(T85O_0027CA10* self, u32* ids, s32 n, void* res) {
    if (self->x4C == 0) {
        for (s32 i = 0; i < n; i++) {
            Hd h(func_00260540(res, ids[i]));
            if (self->v.size == self->v.cap) func_005484A0(&self->v, 4);
            self->v.data[self->v.size++] = h;
        }
        self->x50 = self->v.size;
        self->x54 = 0;
        func_000DB420(self->m60, D_007C2DD0);
        self->f0 = 1.0f;
        self->x4 = 0;
        self->x8 = 0;
        self->xC = 0;
        self->f30 = 2.09439516f;
        self->x4C = 1;
    } else {
        self->x4C = 0;
    }
}
