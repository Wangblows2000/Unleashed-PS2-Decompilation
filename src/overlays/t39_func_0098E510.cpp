#include "common.h"
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_0098B680_0098C4C0 {
    char pad[0xC];
    CO_0098B680_0098C4C0(const char* s);
    ~CO_0098B680_0098C4C0();
};
union W15RsAny { void* obj_ptr; void (*func_ptr)(); };
typedef void (*W15RsManager)(W15RsAny& in, W15RsAny& out, s32 op);
struct W15RsVtable { W15RsManager manager; void* invoker; };
struct W15RsFunction {
    W15RsVtable* vtable;
    W15RsAny functor;
    u8 unk8[0x18];
    ~W15RsFunction() {
        if (vtable) {
            if (vtable->manager) vtable->manager(functor, functor, 1);
            vtable = 0;
        }
    }
};
struct W15RsMachine {
    virtual void v0();
    virtual void v1();
    virtual void begin(void* owner);
};
struct NA {
    const char* v[2];
    NA() { char* q = (char*)this; int n = 8; if (q) { do { *q++ = 0; } while (--n); } }
};
extern "C" {
void func_00163B50(W15RsMachine* m);
void func_00161CB0(W15RsMachine* m, const CO_0098B680_0098C4C0& name, const W15RsFunction& f);
SP func_001620C0(void*, const CO_0098B680_0098C4C0&, f32);
extern const char* const D_0099ACD8[]; W15RsFunction BossEggDragoon_CState_Start_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099ACE8[]; W15RsFunction BossEggDragoon_CState_Idle_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099ACF8[]; W15RsFunction BossEggDragoon_CState_Excite_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD08[]; W15RsFunction BossEggDragoon_CState_Move_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD18[]; W15RsFunction BossEggDragoon_CState_Escape_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD30[]; W15RsFunction BossEggDragoon_CState_DrillCrush_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD40[]; W15RsFunction BossEggDragoon_CState_Fall_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD50[]; W15RsFunction BossEggDragoon_CState_Gatling_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD60[]; W15RsFunction BossEggDragoon_CState_Ice_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD78[]; W15RsFunction BossEggDragoon_CState_Electric_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD88[]; W15RsFunction BossEggDragoon_CState_Damage_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
extern const char* const D_0099AD98[]; W15RsFunction BossEggDragoon_CState_Dead_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON();
}
extern u8* D_00872CE8;
struct S { u8 pad[0xF94]; W15RsMachine sm; };
static inline void play(S* s, const char* n) {
    CO_0098B680_0098C4C0 c(n);
    func_001620C0(&s->sm, c, 0.0f);
}
extern "C" void func_0098E510(S* self) {
    self->sm.begin(self);
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099ACD8[0]), BossEggDragoon_CState_Start_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099ACE8[0]), BossEggDragoon_CState_Idle_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099ACF8[0]), BossEggDragoon_CState_Excite_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD08[0]), BossEggDragoon_CState_Move_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD18[0]), BossEggDragoon_CState_Escape_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD30[0]), BossEggDragoon_CState_DrillCrush_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD40[0]), BossEggDragoon_CState_Fall_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD50[0]), BossEggDragoon_CState_Gatling_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD60[0]), BossEggDragoon_CState_Ice_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD78[0]), BossEggDragoon_CState_Electric_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD88[0]), BossEggDragoon_CState_Damage_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00161CB0(&self->sm, CO_0098B680_0098C4C0(D_0099AD98[0]), BossEggDragoon_CState_Dead_MakeSharedPtr_DRAGOON_MakeFunction0_DRAGOON());
    func_00163B50(&self->sm);
    NA a;
    a.v[0] = D_0099ACD8[0];
    a.v[1] = D_0099ACE8[0];
    play(self, a.v[*(s16*)(D_00872CE8 + 0x6E) != 0]);
}
