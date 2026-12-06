#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00898610[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" f32 D_00873918;
extern "C" const char* D_00872734;
extern "C" const char* D_00872738;
extern "C" const char* D_0087273C;
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p);
extern "C" void func_00539F80(void* o, void* d, void* c);
class V { public: char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void* v33(); };
struct O { char pad[0xD0]; V* pD0; char pad2[0x1430 - 0xD4]; s32 state; char pad3[0x14D8 - 0x1434]; void* p14D8; };
struct S { char pad[0x6C]; f32 f6C; s32 w70; char pad2[4]; s32 w78; };
struct M { char d[0x40]; } __attribute__((aligned(16)));
struct CO_000DCC90_000D2760 { char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
extern "C" O* func_00164070(S* self);
extern "C" f32 func_001640A0(S* self);
extern "C" f32* func_00164090(S* self);
extern "C" s32 func_0049C900(O* o, int n, f32 f);
extern "C" int func_0015F3B0(void* p);
extern "C" void func_0016E2C0(O* o, int n);
extern "C" int func_00167510(void* p, int* a, f32* b, int n);
extern "C" f32 func_00167660(int a);
extern "C" void func_0049F3B0(O* o, M* m);
extern "C" s32 func_002AF780(void* g, int n, M* m, V* v, int z);
extern "C" void func_002AFC50(void* g, s32 n);
extern "C" void func_002AFA30(void* g, s32 n, M* m);
extern "C" void func_0049FE30(O* o);
extern "C" void func_004C8810(S* self);
extern "C" void func_001E80D0(O* o);
extern "C" void func_0049E820(O* o, int n);
extern "C" void func_0016E760(O* o, CO_000DCC90_000D2760* c);
extern "C" void func_0016E5C0(O* o, CO_000DCC90_000D2760* c, f32 f);
extern "C" void func_0016E580(O* o, CO_000DCC90_000D2760* c);
extern "C" void func_0049F7F0(O* o, f32 f);
static inline void* g3() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00898610);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
static inline void h0(S* self, O* o) {
    M m;
    func_0049F3B0(o, &m);
    V* v = o->pD0;
    self->w78 = func_002AF780(g3(), 0x155, &m, v, 0);
}
static inline void h1(S* self, O* o) {
    M m;
    func_0049F3B0(o, &m);
    func_002AFA30(g3(), self->w78, &m);
}
extern "C" void FlyAttack_Update(S* self) {
    O* o = func_00164070(self);
    void* r = o->pD0->v33();
    int a; f32 b;
    switch (o->state) {
    case 0:
        if (self->w70 == -1) self->w70 = func_0049C900(o, 3, 1.0f);
        if (func_0015F3B0(r)) {
            func_0016E2C0(o, 7);
            o->state = 1;
            f32 t;
            if (func_00167510(o->p14D8, &a, &b, 0x156)) t = b * func_00167660(a);
            else t = D_00873918;
            self->f6C = t;
            h0(self, o);
            func_0049C900(o, 2, 1.0f);
            func_0049FE30(o);
            func_004C8810(self);
            func_001E80D0(o);
        }
        break;
    case 1:
        if ((self->f6C -= func_001640A0(self)) <= 0.0f) {
            if (self->w78 != -1) { func_002AFC50(g3(), self->w78); self->w78 = -1; }
            func_0016E2C0(o, 8);
            o->state = 2;
        }
        break;
    case 2:
        if (func_0015F3B0(r)) {
            func_0049E820(o, 1);
            { CO_000DCC90_000D2760 c(D_00872734); func_0016E760(o, &c); }
            { CO_000DCC90_000D2760 c(D_0087273C); func_0016E5C0(o, &c, 0.0f); }
            { CO_000DCC90_000D2760 c(D_00872738); func_0016E580(o, &c); }
            o->state = 3;
            return;
        }
        break;
    }
    if (self->w78 != -1) {
        h1(self, o);
    }
    func_0049F7F0(o, *func_00164090(self));
}
/* FlyAttack_Update was func_004C83B0 (address 0x004C83B0); evidence: analysis/naming/names.csv */
