#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 flags; int len; char* heap;
    CO_000DCC90_000D2760(const char*);
    ~CO_000DCC90_000D2760();
    const char* c_str() const { return (flags & 1) ? heap : (const char*)this + 1; }
};
typedef CO_000DCC90_000D2760 Str;
struct Y2E { char pad[0x10]; int f10; };
struct X2E { int f0; Y2E* f4; int f8; int fC; int f10; Y2E* f14; };
struct Node2E { char pad[0xC]; Str key; X2E* val; };
struct It2E { Node2E* p; It2E(Node2E* q) : p(q) {} };
struct M2E { char pad[8]; char hdr[8]; Node2E* left; };
extern "C" void func_000FEA60(It2E*);
extern "C" int func_004DEE60(const char*);
extern "C" void func_000FD460(Y2E*, int, int, int, int);
extern "C" int func_000FD610(Y2E*);
extern "C" int func_000FD720(Y2E*);
extern "C" bool func_002E4ED0(M2E** s, int arg) {
    bool r = true;
    for (It2E it(( *s)->left); it.p != (Node2E*)(*s)->hdr; func_000FEA60(&it)) {
        X2E* v = it.p->val;
        Y2E* q = v->f14;
        X2E** pv = &it.p->val;
        Y2E* y = q ? q : v->f4;
        if (y->f10 == -1) {
            Str tmp(it.p->key.c_str());
            int id = func_004DEE60(tmp.c_str());
            if (id >= 0) func_000FD460((*pv)->f4, id, arg, 0, 0);
        } else {
            bool ok;
            if (v->fC) {
                ok = true;
            } else {
                q = q ? q : v->f4;
                ok = (func_000FD610(q) != 0) && (func_000FD720(q) != 0);
            }
            if (ok) continue;
        }
        r = false;
    }
    return r;
}
