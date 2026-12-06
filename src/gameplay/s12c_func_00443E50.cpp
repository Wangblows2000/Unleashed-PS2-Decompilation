#include "common.h"
extern "C" {
extern char D_0087F7C4[];
extern char D_0087F7B0[];
extern u8 D_00872174;
extern f32 D_008709A8;
extern char D_007FA958[];
extern char D_007FA868[];
extern char D_007FA8C0[];
extern char D_007FA978[];
extern char D_007FA878[];
extern char D_007FA8C8[];
extern char D_007FA980[];
extern char D_007FA990[];
void func_00681230(char*, char*, ...);
int func_002173B0(void*, char*);
int func_00217440(void*, char*, char*);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_00444240(void*);
void func_003432D0(void*);
int func_00217530(void*, char*, char*);
int func_00445200(void*);
int func_0010D340(char*);
void func_00216E70(void*);
int func_003ADD20(void*);
f32 func_002181F0(void*, char*);
f32 func_00218290(void*, char*);
void func_00343AC0(void*, f32);
}
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };

struct Eff { char p0[4]; u16 flags; };
struct S12c443E50 {
    char p0[0x2C0]; char o2C0[0x31C - 0x2C0]; Eff* o31C;
    char p320[0x80C - 0x320]; char ui[0x824 - 0x80C]; char o824[0xA43 - 0x824];
    u8 fA43; u8 fA44; char pA45[0xA74 - 0xA45]; f32 fA74; char pA78[5]; u8 fA7D;
};

static inline void Fin(S12c443E50* self) {
    if (func_00445200(self)) {
        if (!func_0010D340(D_0087F7B0)) func_00216E70(self->ui);
        if (func_003ADD20(self)) func_00216E70(self->o2C0);
        func_00216E70(self->o824);
        if (self->o31C) {
            self->o31C->flags |= 1;
            self->o31C = 0;
        }
        self->fA43 = 1;
        self->fA7D = 5;
    }
}

extern "C" void func_00443E50(S12c443E50* self) {
    char buf[0x28];
    if (self->fA44) return;
    if (*(int*)D_0087F7C4 == 0) func_00681230(buf, D_007FA958);
    else func_00681230(buf, D_007FA868);
    if (func_002173B0(self->ui, buf)) {
        if (func_00217440(self->ui, buf, D_007FA8C0)) {
            if (*(int*)D_0087F7C4 == 0) {
                CSDLIB_RCPtr_CSDLIB_CScene a(self->ui, D_007FA958, D_007FA978);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene b(self->ui, D_007FA868, D_007FA978);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
            CSDLIB_RCPtr_CSDLIB_CScene c(self->ui, D_007FA878, D_007FA8C0);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
            self->fA74 = 60.0f * D_008709A8;
        } else if (func_00217440(self->ui, buf, D_007FA978)) {
            func_00444240(self);
        } else if (func_00217440(self->ui, buf, D_007FA8C8)) {
            if (*(int*)D_0087F7C4 == 0) {
                if (self->o31C) func_003432D0(self->o31C);
                if (func_00217530(self->o824, D_007FA980, D_007FA990)) Fin(self);
            } else {
                Fin(self);
            }
        }
    }
    if (D_00872174) {
        f32 cur = func_002181F0(self->ui, buf);
        f32 len = func_00218290(self->ui, buf);
        if (len <= 0.0f) return;
        if (func_00217440(self->ui, buf, D_007FA8C0)) {
            f32 r = cur / len;
            if (self->o31C) func_00343AC0(self->o31C, r);
        } else if (func_00217440(self->ui, buf, D_007FA8C8)) {
            f32 r = 1.0f - cur / len;
            if (self->o31C) func_00343AC0(self->o31C, r);
        } else {
            if (self->o31C) func_00343AC0(self->o31C, 1.0f);
        }
    }
}
