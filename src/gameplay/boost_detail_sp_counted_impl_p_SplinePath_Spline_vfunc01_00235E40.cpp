#include "common.h"
extern "C" void func_00235FD0(void*, int);
extern "C" void func_000D6BF0(void*);
static inline void dt(char* t) { if (t) func_00235FD0(t, 0); }
static inline void mid(char* t) { char* q = t + 4; if (q) dt(q); }
static inline void dd(char* t) { if (t) { mid(t); func_000D6BF0(t); } }
extern "C" void boost_detail_sp_counted_impl_p_SplinePath_Spline_vfunc01(char** o) { dd(o[6]); }
/* boost_detail_sp_counted_impl_p_SplinePath_Spline_vfunc01 was func_00235E40 (address 0x00235E40); evidence: analysis/naming/names.csv */
