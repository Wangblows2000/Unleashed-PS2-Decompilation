/* Host test: lending the unused SPU2 mirror (src/aica/aica_sd.c dc_aica_ram_alloc / _free and the reclaim before a
 * VoiceTrans). AICA_SD_SRC is included against tests/aica/hoststub; sound RAM is a 2 MiB array. A fake L3 owner takes
 * 64 KiB blocks, fills each with its own pattern and implements dc_cold_l3_release_range (checks its pattern, frees).
 * A seeded sequence of SE bank loads as the game makes them (a stack from SPU2 0x20000 in VoiceTrans chunks, reset at
 * a scene change), block allocations and frees runs. Checked: no sound RAM write ever lands in a lent block; lent
 * blocks never overlap each other or the SPU2 range written so far, stay inside the mirror, and keep their bytes
 * until freed; blocks are lent while there is room (capacity printed). Exit status 1 on any violation. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include AICA_SD_SRC

static uint8_t aram[2 << 20];
#define NS 40
static struct { uint32_t off, len, pat; } slot[NS];
static int nslot;
static long viol, reclaimed, allocs, fails;
static uint32_t sound_hi;                /* AICA offset past the highest byte sound wrote */
static void wrote(uintptr_t to, size_t n) {
    for (int i = 0; i < nslot; i++)
        if (to < slot[i].off + slot[i].len && to + n > slot[i].off) {
            if (viol++ < 5) fprintf(stderr, "sound write %#lx+%#lx into lent block %#lx\n", (unsigned long)to, (unsigned long)n, (unsigned long)slot[i].off);
        }
    if (to >= 0x1000 && to + n > sound_hi && to < 0x1000 + (SPU_HI - SPU_LO) / 16 * 14) sound_hi = (uint32_t)(to + n);
}
static void *loc(uintptr_t a) {
    if (a >= SPU_RAM_UNCACHED_BASE && a < SPU_RAM_UNCACHED_BASE + sizeof aram) { wrote(a - SPU_RAM_UNCACHED_BASE, 4); return aram + (a - SPU_RAM_UNCACHED_BASE); }
    static uint8_t regs[0x10000];
    if (a >= 0xA0700000u && a < 0xA0700000u + sizeof regs) return regs + (a - 0xA0700000u);
    fprintf(stderr, "G2 access outside sound RAM / registers: %#lx\n", (unsigned long)a); exit(2);
}
void g2_write_8(uintptr_t a, uint8_t v) { memcpy(loc(a), &v, 1); }
void g2_write_16(uintptr_t a, uint16_t v) { memcpy(loc(a), &v, 2); }
void g2_write_32(uintptr_t a, uint32_t v) { memcpy(loc(a), &v, 4); }
uint32_t g2_read_32(uintptr_t a) { static uint8_t r[4]; (void)a; return r[0]; }
void spu_init(void) {}
void spu_memload(uintptr_t to, void *from, size_t n) { wrote(to, n); memcpy(aram + to, from, n); }
static uint32_t heap = 0x1000;
int snd_mem_init(uint32_t reserve) { heap = reserve; return 0; }
uint32_t snd_mem_malloc(size_t n) { uint32_t r = heap; heap += (uint32_t)((n + 31) & ~31u); return r; }
uint32_t snd_mem_available(void) { return (uint32_t)sizeof aram - heap; }
static uint64_t clk;
uint64_t timer_us_gettime64(void) { return clk += 7; }
void timer_spin_delay_us(unsigned us) { (void)us; }

