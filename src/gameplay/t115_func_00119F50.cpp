#include "common.h"
struct E { int type; void* p; };
struct T { char pad[0x34]; int n; char pad2[0x80 - 0x38]; int k; };
extern "C" E* func_00157790(T* t, int i);
extern "C" E* func_00157770(T* t, int i);
extern "C" char* func_00149EE0(int k, int n);
extern "C" s32 func_0014DF20(int f);
extern "C" void func_00681230(char* b, char* f, s32 v);
extern "C" s32 sq_throwerror(T* t, char* s);
extern "C" s32 func_0013EF10(void* a, void* b);
extern "C" void func_00157540(T* t);
extern "C" char D_007AAA70[];
extern "C" char D_007AACA8[];
static inline s32 invalidtype(T* t, int fl) {
    char* b = func_00149EE0(t->k, 0x64);
    func_00681230(b, D_007AAA70, func_0014DF20(fl));
    return sq_throwerror(t, func_00149EE0(t->k, -1));
}
extern "C" s32 sq_setdelegate(T* t, int idx) {
    E* e;
    if (idx >= 0) e = func_00157790(t, idx + t->n - 1);
    else e = func_00157770(t, idx);
    E* mt = func_00157770(t, -1);
    int type = e->type;
    switch (type) {
    case 0xA000020:
        if (mt->type == 0xA000020) {
            if (!func_0013EF10(e->p, mt->p)) return sq_throwerror(t, D_007AACA8);
            func_00157540(t);
        } else if (mt->type == 0x1000001) {
            func_0013EF10(e->p, 0);
            func_00157540(t);
        } else return invalidtype(t, type);
        break;
    case 0xA000080:
        if (mt->type == 0xA000020) {
            func_0013EF10(e->p, mt->p);
            func_00157540(t);
        } else if (mt->type == 0x1000001) {
            func_0013EF10(e->p, 0);
            func_00157540(t);
        } else return invalidtype(t, type);
        break;
    default:
        return invalidtype(t, type);
    }
    return 0;
}
/* sq_setdelegate was func_00119F50 (address 0x00119F50); evidence: analysis/naming/names.csv */
