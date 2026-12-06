#include "common.h"
struct Cnt {
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void add() { use++; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->add(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP { void* px; SC pn; };
struct SP2 { void* px; SC pn; SP2(const SP& o) : px(o.px), pn(o.pn) {} };
struct Msg { int idx; int kind; char o8[1]; };
extern "C" SP Message_MsgPlayActorMotion_MakeSharedPtr(void*, void*);
extern "C" SP Message_MsgPlayActorRelease_MakeSharedPtr(void*);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, int, int, SP2);
extern "C" char D_007EE3D0[];
extern "C" int CScenarioPlay_OpSendActorMessage(char* self, Msg* m) {
    int j = m->idx << 2;
    int o = *(int*)(j + (int)self + 0xA4);
    if (!o) return 1;
    switch (m->kind) {
    case 0:
        InvokeTargetByIdWithFileLine(self + 0x20, D_007EE3D0, 0x552, o, Message_MsgPlayActorMotion_MakeSharedPtr(m->o8, self + 0x150));
        break;
    case 1:
        InvokeTargetByIdWithFileLine(self + 0x20, D_007EE3D0, 0x555, o, Message_MsgPlayActorRelease_MakeSharedPtr(m->o8));
        break;
    }
    return 1;
}
/* CScenarioPlay_OpSendActorMessage was func_0038BC80 (address 0x0038BC80); evidence: analysis/naming/names.csv */
