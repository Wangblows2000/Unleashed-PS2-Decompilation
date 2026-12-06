#include "common.h"
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC {
    SpCB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SPD { void* px; SC pn; };
struct SP { void* px; SC pn; SP(const SPD& r) : px(r.px), pn(r.pn) {} };
extern "C" int D_00872F48;
extern "C" char D_007F1FD0[];
extern "C" char D_007F1FE8[];
extern "C" int func_001ED750(int, int, int);
extern "C" int func_003EC6A0();
extern "C" void func_003D83D0(char*, f32);
extern "C" SPD func_003C24E0(f32*);
extern "C" SPD Message_MsgEndEvilAction_MakeSharedPtr(char*);
extern "C" int func_003C1830(char*);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, int, int, SP);
extern "C" void func_003C0E90(char* self, f32 dt) {
    int r = func_001ED750(D_00872F48, 0, 0);
    if (*(u8*)(self + 0x212) == 0) {
        if (func_003EC6A0() != 0) {
            *(u8*)(self + 0x212) += 1;
            *(f32*)(self + 0x214) += dt;
        }
    } else {
        *(f32*)(self + 0x214) += dt;
    }
    f32 t = *(f32*)(self + 0x214) / 0.4f;
    func_003D83D0(self + 0x1E8, t);
    InvokeTargetByIdWithFileLine(self + 0x20, D_007F1FD0, 0x173, r, func_003C24E0(&t));
    if (t >= 1.0f) {
        *(u8*)(self + 0x211) += 1;
    } else if (t <= 0.0f) {
        if (func_003C1830(self)) {
            InvokeTargetByIdWithFileLine(self + 0x20, D_007F1FD0, 0x17B, r, Message_MsgEndEvilAction_MakeSharedPtr(D_007F1FE8));
            *(u8*)(self + 0x210) = 3;
            *(u8*)(self + 0x211) = 0;
        }
    }
}
