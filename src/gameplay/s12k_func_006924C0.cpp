#include "common.h"
class Cnt {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { ++use; }
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SPD {
    void* px;
    SC pn;
};
struct SP {
    void* px;
    SC pn;
    SP(const SPD& o) : px(o.px), pn(o.pn) {}
};
extern "C" {
extern char* D_00872F48;
extern u8 D_0082EB08[];
extern u8 D_0082EB10[];
extern u8 D_0082EAD0[];
extern u8 D_0082EB00[];
extern u8 D_0082EAE0[];
SPD Message_MsgPlayQuickStepQTE_MakeSharedPtr(const void* a, const void* b);
SPD Message_MsgPlayQuickStepQTE_MakeSharedPtr_2(const void* a, const void* b);
SPD Message_MsgPlayQuickStepQTE_MakeSharedPtr_3(const void* a, const void* b);
SPD Message_MsgPlayQuickStepQTE_MakeSharedPtr_4(const void* a, const void* b);
void InvokeTargetByIdWithFileLine(void* p, const void* file, s32 line, void* q, SP sp);
}
extern "C" void GimSonicCollision2_SendQuickStepQTE(char* self, s32 kind, s32 on) {
    void* q = *(void**)(D_00872F48 + 0x17C);
    if (!q) return;
    if (*(u8*)(self + 0x1AF) == on) return;
    switch (kind) {
    case 1:
        if (on) {
            InvokeTargetByIdWithFileLine(self + 0x20, D_0082EAE0, 0x11B, q, Message_MsgPlayQuickStepQTE_MakeSharedPtr(D_0082EB08, D_0082EAD0));
        } else {
            InvokeTargetByIdWithFileLine(self + 0x20, D_0082EAE0, 0x11E, q, Message_MsgPlayQuickStepQTE_MakeSharedPtr_2(D_0082EB08, D_0082EB00));
        }
        break;
    case 2:
        if (on) {
            InvokeTargetByIdWithFileLine(self + 0x20, D_0082EAE0, 0x125, q, Message_MsgPlayQuickStepQTE_MakeSharedPtr_3(D_0082EB10, D_0082EAD0));
        } else {
            InvokeTargetByIdWithFileLine(self + 0x20, D_0082EAE0, 0x128, q, Message_MsgPlayQuickStepQTE_MakeSharedPtr_4(D_0082EB10, D_0082EB00));
        }
        break;
    }
    *(u8*)(self + 0x1AF) = on;
}
/* GimSonicCollision2_SendQuickStepQTE was func_006924C0 (address 0x006924C0); evidence: analysis/naming/names.csv */
