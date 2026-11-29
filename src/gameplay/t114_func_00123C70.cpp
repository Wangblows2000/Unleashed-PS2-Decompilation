#include "common.h"
struct Op {
    s32 a;
    u8 b, c, d, e;
    Op(s32 a_, u8 b_, u8 c_, u8 d_, u8 e_) : a(a_), b(b_), c(c_), d(d_), e(e_) {}
};
struct P;
typedef void (P::*PM)();
extern "C" {
s32 func_0013C050(void*);
s32 func_00137050(void*);
s32 func_00136F20(void*, s32);
void func_00138220(void*, const Op&);
void func_001234F0(P*, s32, const PM&, s32);
}
struct W {
    void emit(s32 a, u8 b, u8 c, u8 d, u8 e) {
        Op o(a, b, c, d, e);
        func_00138220(this, o);
    }
};
struct P {
    s32 tok;
    W* w4;
    char pad8[8];
    char m10[4];
    void func_00123FC0();
    void func_00123E90();
    void bin(const PM& pm, u8 code) {
        tok = func_0013C050(m10);
        (this->*pm)();
        s32 a = func_00137050(w4);
        s32 b = func_00137050(w4);
        s32 c = func_00136F20(w4, -1);
        w4->emit(a, 0x12, c, b, code);
    }
};
extern "C" void func_00123C70(P* self) {
    self->func_00123FC0();
    for (;;) {
        s32 t = self->tok;
        switch (t) {
        case 0x2B:
        case 0x2D:
            func_001234F0(self, 0x11, &P::func_00123FC0, t);
            continue;
        }
        break;
    }
    for (;;) {
        switch (self->tok) {
        case 0x132:
            {
                PM pm = &P::func_00123E90;
                self->bin(pm, 6);
            }
            break;
        case 0x128:
            {
                PM pm = &P::func_00123E90;
                self->bin(pm, 4);
            }
            break;
        case 0x129:
            {
                PM pm = &P::func_00123E90;
                self->bin(pm, 5);
            }
            break;
        default:
            return;
        }
    }
}
