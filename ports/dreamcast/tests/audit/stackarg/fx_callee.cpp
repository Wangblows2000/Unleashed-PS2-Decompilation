/* Stack-argument fixture (docs/ABI_AUDIT.md section 15): decomp-style definitions with SH-4 stack-passed parameters,
 * compiled exactly like a decomp unit (tools/gamelink.py FLAGS + -fpcc-struct-return + mwret.so + DECOMP_FLAGS).
 * Each one makes GCC store into its incoming stack-argument slots (the CALLER's outgoing area) unless the mwret
 * stack-arg pass rewrites the parameter. tests/audit/stackarg/run.py checks: the audit plugin's emulated stack bytes ==
 * crtl->args.size, the binary scanner sees the stores unpatched and none patched, and (flycast, sa_main.c) a caller
 * that reserves no outgoing area keeps its frame only with the patch, with identical results. */
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef long long s64;
extern "C" void sa_sink(void *);
extern "C" int sa_use(int);
struct P8 { int a, b; };
struct R12 { int x, y, z; };

/* int arg 5: assigned and address taken -> lives in its slot */
extern "C" int fx_addr5(int a, int b, int c, int d, int e) { e += a; sa_sink(&e); return e + b; }
/* 64-bit pair with only r7 left: the pair goes on the stack (in+0..7) */
extern "C" s64 fx_pair(int a, int b, int c, s64 x) { x += a; sa_sink(&x); return x + c; }
/* float arg 9 */
extern "C" f32 fx_f9(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i) { i += a; sa_sink(&i); return i + h; }
/* 8-byte aggregate with no int registers left */
extern "C" int fx_agg(int a, int b, int c, int d, P8 p) { p.a += a; sa_sink(&p); return p.a + p.b; }
/* hidden aggregate-return pointer (mwret) takes r4: the 4th int goes on the stack */
extern "C" R12 fx_ret(int a, int b, int c, int d) { R12 r; d += a; sa_sink(&d); r.x = d; r.y = b; r.z = c; return r; }
/* member function: this + 4 ints -> e on the stack */
struct C { int v; int m(int a, int b, int c, int e); };
int C::m(int a, int b, int c, int e) { e += v + a; sa_sink(&e); return e + b + c; }
/* the func_004FDCE0 pattern: copies of stack parameters modified in a loop (out-of-SSA coalescing / spills) */
extern "C" int fx_coal(u32 a, u32 b, u32 c, u32 d, u32 t0, u32 t1, u32 t2, u32 t3) {
    s32 s = (s32)t0, r = (s32)t1, q = (s32)t2, w = (s32)t3;
    while (r > 0) { s = sa_use(s) + r * q; r = sa_use(r - 1); q ^= sa_use(w + s); w = sa_use(w) - (s32)a; }
    return s + q + w + (s32)(b ^ c ^ d);
}
/* reads only: stack parameters never stored even unpatched */
extern "C" int fx_read(int a, int b, int c, int d, int e, int f) { return a + e * f + b - c - d; }
/* variadic: unnamed arguments read through va_arg */
extern "C" int fx_va(int n, ...) {
    __builtin_va_list ap; __builtin_va_start(ap, n);
    int s = 0;
    for (int i = 0; i < n; i++) s += __builtin_va_arg(ap, int);
    __builtin_va_end(ap);
    return s;
}
