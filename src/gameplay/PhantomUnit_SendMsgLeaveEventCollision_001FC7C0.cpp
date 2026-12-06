#include "common.h"
class UnkVirt_001FC7C0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void* v4(); };
struct S12 { u32 w0; char c[4]; u32 p; };
struct P8 { u32 a, b; };
struct K { u8 b[16]; };
struct Self { char pad[0x10]; UnkVirt_001FC7C0* f10; };
extern "C" {
extern char D_007C2E90[];
UnkVirt_001FC7C0* func_001F12D0(void*);
s32 func_001FC7B0(void*);
void* func_00201C00(void*);
void func_00201C10(S12*, void*);
s32 func_001FF1D0(void*, void*);
s32 func_001FF250(K*, void*);
s32 func_001FC7A0(void*);
void Message_MsgLeaveEventCollision_MakeSharedPtr(P8*, S12*, S12*);
void func_001FC690(P8*, P8*);
void* func_0010BB70(void*);
void func_0010BD30(void*, char*, s32, void*, P8*, f32);
void func_000ECFA0(P8*, s32);
void func_001FC5E0(P8*, s32);
void func_000D2760(S12*, s32);
void func_001FE730(K*, s32);
}
extern "C" void PhantomUnit_SendMsgLeaveEventCollision(Self* self, void* unused, void* p) {
    UnkVirt_001FC7C0* r = func_001F12D0(p);
    if (r && func_001FC7B0(self->f10)) {
        void* a = func_00201C00(r);
        void* b = func_00201C00(self->f10);
        if (a && b) {
            S12 s1;
            S12 s2;
            func_00201C10(&s1, r);
            func_00201C10(&s2, self->f10);
            void* x = self->f10->v4();
            if (func_001FF1D0(x, r->v4()) && !func_001FC7A0(a)) {
                P8 t1;
                P8 t2;
                Message_MsgLeaveEventCollision_MakeSharedPtr(&t1, &s2, &s1);
                func_001FC690(&t2, &t1);
                func_0010BD30(a, D_007C2E90, 0x6C, func_0010BB70(b), &t2, 0.0f);
                func_000ECFA0(&t2, -1);
                func_001FC5E0(&t1, -1);
            }
            K k;
            func_001FE730(&k, 0x11);
            if (func_001FF250(&k, self->f10->v4()) && !func_001FC7A0(b)) {
                P8 t1;
                P8 t2;
                Message_MsgLeaveEventCollision_MakeSharedPtr(&t1, &s1, &s2);
                func_001FC690(&t2, &t1);
                func_0010BD30(b, D_007C2E90, 0x8D, func_0010BB70(a), &t2, 0.0f);
                func_000ECFA0(&t2, -1);
                func_001FC5E0(&t1, -1);
            }
            func_000D2760(&s2, -1);
            func_000D2760(&s1, -1);
        }
    }
}
/* PhantomUnit_SendMsgLeaveEventCollision was func_001FC7C0 (address 0x001FC7C0); evidence: analysis/naming/names.csv */
