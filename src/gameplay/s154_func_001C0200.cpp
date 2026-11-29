#include "common.h"
struct O { char p; };
typedef void (O::*PM)();
struct Z {};
extern "C" O* func_001CEEB0(void*);
struct T { PM f; void* m; };
static inline void g(O* o, const PM& f, Z) { (o->*f)(); }
extern "C" void func_001C0200(T* t) {
    O* o = func_001CEEB0(t->m);
    g(o, t->f, Z());
}
