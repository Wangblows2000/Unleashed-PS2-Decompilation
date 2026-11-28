#include "common.h"
extern "C" void func_005F4410(void*);
extern "C" void func_0054A4D0(void*);
extern "C" void func_005D10C0(void*, int, int, int);
struct G {
    char* p;
    G(char* q) : p(q) { if (p) func_005F4410(p); }
    ~G() { if (p) func_0054A4D0(p + 0x68); }
};
struct S { char pad[0x20]; char* p; int pad2; int f; };
extern "C" void func_001FC080(S* s, int v) {
    if (s->f != v) {
        s->f = v;
        G g(s->p);
        if (s->f) func_005D10C0(s->p, 1, 1, 0);
        else func_005D10C0(s->p, 7, 1, 0);
    }
}
