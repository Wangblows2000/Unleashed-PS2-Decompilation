/* sprintf of the original newlib (0x00681230 = sprintf(buf, fmt, ...) -> _vfprintf_r 0x00683A68; EE GCC long is 64
 * bits, so integer conversions divide through libgcc2 __udivdi3 0x687780 / __umoddi3 0x687E60), translated by the tree
 * mips2c with a given mask file (tests/asm_c/run_sprintf_host.sh) and run on the host. Every case runs in a forked
 * child with a 2 s CPU limit; the output must equal the host snprintf's of the same format, `l` conversions taking the
 * 64-bit register image of the 32-bit argument (sign-extended, as every EE 32-bit operation leaves it). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <string>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef int32_t s32; typedef int64_t s64;
extern "C" u64 func_00681230(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
void ch_map(const char *psdata);

static const u32 VALS[] = {0, 1, 9, 10, 99, 100, 12345, 999999999, 1000000000, 0x7FFFFFFF, 0x80000000u, 0x80000001u,
                           0xFFFFFFFFu, 0xFFFFFFFEu, 4000000000u, 0xDEADBEEFu, 0xFFFFFFF6u, 0x9502F900u};
static const char *FMT[] = {"%u", "%d", "%i", "%x", "%X", "%o", "%lu", "%ld", "%lx", "%10u", "%-12d|", "%012d", "%+d",
                            "%.3u", "%#o", "%#x", "% d"};

int main() {
    const char *psdata = getenv("PSDATA") ? getenv("PSDATA") : "build/psdata.bin";
    int bad = 0, hang = 0, n = 0;
    for (const char *fm : FMT)
        for (u32 v : VALS) {
            char host[128];
            const char *l = strchr(fm, 'l');
            if (l) {   /* %lX: drop the l, print the 64-bit image */
                std::string f(fm); f.insert((size_t)(l - fm), "l");
                snprintf(host, sizeof host, f.c_str(), (long long)(s64)(s32)v);
            } else snprintf(host, sizeof host, fm, v);
            std::string fs = std::string(fm) + "#%u";   /* a second argument after it: the va_list walk */
            snprintf(host + strlen(host), sizeof host - strlen(host), "#%u", 0x8000000Au);
            int fd[2]; if (pipe(fd)) return 2;
            pid_t p = fork();
            if (p == 0) {
                struct rlimit rl = {2, 3}; setrlimit(RLIMIT_CPU, &rl);
                ch_map(psdata);
                u32 buf = 0x01F00000u, f = 0x01F01000u;
                memcpy((void *)(uintptr_t)f, fs.c_str(), fs.size() + 1); memset((void *)(uintptr_t)buf, 0x55, 256);
                func_00681230(buf, f, v, 0x8000000Au, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                char out[128]; strncpy(out, (const char *)(uintptr_t)buf, sizeof out - 1); out[sizeof out - 1] = 0;
                if (write(fd[1], out, sizeof out) != sizeof out) _exit(3);
                _exit(0);
            }
            close(fd[1]);
            char out[128]; ssize_t r = read(fd[0], out, sizeof out); close(fd[0]);
            int st; waitpid(p, &st, 0); n++;
            if (r != (ssize_t)sizeof out) {
                const char *why = WIFSIGNALED(st) && WTERMSIG(st) == SIGXCPU ? "HANG (2 s CPU)" : "CRASH";
                printf("%-8s %08x %s (status 0x%x)\n", fm, v, why, st); hang++; continue;
            }
            if (strcmp(out, host)) { bad++; printf("%-8s %08x DIFF \"%s\" host \"%s\"\n", fm, v, out, host); }
        }
    printf("sprintf_host: %d cases, %d differ, %d hang/crash: %s\n", n, bad, hang, bad || hang ? "FAIL" : "PASS");
    return bad || hang;
}
