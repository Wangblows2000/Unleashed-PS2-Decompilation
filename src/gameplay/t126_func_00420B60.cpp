#include "common.h"
struct Mgr { u32 d[4]; };
struct W { u32 d[4]; };
struct Snd { u8 on; char p1[3]; void* h; };
extern Mgr D_00874C40;
extern W D_00897760;
extern Mgr* D_00872CC0;
extern s8 D_00872C34;
extern Snd D_00874A00[];
extern W D_00897770;
extern Snd* D_00873264;
extern s8 D_00872C2C;
extern "C" s32 D_00872028;
extern "C" char D_007F8670[];
extern "C" int func_001659E0(void* p);
extern "C" void func_000FEAD0(void* p, void* a);
extern "C" void func_000E1670(Mgr* m);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void* m, void (*d)(), W* b);
extern "C" u32 func_000E1950(Mgr* m, int a);
extern "C" void func_002C5C30(int id, int a, int b, int c);
extern "C" void func_002C2510(Snd* m);
extern "C" void func_002C2570();
extern "C" void func_002C4FC0(void* h, int id, int v, int a, int b, int c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_000E1E50(Mgr* m, int a, void* b, int c);
static inline Mgr* inst() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_00897760);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
static inline Snd& snd() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, &D_00897770);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return *D_00873264;
}
static inline void play(int id) {
    Snd* s = &snd();
    if (s && s->on && s->h) func_002C4FC0(s->h, id, 100, 0, 1, 1);
}
static inline bool ok(void* p) { return !func_001659E0(p); }
struct Bs { Bs(void* s, void* str) { func_002194A0(this, s, str, D_007F8670, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* str) : Bs(s, str) {} virtual void v0(); char pad[0x4]; };
struct S { char p0[0x10]; void* n10; u32 f14; char p18[4]; char* p1C; char p20[0x24]; char o44[4]; };
extern "C" void func_00420B60(S* self, void* a) {
    if (!ok(self->o44)) return;
    func_000FEAD0(self->o44, a);
    if ((func_000E1950(inst(), 0) & 7) != 0) {
        play(0x904A9);
        play(0xF03A9);
    } else {
        func_002C5C30(0x904A9, 0x10, 1, 0);
        func_002C5C30(0xF03A9, 0x10, 1, 0);
    }
    {
        CSDLIB_RCPtr_CSDLIB_CScene o(self->n10, (self->f14 & 1) ? self->p1C : (char*)&self->f14 + 1);
        CSDLIB_RCPtrAbs_Construct2(&o, 0);
    }
    func_000E1E50(inst(), 0, &D_00872028, 1);
}
