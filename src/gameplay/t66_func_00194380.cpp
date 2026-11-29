#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct Str194380 { u32 w0; u32 w4; void* p; ~Str194380() { if (w0 & 1) func_000D6BF0(p); } };
struct Mgr194380 { void (*f)(void*, void*, int); };
struct Fn194380 {
    Mgr194380* vt; char buf[0x10];
    ~Fn194380() { if (vt) { if (vt->f) vt->f(buf, buf, 1); vt = 0; } }
};
struct Pair194380 { Fn194380 a; Fn194380 b; };
struct T194380 { Str194380 s; Pair194380 pr; };
extern "C" void func_00194380(void* alloc, T194380* p) {
    if (p) { p->pr.~Pair194380(); p->s.~Str194380(); }
}
