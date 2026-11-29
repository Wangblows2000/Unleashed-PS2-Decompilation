#include "common.h"
struct Ptr { void* p; s64* rc; Ptr() : p(0), rc(0) {} Ptr(const Ptr& o) : p(o.p), rc(o.rc) { if (rc) ++*rc; } };
struct Vec { char pad[8]; u32 n; Ptr* d; };
extern "C" Ptr func_00227630(Vec* v, u32 i) { if (i < v->n) return v->d[i]; return Ptr(); }
