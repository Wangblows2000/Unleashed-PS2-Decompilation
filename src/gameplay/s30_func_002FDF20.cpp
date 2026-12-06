#include "common.h"
extern "C" void func_000D6BF0(void*);
struct S { char pad[8]; void* p; };
struct O;
struct Q { char pad[0x18]; O* o; };
struct O { char pad[8]; S in; };
static inline void dt(S* t) { if (t) { if (t->p) func_000D6BF0(t->p); } }
static inline void mid2(S* t) { if (t) dt(t); }
static inline void mid(S* t) { if (t) mid2(t); }
static inline void dd(O* t) { if (t) { mid(&t->in); func_000D6BF0(t); } }
extern "C" void boost_detail_sp_counted_impl_p_CFontConverseRuby_vfunc01(Q* q) { dd(q->o); }
/* boost_detail_sp_counted_impl_p_CFontConverseRuby_vfunc01 was func_002FDF20 (address 0x002FDF20); evidence: analysis/naming/names.csv */
