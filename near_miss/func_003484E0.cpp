// near miss: 49/65, -O0 flags; inline idx/ret var count differs, regs shifted
#include "common.h"
struct E_003484E0 {
    s32 m0;
    s32 m4;
    s32 m8;
    s32 mC;
    s32 m10;
};
struct A_003484E0 {
    E_003484E0* d;
    E_003484E0*& data() { return d; }
    E_003484E0& at(const u32& i) { return data()[i]; }
    E_003484E0& operator[](u32 i) { return data()[i]; }
};
struct S_003484E0 {
    char pad0[0xAC];
    u32 n;
    A_003484E0 arr;
    u32 count() { return n; }
};
extern "C" void func_003462C0(S_003484E0*, s32, s32, s32);
extern "C" void func_003484E0(S_003484E0* self, s32 id) {
    func_003462C0(self, id, 1, -1);
    for (u32 i = 0; i < self->count(); i++) {
        E_003484E0& e = self->arr[i];
        if (id == e.m8) {
            E_003484E0& f = self->arr.at(i);
            f.m10 = 0;
        }
    }
}
