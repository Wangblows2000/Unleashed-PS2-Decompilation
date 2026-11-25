// Family template: `*(C*)arg->+N1 = func_@A1@(self->+N0);` for the small polymorphic value class C_@A0@ (see
// w12_return_value_from_init): the getter returns C through the hidden pointer and the out-of-line assignment
// func_@A2@(dst, &src) also returns C by value; both temporaries are destroyed (vptr restores). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_RVALNC_@A0@
#define DEF_W12_RVALNC_@A0@
class C_@A0@ {
public:
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A0@() { unk0 = unk4 = unk8 = 0; }
    virtual ~C_@A0@() {}
    virtual void unk_key();
};
#endif
extern "C" C_@A0@ func_@A1@(void* p);
extern "C" C_@A0@ func_@A2@(C_@A0@* dst, const C_@A0@* src);
extern "C" void func_@SELF@(u8* self, u8* arg) {
    C_@A0@ v = func_@A1@(*(void**)(self + @N0@));
    func_@A2@(*(C_@A0@**)(arg + @N1@), &v);
}
