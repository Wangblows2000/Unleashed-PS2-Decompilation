/* strtod of the original newlib (0x00682FF8 = strtod(s, endp) -> _strtod_r 0x006821A8, mprec, fp-bit soft-double),
 * translated by the tree mips2c with a given mask file (tests/asm_c/run_strtod_host.sh) and run on the host. Every
 * input runs in a forked child with a 2 s CPU limit; the result bits and end pointer must equal the host strtod's
 * (newlib's strtod and fp-bit are correctly rounded IEEE). Inputs: the strings given on the command line or, with
 * -f FILE, every decimal number in FILE (the subtitle timing scripts load_etc/movie_Subtitle_time_*.one). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/resource.h>
#include <string>
#include <vector>
typedef uint32_t u32; typedef uint64_t u64;
extern "C" u64 func_00682FF8(u32, u32, u32, u32, u32, u32, u32, u32);
void ch_map(const char *psdata);
extern unsigned long ch_calls;

int main(int argc, char **argv) {
    const char *psdata = getenv("PSDATA") ? getenv("PSDATA") : "build/psdata.bin";
    std::vector<std::string> in;
    for (int k = 1; k < argc; k++) {
        if (!strcmp(argv[k], "-f") && k + 1 < argc) {
            FILE *f = fopen(argv[++k], "rb"); if (!f) { perror(argv[k]); return 2; }
            std::string s; int c; while ((c = fgetc(f)) != EOF) s += (char)c; fclose(f);
            for (size_t i = 0; i < s.size();) {   /* printable runs that look like decimal numbers */
                size_t j = i; while (j < s.size() && (isdigit((u_char)s[j]) || s[j] == '.' || s[j] == '-' || s[j] == '+' || s[j] == 'e')) j++;
                if (j > i && j - i < 40 && isdigit((u_char)s[j - 1]) && s.find('.', i) < j) in.push_back(s.substr(i, j - i));
                i = j > i ? j : i + 1;
            }
        } else in.push_back(argv[k]);
    }
    int bad = 0, hang = 0;
    for (auto &x : in) {
        int fd[2]; if (pipe(fd)) return 2;
        pid_t p = fork();
        if (p == 0) {
            struct rlimit rl = {2, 3}; setrlimit(RLIMIT_CPU, &rl);
            ch_map(psdata);
            u32 s = 0x01F00000u, ep = 0x01F00F00u;
            memcpy((void *)(uintptr_t)s, x.c_str(), x.size() + 1); *(u32 *)(uintptr_t)ep = 0;
            u64 r = func_00682FF8(s, ep, 0, 0, 0, 0, 0, 0);
            u32 e = *(u32 *)(uintptr_t)ep - s;
            u64 msg[3] = {r, e, ch_calls}; if (write(fd[1], msg, sizeof msg) != sizeof msg) _exit(3);
            _exit(0);
        }
        close(fd[1]);
        u64 msg[3]; ssize_t n = read(fd[0], msg, sizeof msg); close(fd[0]);
        int st; waitpid(p, &st, 0);
        char *he; double hd = strtod(x.c_str(), &he); u64 hb; memcpy(&hb, &hd, 8);
        if (n != (ssize_t)sizeof msg) {
            const char *why = WIFSIGNALED(st) && WTERMSIG(st) == SIGXCPU ? "HANG (2 s CPU)" : "CRASH";
            printf("%-24s %s (status 0x%x)\n", x.c_str(), why, st); hang++; continue;
        }
        bool ok = msg[0] == hb && msg[1] == (u64)(he - x.c_str());
        double td; memcpy(&td, &msg[0], 8);
        if (!ok) bad++;
        printf("%-24s %s %016llx %.17g end %llu (host %016llx %.17g end %ld) frames %llu\n", x.c_str(), ok ? "ok  " : "DIFF",
               (unsigned long long)msg[0], td, (unsigned long long)msg[1], (unsigned long long)hb, hd, (long)(he - x.c_str()),
               (unsigned long long)msg[2]);
    }
    printf("strtod_host: %zu inputs, %d differ, %d hang/crash\n", in.size(), bad, hang);
    return bad || hang;
}
