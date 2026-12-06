#include "common.h"
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& o) : pi(o.pi) { if (pi) pi->use++; }
    ~SC() { if (pi) pi->release(); }
};
struct SP {
    void* px;
    SC pn;
};
extern "C" u32 D_00872F48;
extern "C" char D_007F1FD0[];
extern "C" void* func_001ED750(u32 a, s32 b, s32 c);
extern "C" SP Message_MsgStartEvilAction_MakeSharedPtr();
extern "C" void InvokeTargetByIdWithFileLine(void* a, const char* s, s32 n, void* x, SP p);
extern "C" void func_003D83D0(void* a, f32 f);
extern "C" void func_003C18C0(void* s, s32 n);
struct Self {
    char pad0[0x20];
    char f20[0x1E8 - 0x20];
    char f1E8[0x211 - 0x1E8];
    u8 f211;
    u8 f212;
    char pad213;
    u32 f214;
};
extern "C" void func_003C0D30(Self* s) {
    {
        void* x = func_001ED750(D_00872F48, 0, 0);
        SP t = Message_MsgStartEvilAction_MakeSharedPtr();
        InvokeTargetByIdWithFileLine(s->f20, D_007F1FD0, 0x147, x, t);
    }
    s->f212 = 0;
    s->f214 = 0;
    func_003D83D0(s->f1E8, 0.0f);
    func_003C18C0(s, 0);
    func_003C18C0(s, 3);
    s->f211++;
}
