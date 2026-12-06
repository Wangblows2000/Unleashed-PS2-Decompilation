#include "common.h"
class UnkVirt_0011AE90 { public: virtual void v0(); virtual void destroy(); s32 rc; };
typedef UnkVirt_0011AE90 Obj;
struct Raw { u32 tt; union { f32 n; Obj* o; }; };
struct TV : Raw {
    TV() { o = 0; tt = 0x01000001; }
    TV(u32 t, Obj* p) { o = p; tt = t; if (tt & 0x08000000) o->rc++; }
    ~TV() { if (tt & 0x08000000) { if (--o->rc == 0) o->destroy(); } }
    TV& operator=(const TV& r) {
        f32 on = n;
        u32 ot = tt;
        n = r.n;
        tt = r.tt;
        if (tt & 0x08000000) o->rc++;
        if (ot & 0x08000000) {
            if (--(*(Obj**)&on)->rc == 0) (*(Obj**)&on)->destroy();
        }
        return *this;
    }
};
struct S {
    char pad0[0x18]; TV* stk; char pad1c[0x30 - 0x1C]; s32 top; s32 f34; char pad38[0x40 - 0x38];
    TV v40; char pad48[0x64 - 0x48]; s32 f64; char pad68[0x80 - 0x68]; void* f80; char pad84[4];
    s32 f88; char pad8c[4]; s32 f90;
};
extern "C" TV D_00872DC0;
extern "C" char D_007AAD30[];
extern "C" Obj* func_0013EB80(void* a, char* b, s32 c);
extern "C" TV* func_00157770(S* s, s32 i);
extern "C" TV* func_00157790(S* s, s32 i);
extern "C" void func_00157540(S* s);
extern "C" s32 SQVM_Execute(S* s, TV* nil, s32 top, s32 a, s32 b, TV* res, s32 c, s32 d);
extern "C" void SQVM_Push(S* s, TV* res);
inline void seterr(S* s) { s->v40 = TV(0x08000010, func_0013EB80(s->f80, D_007AAD30, -1)); }
inline s32 status(S* s) { if (s->f88) return 2; if (s->f64) return 1; return 0; }
extern "C" s32 SQVM_WakeUp(S* s, s32 a1, s32 a2, s32 a3) {
    TV res;
    if (s->f88 == 0) {
        seterr(s);
        return -1;
    }
    if (a1) {
        TV* src = func_00157770(s, -1);
        *func_00157790(s, s->f34 + s->f90) = *src;
        func_00157540(s);
    } else {
        *func_00157790(s, s->f34 + s->f90) = D_00872DC0;
    }
    if (SQVM_Execute(s, &D_00872DC0, s->top, -1, -1, &res, a3, 2) == 0) return -1;
    if (status(s) == 0) {
        while (s->top >= 2) {
            s->top--;
            s->stk[s->top] = D_00872DC0;
        }
    }
    if (a2) SQVM_Push(s, &res);
    return 0;
}
/* SQVM_WakeUp was func_0011AE90 (address 0x0011AE90); evidence: analysis/naming/names.csv */
