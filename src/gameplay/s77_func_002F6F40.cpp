#include "common.h"
extern "C" void func_001ECFC0(void* a, void* b);
extern "C" void func_000D2760(void* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" void* D_00872F48;
extern "C" u8 D_0084A2C0[];
class V0 { public: virtual ~V0(); };
class R { public: virtual ~R(); unsigned short f4; short cnt; };
struct T { char pad[0x28]; R* r; V0* v; };
extern "C" void* CVector_Destruct56(T* t, short fl) {
    if (t) {
        if (t->v) {
            func_001ECFC0(D_00872F48, t->v);
            if (t->v) { delete t->v; t->v = 0; }
        }
        R* p = t->r;
        if (p) {
            if (p->f4) {
                p->cnt--;
                if (p->cnt == 0) delete p;
            }
            t->r = 0;
        }
        if ((char*)t + 0x80) *(void**)((char*)t + 0x8C) = D_0084A2C0;
        func_000D2760((char*)t + 0x30, -1);
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
/* CVector_Destruct56 was func_002F6F40 (address 0x002F6F40); evidence: analysis/naming/names.csv */
