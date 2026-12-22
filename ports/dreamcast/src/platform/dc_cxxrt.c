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

/* Guards of function statics with a constructor (func_003AD600 has the game's only one).  libsupc++'s (guard.o) can throw, and so
 * link its whole exception runtime: throw / terminate, the DWARF unwinder, 7 KiB of .eh_frame that describe only these library
 * functions (the game is built -fno-exceptions: nothing could catch), and a 10 KiB malloc at boot (eh_alloc.o's emergency
 * pool).  MWCC's guard is a plain flag, tested and set by the function itself: the same here. */
int __cxa_guard_acquire(char *g) { return !*g; }
void __cxa_guard_release(char *g) { *g = 1; }
void __cxa_guard_abort(char *g) { (void)g; }