static int pat_ok(int i) {
    for (uint32_t k = 0; k < slot[i].len; k += 4) { uint32_t v; memcpy(&v, aram + slot[i].off + k, 4); if (v != (slot[i].pat ^ k)) return 0; }
    return 1;
}
static void slot_drop(int i) {
    if (!pat_ok(i) && viol++ < 5) fprintf(stderr, "lent block %#lx lost its bytes\n", (unsigned long)slot[i].off);
    dc_aica_ram_free(slot[i].off);
    slot[i] = slot[--nslot];
}
void dc_cold_l3_release_range(uint32_t off, uint32_t len) {   /* the owner's reclaim hook */
    for (int i = 0; i < nslot; i++) if (slot[i].off < off + len && slot[i].off + slot[i].len > off) { slot_drop(i--); reclaimed++; }
}
static uint64_t rs;
static uint32_t rnd(uint32_t n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(rs >> 33) % n; }

int main(int argc, char **argv) {
    long steps = argc > 1 ? atol(argv[1]) : 4000; rs = argc > 2 ? strtoull(argv[2], 0, 0) : 1;
    aica_sd_init();
    const uint32_t mlo = map(SPU_LO), mhi = mlo + (SPU_HI - SPU_LO) / 16 * 14;
    static uint8_t buf[0x10000];
    uint32_t top = SPU_LO, maxslots = 0;
    for (long s = 0; s < steps; s++) {
        int a = (int)rnd(100);
        if (a < 45) {                                     /* take a 64 KiB block */
            uint32_t al = rnd(2) ? 32 : 0x10000, off = dc_aica_ram_alloc(0x10000, al);
            allocs++;
            if (!off) { fails++; continue; }
            if (off < mlo || off + 0x10000 > mhi || (off & (al - 1))) { viol++; fprintf(stderr, "block %#lx outside the mirror / misaligned\n", (unsigned long)off); }
            if (off < sound_hi) { viol++; fprintf(stderr, "block %#lx below sound data %#lx\n", (unsigned long)off, (unsigned long)sound_hi); }
            for (int i = 0; i < nslot; i++) if (slot[i].off < off + 0x10000 && slot[i].off + slot[i].len > off) { viol++; fprintf(stderr, "blocks overlap\n"); }
            if (nslot == NS) { dc_aica_ram_free(off); continue; }
            slot[nslot].off = off; slot[nslot].len = 0x10000; slot[nslot].pat = rnd(0xFFFFFFFFu);
            for (uint32_t k = 0; k < 0x10000; k += 4) { uint32_t v = slot[nslot].pat ^ k; memcpy(aram + off + k, &v, 4); }
            nslot++;
            if ((uint32_t)nslot > maxslots) maxslots = (uint32_t)nslot;
        } else if (a < 65) {                              /* give one back */
            if (nslot) slot_drop((int)rnd((uint32_t)nslot));
        } else {                                          /* an SE bank load: VoiceTrans chunks on the stack */
            if (rnd(12) == 0) top = SPU_LO;               /* scene change: the bank stack starts over */
            uint32_t size = (1 + rnd(24)) * 0x4000;
            if (top + size > SPU_HI) { top = SPU_LO; continue; }
            for (uint32_t done = 0; done < size;) {
                uint32_t n = size - done > 0x10000 ? 0x10000 : size - done;
                for (uint32_t b = 0; b < n; b += 16) { buf[b] = (uint8_t)(AICA_BLK_MARK | rnd(16)); buf[b + 1] = rnd(8) ? 0 : 1; for (int i = 2; i < 16; i++) buf[b + i] = (uint8_t)rnd(256); }
                aica_sd_voice_trans(0, 0, buf, top + done, n);
                done += n;
            }
            top += size;
        }
        for (int i = 0; i < nslot; i++) if (!pat_ok(i)) { if (viol++ < 5) fprintf(stderr, "lent block %#lx corrupted\n", (unsigned long)slot[i].off); slot[i].pat = 0; }
    }
    fprintf(stderr, "host_aram_lend: %s: %ld allocations (%ld refused), at most %u blocks lent at once, %ld reclaimed by bank loads, reclaim calls %u, violations %ld\n",
            viol ? "FAIL" : "PASS", allocs, fails, maxslots, reclaimed, (unsigned)aica_sd_stats.reclaims, viol);
    return viol || !maxslots || !reclaimed ? 1 : 0;
}
