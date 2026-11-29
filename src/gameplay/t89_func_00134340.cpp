#include "common.h"
struct P { s32 tok; void* p4; s32 p8; s32 pC; char p10[4]; };
struct R { s32 a, b; };
struct St { s32 w; u8 k; u8 c; u8 d; u8 z; };
extern "C" s32 func_0013C050(void*);
extern "C" void func_00125370(R*, P*, s32);
extern "C" s32 func_00137050(void*);
extern "C" void func_00126AE0(P*);
extern "C" void func_00128410(P*);
extern "C" void func_00126960(P*, void*, s32);
extern "C" s32 func_00136F20(void*, s32);
extern "C" void func_00138220(void*, St*);
extern "C" void func_00118E10(void*);
extern "C" void func_001162C0(void*, s32);
extern char D_007AB3E0[];
struct CO_00118E10_001162C0 {
    char b[8];
    CO_00118E10_001162C0() { func_00118E10(this); }
    ~CO_00118E10_001162C0() { func_001162C0(this, -1); }
};
extern "C" void func_00134340(P* p) {
    St st;
    R r1;
    p->tok = func_0013C050(p->p10);
    func_00125370(&r1, p, 0);
    while (p->tok == 0x2C) {
        func_00137050(p->p4);
        func_00126AE0(p);
        func_00128410(p);
    }
    if (p->tok != 0x3A) func_00126960(p, D_007AB3E0, 0x3A);
    {
        CO_00118E10_001162C0 co;
        func_00126AE0(p);
    }
    R r2;
    func_00125370(&r2, p, 0);
    while (p->tok == 0x2C) {
        func_00137050(p->p4);
        func_00126AE0(p);
        func_00128410(p);
    }
    s32 w = func_00137050(p->p4);
    s32 d = func_00137050(p->p4);
    s32 c = func_00136F20(p->p4, -1);
    void* q = p->p4;
    st.k = 0x35;
    st.c = c;
    st.w = w;
    st.d = d;
    st.z = 0;
    func_00138220(q, &st);
}
