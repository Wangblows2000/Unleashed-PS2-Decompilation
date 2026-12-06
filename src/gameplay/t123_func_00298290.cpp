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
struct SP { u8* px; SC pn; };
struct S {
    char pad0[0x20]; char* p20; void* p24; int i28;
    char pad2C[0x90 - 0x2C]; int i90; int i94; int i98;
    char pad9C[0x155 - 0x9C]; u8 b155;
    char pad156[0x1B0 - 0x156]; int i1B0; int i1B4;
};
extern "C" char D_007CBEE0[];
extern "C" void* D_00872F48;
extern "C" SP Message_MsgGetRestartInfo_MakeSharedPtr();
extern "C" SP Message_MsgEnablePlayerPad_MakeSharedPtr(const u8& b);
extern "C" int* func_001EDBA0(void* o);
extern "C" void func_001EDBB0(void* o);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, int, void*, SP);
static inline void lg(S* self, int line, const SP& s) { InvokeTargetByIdWithFileLine(self->p20 + 0x20, D_007CBEE0, line, self->p24, s); }
static inline void lg2(S* self) { u8 one = 1; SP s = Message_MsgEnablePlayerPad_MakeSharedPtr(one); lg(self, 0x8DE, s); }
extern "C" void func_00298290(S* self) {
    self->b155 = 0;
    self->i1B0 = 2;
    self->i1B4 = 0;
    SP sp = Message_MsgGetRestartInfo_MakeSharedPtr();
    lg(self, 0x8B8, sp);
    int* r = func_001EDBA0(D_00872F48);
    if (sp.px[0x10] == 1) {
        if (self->i28 == 0) {
            if (r[0] != -1) { self->i90 = 1; self->i94 = r[0]; self->i98 = r[1]; }
            lg2(self);
        } else {
            if (r[0] != -1) { self->i90 = 1; self->i94 = r[0]; self->i98 = r[1]; }
        }
    } else {
        func_001EDBB0(D_00872F48);
    }
}
