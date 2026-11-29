#include "common.h"
struct P { int p0; char* base; };
struct O { char pad[0xC]; int mode; int pad1; P* p; int pad2; int cnt; int* list; int done; };
extern "C" void func_00528620(P*, int, int);
extern "C" void func_00528530(char*, int, int);
extern "C" void func_005288A0(P*, int, int);
extern "C" void func_005287E0(char*, int, int);
extern "C" void func_00509C50(O* t, int a) {
    int* l = t->list;
    if (!l) return;
    if (t->done == 0) {
        switch (t->mode) {
        case 0:
            func_00528620(t->p, a, *l);
            break;
        case 1:
            for (int i = 0; i < t->cnt; i++)
                func_00528530(t->p->base + i * 0x50, a, t->list[i]);
            break;
        }
        t->done = 1;
    } else {
        switch (t->mode) {
        case 0:
            func_005288A0(t->p, a, *l);
            break;
        case 1:
            for (int i = 0; i < t->cnt; i++)
                func_005287E0(t->p->base + i * 0x50, a, t->list[i]);
            break;
        }
    }
}
