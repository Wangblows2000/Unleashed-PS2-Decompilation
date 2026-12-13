/* GCC C++ allocation entry points with no MWCC counterpart, used by GCC-compiled decomp code.
 * - Sized delete (C++14): MWCC has no sized delete; the original calls the unsized game operator delete
 *   (__dl__FPv 0x000D6BF0, defined by the decomp files as `void operator delete(void*)`), size ignored.
 * - operator delete[] (__dla__FPv 0x000D6C10): its body is byte-identical to __dl__FPv (null check, then the heap
 *   free 0x000D54F0; config/symbols.txt), so it forwards to the game operator delete.
 * - Aligned new (C++17, emitted for over-aligned types such as aligned(16) message objects): MWCC calls the plain
 *   game operator new (__nw__FUi 0x000D6BD0) for the same expression; game heap blocks are 16-byte aligned. */
extern void _ZdlPv(void *p);
extern void *_Znwj(unsigned n);
void _ZdaPv(void *p) { _ZdlPv(p); }
void _ZdlPvj(void *p, unsigned n) { (void)n; _ZdlPv(p); }
void _ZdaPvj(void *p, unsigned n) { (void)n; _ZdaPv(p); }
void *_ZnwjSt11align_val_t(unsigned n, unsigned al) { (void)al; return _Znwj(n); }

/* Terminate handler. libsupc++'s default, __gnu_cxx::__verbose_terminate_handler (vterminate.o, referenced by
 * eh_term_handler.o and by eh_terminate.o's set_terminate(nullptr)), demangles the exception type name and so links the
 * whole C++ demangler (cp-demangle.o: d_* + __cxa_demangle, ~36 KiB resident, never executed). Defining the handler
 * here under its own name keeps vterminate.o, and with it the demangler, out of the link. Same report minus the
 * demangling and what(): the message on stderr, then abort() (dc_stackguard.c: ABORT line with caller and thread, the
 * trace dump, arch_abort). The type name stays mangled (c++filt it), e.g. St9bad_alloc. */
#include <stdio.h>
#include <stdlib.h>
extern const void *__cxa_current_exception_type(void);   /* std::type_info *: {vptr, const char *__name} */
void dc_verbose_terminate(void) __asm__("__ZN9__gnu_cxx27__verbose_terminate_handlerEv") __attribute__((noreturn));
void dc_verbose_terminate(void) {
    static int terminating;
    if (terminating++) { fputs("terminate called recursively\n", stderr); abort(); }
    const char *const *ti = __cxa_current_exception_type();
    if (ti) { const char *n = ti[1]; fprintf(stderr, "terminate called after throwing an instance of '%s'\n", n + (*n == '*')); }
    else fputs("terminate called without an active exception\n", stderr);
    abort();
}
