/* u64-keyed open-addressing map of the original binary (insert 0x5496A0, find 0x5495C0, grow 0x5491B0; hash
 * __muldi3(key >> 4, 0x9E3779B1)), translated by the tree mips2c with a given mask file (tests/asm_c/run_hashmap_host.sh)
 * and run on the host. Its user 0x5838C0 keys edges by (max << 32 | min) of two 32-bit indices and stores
 * (index * 2 + 1) << 32 as the value: both are 64-bit register arguments (argmask column 5). The test inserts edge
 * keys that share their low word, finds each one and checks the key / value slots. The argument slots follow
 * mips2c gcc_slots from the mask rows (argv[1]). Map layout: +0 slot array (keys, then values), +4 count, +8 mask. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
extern "C" void func_005496A0(void); extern "C" void func_005495C0(void);
void ch_map(const char *psdata);
static std::vector<std::string> row(const char *masks, const char *fn) {
    FILE *f = fopen(masks, "r"); char l[512]; std::vector<std::string> r;
    if (!f) { perror(masks); exit(2); }
    while (fgets(l, sizeof l, f)) if (!strncmp(l, fn, strlen(fn)) && l[strlen(fn)] == ' ') {
        for (char *t = strtok(l, " \n"); t; t = strtok(0, " \n")) r.push_back(t);
        break;
    }
    fclose(f); return r;
}
/* argument registers a0.. -> u32 slots (mips2c gcc_slots), padded to the row's ni */
static std::vector<u32> slots(const std::vector<std::string> &rw, const u64 *v, int n) {
    static const char *R[] = {"a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3"};
    int ni = atoi(rw[1].c_str()); std::string w = rw.size() > 4 ? "," + rw[4] + "," : "";
    std::vector<u32> o;
    for (int k = 0; k < ni; k++) {
        u64 x = k < n ? v[k] : 0;
        if (w.find(std::string(",") + R[k] + ",") != std::string::npos) {
            if (o.size() == 3) o.push_back(0);
            o.push_back((u32)x); o.push_back((u32)(x >> 32));
        } else o.push_back((u32)x);
    }
    return o;
}
#define F8 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f
static u64 call(void (*fn)(void), int nf, const std::vector<u32> &s) {
    u32 a[16] = {0}; for (size_t k = 0; k < s.size() && k < 16; k++) a[k] = s[k];
    typedef u64 (*T)(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
    typedef u64 (*T0)(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
    /* x86-64: int and float arguments go in separate registers; slots past the 6th go to the stack in order, so a
     * 16-slot call is a superset of every shorter prototype as long as the callee reads only its own slots */
    return nf ? ((T)fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15], F8)
              : ((T0)fn)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15]);
}
int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: hashmap_host MASKS\n"); return 2; }
    ch_map(getenv("PSDATA") ? getenv("PSDATA") : "build/psdata.bin");
    std::vector<std::string> rin = row(argv[1], "func_005496A0"), rfind = row(argv[1], "func_005495C0");
    if (rin.size() < 5 || rfind.size() < 5) { fprintf(stderr, "hashmap_host: rows missing\n"); return 2; }
    const u32 MAP = 0x01E00000u, ARR = 0x01E01000u, MASK = 1023;
    u32 *m = (u32 *)(uintptr_t)MAP; m[0] = ARR; m[1] = 0; m[2] = MASK;
    u64 *slot = (u64 *)(uintptr_t)ARR;
    for (u32 k = 0; k <= MASK; k++) { slot[k] = ~0ull; slot[MASK + 1 + k] = 0; }
    std::vector<u64> keys;
    for (u32 lo = 3; lo < 8; lo++) for (u32 hi = lo + 1; hi < lo + 40; hi++) keys.push_back((u64)hi << 32 | lo);   /* edges */
    int bad = 0;
    for (size_t i = 0; i < keys.size(); i++) {
        u64 v[3] = {MAP, keys[i], (u64)(i * 2 + 1) << 32};
        call(func_005496A0, atoi(rin[2].c_str()), slots(rin, v, 3));
    }
    for (size_t i = 0; i < keys.size(); i++) {
        u64 v[2] = {MAP, keys[i]};
        u32 idx = (u32)call(func_005495C0, atoi(rfind[2].c_str()), slots(rfind, v, 2));
        bool ok = idx <= MASK && slot[idx] == keys[i] && slot[MASK + 1 + idx] == (u64)(i * 2 + 1) << 32;
        if (!ok && bad++ < 4)
            printf("hashmap_host: key %016llx -> slot %u (key %016llx value %016llx), expected value %016llx\n",
                   (unsigned long long)keys[i], idx, idx <= MASK ? (unsigned long long)slot[idx] : 0ull,
                   idx <= MASK ? (unsigned long long)slot[MASK + 1 + idx] : 0ull, (unsigned long long)((u64)(i * 2 + 1) << 32));
    }
    printf("hashmap_host: %zu keys, count %u, %d wrong: %s\n", keys.size(), m[1], bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
