#include "common.h"
struct TObj { int tt; char* p; };
struct Lst { char pad[0x34]; int base; char pad38[0x80 - 0x38]; void* g80; };
struct Loc { int a; union { u32 w; struct { unsigned idx : 24; unsigned hi : 8; } b; }; };
extern "C" char D_007AAC58[];
extern "C" char D_007AAC70[];
extern "C" TObj* func_00157790(Lst* L, int i);
extern "C" TObj* func_00157770(Lst* L, int i);
extern "C" int sq_throwerror(Lst* L, const char* s);
extern "C" void func_0014B7D0(char* o, TObj* k, TObj* v);
extern "C" void func_001575E0(Lst* L, int n);
extern "C" void func_00122000(char* o, void* g, TObj* k, TObj* v, int z);
extern "C" void func_00118E10(Loc* l);
extern "C" int func_0014B650(void* t, TObj* k, Loc* l);
extern "C" void func_00118C60(char* d, TObj* v);
extern "C" void func_001162C0(Loc* l, int f);
extern "C" int func_00155F60(Lst* L, TObj* t, TObj* k, TObj* v, int z);
extern "C" void func_00135EF0(Lst* L, TObj* k);
static inline bool setf(char* o, TObj* k, TObj* v) {
    Loc l;
    func_00118E10(&l);
    if (func_0014B650(*(void**)(*(char**)(o + 0x1C) + 0x18), k, &l) && (l.w & 0x02000000)) {
        func_00118C60(o + l.b.idx * 8 + 0x2C, v);
        func_001162C0(&l, -1);
        return true;
    }
    func_001162C0(&l, -1);
    return false;
}
extern "C" int sq_rawset(Lst* L, int idx) {
    TObj* t;
    if (idx >= 0) t = func_00157790(L, idx + L->base - 1);
    else t = func_00157770(L, idx);
    if (func_00157770(L, -2)->tt == 0x01000001) return sq_throwerror(L, D_007AAC58);
    switch (t->tt) {
    case 0x0A000020: {
        TObj* k = func_00157770(L, -2);
        func_0014B7D0(t->p, k, func_00157770(L, -1));
        func_001575E0(L, 2);
        return 0;
    }
    case 0x08004000: {
        TObj* k = func_00157770(L, -2);
        func_00122000(t->p, L->g80, k, func_00157770(L, -1), 0);
        func_001575E0(L, 2);
        return 0;
    }
    case 0x0A008000: {
        TObj* v = func_00157770(L, -1);
        TObj* k = func_00157770(L, -2);
        if (!setf(t->p, k, v)) break;
        func_001575E0(L, 2);
        return 0;
    }
    case 0x08000040: {
        TObj* k = func_00157770(L, -2);
        if (!func_00155F60(L, t, k, func_00157770(L, -1), 0)) break;
        func_001575E0(L, 2);
        return 0;
    }
    default:
        func_001575E0(L, 2);
        return sq_throwerror(L, D_007AAC70);
    }
    func_00135EF0(L, func_00157770(L, -2));
    return -1;
}
/* sq_rawset was func_00119CB0 (address 0x00119CB0); evidence: analysis/naming/names.csv */
