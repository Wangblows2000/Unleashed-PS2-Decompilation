#include "common.h"
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_00898920[];
extern "C" void func_000E1670(char*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" char* func_000E19A0(char*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct S;
typedef void (S::*PM)();
struct S {
    char pad[0x24]; void* p24; char p28[4]; s32 n2C; char p30[0x514 - 0x30];
    char v514[8]; char v51C[0x674 - 0x51C]; f32 f674; s32 n678; char p67C[0x690 - 0x67C]; f32 f690;
    char p694[0x7B8 - 0x694]; PM pm;
    void func_004ED310();
};
extern "C" C_0084A2C0 func_004ED4A0(S* s, s32 n, void* a, void* b, f32 t);
extern "C" void func_004ED670(S* s, const C_0084A2C0& a, const C_0084A2C0& b, const C_0084A2C0& c);
extern "C" void func_001EF1E0(void* p, const C_0084A2C0& a);
extern "C" void func_004ED160(S* s) {
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00898920);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    char* p = func_000E19A0(D_00872CC0);
    if ((f32)s->n678 * s->f690 < (f32)(s->n2C - 2)) {
        void* q1 = s->v514;
        void* q2 = s->v51C;
        C_0084A2C0 a = func_004ED4A0(s, s->n678, q1, q2, 2.3f);
        C_0084A2C0 b = func_004ED4A0(s, s->n678 + 2, q1, q2, 2.3f);
        func_004ED670(s, a, b, b);
        func_001EF1E0(s->p24, a);
        s->n678 += 2;
        if (*(s32*)p & 1) s->n678 += 6;
    } else {
        s->f674 = 30.0f;
        s->pm = &S::func_004ED310;
        if (s->pm) (s->*(s->pm))();
    }
}
