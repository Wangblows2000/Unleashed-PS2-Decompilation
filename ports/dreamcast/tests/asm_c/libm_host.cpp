/* newlib libm double wrappers 0x67B3C8..0x67B470 (`j __ieee754_*` tail calls; callers: the Squirrel math library
 * 0x159C70..0x15A070), translated by the tree mips2c with a given mask file (tests/asm_c/run_libm_host.sh) and run on
 * the host. Each wrapper returns its double in ONE 64-bit v0 (argmask `w`), through the tail call: b112 kept only the
 * low word of the __ieee754 result. Every case runs in a forked child with a 2 s CPU limit; the result must be within
 * 2 ulp of the host libm (fdlibm and glibc are both < 1 ulp). The function of each wrapper is found by probing. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>
typedef uint32_t u32; typedef uint64_t u64;
extern "C" {
u64 func_0067B3C8(u32, u32, u32, u32, u32, u32, u32, u32, u32);
u64 func_0067B3E0(u32, u32, u32, u32, u32, u32, u32, u32, u32);
u64 func_0067B3F8(u32, u32, u32, u32);
u64 func_0067B410(u32, u32, u32, u32, u32, u32, u32, u32, u32);
u64 func_0067B428(u32, u32, u32, u32);
u64 func_0067B458(u32, u32, u32, u32, u32, u32, u32, u32, u32);
u64 func_0067B470(u32, u32, u32, u32, u32, u32, u32, u32, u32);
}
void ch_map(const char *psdata);
static u64 bits(double d) { u64 b; memcpy(&b, &d, 8); return b; }
static double dbl(u64 b) { double d; memcpy(&d, &b, 8); return d; }
static u64 call(int k, double x, double y) {
    u64 a = bits(x), b = bits(y); u32 al = (u32)a, ah = (u32)(a >> 32), bl = (u32)b, bh = (u32)(b >> 32);
    switch (k) {
    case 0: return func_0067B3C8(al, ah, 0, 0, 0, 0, 0, 0, 0);
    case 1: return func_0067B3E0(al, ah, 0, 0, 0, 0, 0, 0, 0);
    case 2: return func_0067B3F8(al, ah, bl, bh);
    case 3: return func_0067B410(al, ah, 0, 0, 0, 0, 0, 0, 0);
    case 4: return func_0067B428(al, ah, bl, bh);
    case 5: return func_0067B458(al, ah, 0, 0, 0, 0, 0, 0, 0);
    default: return func_0067B470(al, ah, bl, bh, 0, 0, 0, 0, 0);
    }
}
static const char *NAME[] = {"67B3C8", "67B3E0", "67B3F8", "67B410", "67B428", "67B458", "67B470"};
static const int TWO[] = {0, 0, 1, 0, 1, 0, 1};
typedef double (*F1)(double); typedef double (*F2)(double, double);
static const char *N1[] = {"sin", "cos", "tan", "asin", "acos", "atan", "exp", "log", "log10", "sqrt", "sinh", "cosh", "tanh", "floor", "ceil", "fabs"};
static const F1 P1[] = {sin, cos, tan, asin, acos, atan, exp, log, log10, sqrt, sinh, cosh, tanh, floor, ceil, fabs};
static const char *N2[] = {"atan2", "pow", "fmod", "hypot"};
static const F2 P2[] = {atan2, pow, fmod, hypot};
static int run(int k, double x, double y, u64 *r) {   /* forked: 0 ok, 1 hang / crash */
    int fd[2]; if (pipe(fd)) exit(2);
    pid_t p = fork();
    if (p == 0) {
        struct rlimit rl = {2, 3}; setrlimit(RLIMIT_CPU, &rl);
        ch_map(getenv("PSDATA") ? getenv("PSDATA") : "build/psdata.bin");
        u64 v = call(k, x, y); if (write(fd[1], &v, 8) != 8) _exit(3);
        _exit(0);
    }
    close(fd[1]); ssize_t n = read(fd[0], r, 8); close(fd[0]); int st; waitpid(p, &st, 0);
    return n != 8;
}
static bool close2(double a, double b) {
    if (isnan(a) || isnan(b)) return isnan(a) && isnan(b);
    if (a == b) return true;
    int64_t ia = (int64_t)bits(a), ib = (int64_t)bits(b);
    return (ia ^ ib) >= 0 && llabs(ia - ib) <= 2;
}
int main() {
    static const double X[] = {0.5, -0.3, 0.9, 1.7, 2.5, 10.0, 0.001, 123.456, -2.75, 1e-9};
    static const double Y[] = {0.25, 1.5, -2.0, 3.0, 0.75, 7.0, 0.5, 2.0, 1.25, 4.0};
    static const double U[] = {0.5, -0.3, 0.9, -0.99, 0.1, 0.0, 0.001, 0.75, -0.6, 1e-9};   /* asin / acos domain */
    int bad = 0, hang = 0, n = 0;
    for (int k = 0; k < 7; k++) {
        u64 r0; double probe = 0.5, py = 0.25;
        if (run(k, probe, py, &r0)) { printf("%s: HANG/CRASH on the probe\n", NAME[k]); hang++; continue; }
        int fi = -1;
        if (TWO[k]) { for (int j = 0; j < 4; j++) if (close2(dbl(r0), P2[j](probe, py))) { fi = j; break; } }
        else for (int j = 0; j < 16; j++) if (close2(dbl(r0), P1[j](probe))) { fi = j; break; }
        if (fi < 0) { printf("%s: probe(0.5%s) = %.17g (%016llx) matches no libm function\n", NAME[k], TWO[k] ? ", 0.25" : "",
                             dbl(r0), (unsigned long long)r0); bad++; continue; }
        int kb = 0;
        for (int i = 0; i < 10; i++) {
            double x = X[i], y = Y[i]; u64 r;
            if (!TWO[k] && (fi == 3 || fi == 4)) x = U[i];
            if (!TWO[k] && (fi == 7 || fi == 8 || fi == 9)) x = fabs(x);
            n++;
            if (run(k, x, y, &r)) { hang++; printf("%s %s(%g): HANG/CRASH\n", NAME[k], TWO[k] ? N2[fi] : N1[fi], x); continue; }
            double h = TWO[k] ? P2[fi](x, y) : P1[fi](x);
            if (!close2(dbl(r), h)) { kb++; bad++; if (kb <= 2) printf("%s %s(%g%s): %.17g, host %.17g\n", NAME[k], TWO[k] ? N2[fi] : N1[fi], x, TWO[k] ? ", y" : "", dbl(r), h); }
        }
        printf("libm_host: %s = %s, %d differ\n", NAME[k], TWO[k] ? N2[fi] : N1[fi], kb);
    }
    printf("libm_host: %d cases, %d differ, %d hang/crash: %s\n", n, bad, hang, bad || hang ? "FAIL" : "PASS");
    return bad || hang;
}
