// SYMBOL: func_@SELF@
#include "common.h"
// if (self->p) self->p->v0(1); self->p = 0; if (self->state != 3) self->state = 3; q = get(); q->v3(1.0f); tail(get());
struct W20Pa_@SELF@ { u8 pad[0x10]; };
struct W20P_@SELF@ : W20Pa_@SELF@ { virtual ~W20P_@SELF@(); };
struct W20Qa_@SELF@ { u8 pad[0x1C]; };
struct W20Q_@SELF@ : W20Qa_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f); };
struct W20S_@SELF@ { u8 pad[0x3C]; W20P_@SELF@* p; int state; };
extern "C" W20Q_@SELF@* func_@A0@();
extern "C" void func_@A1@(void*);
extern "C" void func_@SELF@(W20S_@SELF@* self) {
    if (self->p) { delete self->p; self->p = 0; }
    if (self->state != 3) self->state = 3;
    func_@A0@()->v3(1.0f);
    func_@A1@(func_@A0@());
}
