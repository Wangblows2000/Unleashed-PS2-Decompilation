#include "common.h"
struct P { int idx; };
struct T {
    char pad[0x1E8]; P** arr; unsigned n;
    P* get(int i) {
        P** a = arr;
        if (a && i != -1 && i >= 0 && (unsigned)i < n) return a[i];
        return 0;
    }
};
extern "C" int func_00161A70(T*, P*);
extern "C" P* func_0015EB90(T* t, P* p) {
    if (p) {
        if (p->idx != -1) {
            if (func_00161A70(t, p)) return t->get(p->idx);
        }
    }
    return p;
}
