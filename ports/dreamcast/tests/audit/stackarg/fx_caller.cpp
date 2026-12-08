/* Stack-argument fixture, caller side (per-file declarations, as decomp units have them): call sites whose
 * declaration has fewer / as many arguments as the definition in fx_callee.cpp, a function-pointer call and an mwabi
 * vtable dispatch. The audit plugin must report the stack bytes each site passes and classify the indirect ones. */
typedef int s32;
extern "C" int fx_addr5(int a, int b, int c, int d);                  /* short: the definition takes 5 */
extern "C" int fx_read(int a, int b, int c, int d, int e, int f);     /* full: 8 stack bytes */
extern "C" int fx_va(int n, ...);
struct V { void *__mwvp; int v;
    int __mw_v3(int a, int b, int c, int d) { void *f = ((void **)this->__mwvp)[5]; return ((int (*)(void *, int, int, int, int))f)((void *)this, a, b, c, d); } };
extern "C" int cl_short(void) { return fx_addr5(1, 2, 3, 4); }
extern "C" int cl_full(void) { return fx_read(1, 2, 3, 4, 5, 6); }
extern "C" int cl_va(void) { return fx_va(6, 1, 2, 3, 4, 5, 6); }
extern "C" int cl_fp(int (*f)(int, int, int, int, int, int, int)) { return f(1, 2, 3, 4, 5, 6, 7); }
extern "C" int cl_vt(V *o) { return o->__mw_v3(1, 2, 3, 4); }
