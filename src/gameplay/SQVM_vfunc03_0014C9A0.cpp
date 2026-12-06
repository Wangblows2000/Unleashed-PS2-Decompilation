#include "common.h"
class UnkVirt_0014C9A0 { public: virtual void v0(); virtual void v1(); int rc; };
struct Var { u32 type; f32 val; };
extern "C" Var D_00872DC0;
inline void assign(Var* d, const Var& s) {
    f32 ov = d->val;
    u32 ot = d->type;
    d->val = s.val;
    d->type = s.type;
    if (d->type & 0x08000000) (*(UnkVirt_0014C9A0**)&d->val)->rc++;
    if (ot & 0x08000000) {
        UnkVirt_0014C9A0* p = *(UnkVirt_0014C9A0**)&ov;
        if (--p->rc == 0) p->v1();
    }
}
struct Obj {
    char pad0[0x18];
    Var* arr;
    int n;
    char pad20[0x18];
    Var v[5];
};
extern "C" void SQVM_vfunc03(Obj* o) {
    assign(&o->v[0], D_00872DC0);
    assign(&o->v[1], D_00872DC0);
    assign(&o->v[2], D_00872DC0);
    assign(&o->v[3], D_00872DC0);
    assign(&o->v[4], D_00872DC0);
    int n = o->n;
    for (int i = 0; i < n; i++) assign(&o->arr[i], D_00872DC0);
}
/* SQVM_vfunc03 was func_0014C9A0 (address 0x0014C9A0); evidence: analysis/naming/names.csv */
