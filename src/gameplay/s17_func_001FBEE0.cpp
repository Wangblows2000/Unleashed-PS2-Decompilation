#include "common.h"
struct T { char b[0x40]; };
extern "C" void func_0054A390(void*, int);
extern "C" void func_0054A490(void*);
extern "C" void func_001F1850(T*, void*);
extern "C" void func_001FA490(void*, T*);
struct G {
    char* p;
    G(char* q) : p(q) { if (p) func_0054A390(p + 0x68, 1); }
    ~G() { if (p) func_0054A490(p + 0x68); }
};
struct S { char pad[0x20]; char* p; };
extern "C" void func_001FBEE0(S* s, void* out) {
    G g(s->p);
    T t;
    func_001F1850(&t, s->p + 0xE0);
    func_001FA490(out, &t);
}
