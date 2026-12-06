// near miss: 59/66, s-register assignment of inline temps/refs (s1/s2/s4) differs
#include "common.h"
struct E_003483D0 { char pad[8]; u32 x8; f32 xC; u32 x10; };
struct A_003483D0 {
    E_003483D0* p;
};
struct S_003483D0 {
    char pad[0xAC];
    u32 n;
    A_003483D0 arr;
    u32 Count() { return n; }
    A_003483D0* Arr() { return &arr; }
    E_003483D0& At(u32 i) { return Arr()->p[i]; }
};
extern "C" void func_003462C0(S_003483D0* self, u32 key, s32 a, s32 b);
extern "C" void func_003483D0(S_003483D0* self, u32 key) {
    u32 i;
    u32 j;
    u32 k;
    E_003483D0* f;
    E_003483D0* e;
    func_003462C0(self, key, 0, -1);
    for (i = 0; i < self->Count(); i++) {
        j = i;
        e = &self->At(j);
        if (key == e->x8) {
            k = i;
            f = &self->At(k);
            f->x10 = 0x40000000;
        }
    }
}
