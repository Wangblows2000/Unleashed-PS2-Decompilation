#include "common.h"
extern "C" void CSwapTexList_Construct(void* t, void* x);
extern "C" void CSwapTexList_Destruct(void* t, s32 f);
extern "C" void* func_00509850();
struct T { char b[0x34]; T(void* x) { CSwapTexList_Construct(this, x); } ~T() { CSwapTexList_Destruct(this, -1); } };
struct Node { char pad[0x10]; s32 m10; char pad14[0x20 - 0x14]; u32 m20; };
struct It { Node* p; It(Node* n) : p(n) {} It(const It& o) : p(o.p) {} };
struct Obj { s32 m0; u32 m4; s32 m8; char padC[0x14 - 0xC]; s32 list; Node* head; };
extern "C" It func_0050A170(void* l, It pos, const T& v);
extern "C" void func_00509B30(void* p, void* a);
extern "C" void func_00509700(Obj* o);
extern "C" void func_00509740(Obj* o);
extern "C" s32 func_0051F1D0(u32 v);
extern "C" s32 func_00509420(Obj* self, void* a) {
    func_0050A170(&self->list, It((Node*)&self->head), T(func_00509850()));
    It it(self->head);
    func_00509B30((char*)it.p + 8, a);
    s32 old = self->m8;
    if (self->m4 < it.p->m20) {
        func_00509700(self);
        self->m4 = it.p->m20;
        self->m8 = func_0051F1D0(self->m4);
    }
    if (old != self->m8) func_00509740(self);
    return it.p->m10;
}
