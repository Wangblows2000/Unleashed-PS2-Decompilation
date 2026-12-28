/* Overlay residency: demand-paged SH-4 images, code-pointer patching, PS2 -> SH-4 resolution (dc_overlay.h,
 * tools/overlays.py). Original loader func_0053B870 (SLUS 0x53B870, called from func_000E8C10 at 0xE8C5C / 0xE8D14):
 * func_0053B900(path, buf) reads header + text + data to `load`; n <= 0 -> return 0; FlushCache(0) / FlushCache(2);
 * memset(buf + n, 0, hdr[+0x14]); func_00539FB0(hdr[+0x18], hdr[+0x1C], 0, 0) runs the static-initialiser table.
 * Here the read (read_ovl: the same FILEIO calls and results) skips the MIPS text: only the 0x40-byte header and the data
 * section reach `load`; the text is never executed or read (tools/overlays.py image proves it), its pages stay released.
 *
 * Paging (docs/MEMORY_FIT.md 16.4 items 9-10): every image is linked at its own window of the PAGED region
 * [DC_OVL_VA, +DC_OVL_VSIZE) (tools/overlays.py: the window, the function table, every code-pointer value and the page
 * checksums are fixed at build time). A page is read on its first touch, in the faulting thread (dc_vmem THREAD fill,
 * frames shared with .cold): from the VRAM L2 if it holds the page (dc_cold.c, keys DC_OVL_L2KEY + window page), else
 * one disc command into the frame's end, queued at the front, decoded in place (dc_lzp.c), checked against the page sum. Pages
 * of a detached overlay stay valid (its window is its own, the image never changes) and age out of the frames.
 * Code that may run with interrupts masked or in an emulated interrupt handler cannot take such a fault:
 * tests/mem/pinned.py (overlay contexts) proves at image build time that no overlay function is reached there
 * (tools/overlays.py image fails otherwise). Resident: one 64 KiB carve (both regions' function tables). */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>
#include <kos/thread.h>
#include <arch/arch.h>
#include <arch/timer.h>
#include "dc_overlay.h"
#include "dc_disc.h"
#include "dc_hwwatch.h"          /* dc_perf_gd */
#include "../mem/dc_vmem.h"   /* PAGED region (the images), dc_vm_anon_carve (tables), dc_vm_anon_release (MIPS text) */
#include "../mem/dc_lzp.h"    /* pages are packed as those of COLD.BIN */
#include "../mem/dc_cold.h"   /* dc_cold_frame_get / put: the PAGED frame pool and the VRAM L2 are shared with .cold */

extern int32_t func_0065D770(const char *path, int32_t mode);           /* sceOpen */
extern int32_t func_0065DB78(int32_t fd, int32_t off, int32_t whence);  /* sceLseek */
extern int32_t func_0065DDB8(int32_t fd, void *buf, int32_t n);         /* sceRead */
extern int32_t func_0065DA00(int32_t fd);                               /* sceClose */
extern void func_00539FB0(void *lo, void *hi, int a, int b);            /* original: run static-initialiser table [lo,hi) */
extern const unsigned game_funcs_count;                                 /* gamelink fnptr.c (image link stamp) */
void dc_trace_dump(void);

/* [0] ENM 0x008CEA00, [1] boss 0x00983B00. on: attached (the fill and the lookups use h, f, fn only while it is set).
 * tlo/thi: whole pages of the MIPS text given back after attach (a page found backed again = something touched it). */
static struct { dc_ovl_hdr h; dc_disc_file f; const dc_ovl_fn *fn; uint32_t tlo, thi; volatile int on; } res[2];
#define REGION(a) ((a) >= 0x00983B00u)
static uint8_t *tab;                     /* DC_OVL_TAB bytes: region 0 table | region 1 table | stream buffer */
static uint32_t pageins, l2ins, fill_err, rep_n, rep_l2;
static uint64_t fill_ns, rep_ns, rep_t;
extern volatile uint32_t dc_vm_fault_va;  /* src/mem/dc_vmem.c */
uint32_t dc_overlay_us(void) { return (uint32_t)(fill_ns / 1000u); }   /* time in disc page-ins (src/prof/dc_hud.c) */

static void *find(const dc_ovl_fn *t, unsigned n, uint32_t a) {
    unsigned lo = 0, hi = n;
    while (lo < hi) { unsigned m = (lo + hi) / 2; if (t[m].ps2 < a) lo = m + 1; else hi = m; }
    return lo < n && t[lo].ps2 == a ? (void *)(uintptr_t)t[lo].sh4 : 0;
}

void *dc_overlay_resolve(uint32_t a) {
    if (a < DC_OVL_LO || a >= DC_OVL_HI) return 0;
    int r = REGION(a);
    return res[r].on && a >= res[r].h.cstart && a < res[r].h.fend ? find(res[r].fn, res[r].h.nfn, a) : 0;
}

unsigned dc_overlay_hot_pages(uint32_t *va, unsigned max) {
    unsigned n = 0;
    for (int r = 0; r < 2; r++) {
        if (!res[r].on || !res[r].h.hot) continue;
        uint32_t np = (res[r].h.hot + DC_VM_FRAME - 1) / DC_VM_FRAME;
        for (uint32_t k = 0; k < np && k < res[r].h.npages && n < max; k++) va[n++] = res[r].h.va + k * DC_VM_FRAME;
    }
    return n;
}

int dc_overlay_contains(uint32_t a) {
    for (int r = 0; r < 2; r++)
        if (res[r].on && a - res[r].h.va < res[r].h.code) return 1;
    return 0;
}

void dc_ovl_missing(const char *name) {
    dc_trace_dump();
    printf("GAME: MISSING %s (called from an overlay image; tools/overlays.py roots)\n", name);
    arch_exit();
}

void *dc_ovl_thunk_target(uint32_t a) {
    void *f = dc_overlay_resolve(a);
    if (f) return f;
    dc_trace_dump();
    int r = REGION(a);
    printf("GAME: call to overlay function %08lx, resident in that region: %s\n", (unsigned long)a, res[r].on ? res[r].h.name : "none");
    arch_exit();
    return 0;
}

/* Main-code references to overlay functions: gamelink stubs.c thunks load r1 = PS2 address and jump here. The call's
 * arguments (r4-r7, fr4-fr11, stack) and PR are kept; the resolved function is entered by a jump, so it returns to the
 * thunk's caller. 14 words pushed (8-byte stack alignment kept). */
__asm__(
"	.section .text.dc_ovl_tramp,\"ax\"\n"
"	.align 2\n"
"	.global _dc_ovl_tramp\n"
"_dc_ovl_tramp:\n"
"	sts.l	pr, @-r15\n"
"	add	#-4, r15\n"
"	mov.l	r4, @-r15\n"
"	mov.l	r5, @-r15\n"
"	mov.l	r6, @-r15\n"
"	mov.l	r7, @-r15\n"
"	fmov.s	fr4, @-r15\n"
"	fmov.s	fr5, @-r15\n"
"	fmov.s	fr6, @-r15\n"
"	fmov.s	fr7, @-r15\n"
"	fmov.s	fr8, @-r15\n"
"	fmov.s	fr9, @-r15\n"
"	fmov.s	fr10, @-r15\n"
"	fmov.s	fr11, @-r15\n"
"	mov.l	1f, r0\n"
"	jsr	@r0\n"
"	mov	r1, r4\n"
"	fmov.s	@r15+, fr11\n"
"	fmov.s	@r15+, fr10\n"
"	fmov.s	@r15+, fr9\n"
"	fmov.s	@r15+, fr8\n"
"	fmov.s	@r15+, fr7\n"
"	fmov.s	@r15+, fr6\n"
"	fmov.s	@r15+, fr5\n"
"	fmov.s	@r15+, fr4\n"
"	mov.l	@r15+, r7\n"
"	mov.l	@r15+, r6\n"
"	mov.l	@r15+, r5\n"
"	mov.l	@r15+, r4\n"
"	add	#4, r15\n"
"	lds.l	@r15+, pr\n"
"	jmp	@r0\n"
"	nop\n"
"	.align 2\n"
"1:	.long	_dc_ovl_thunk_target\n"
"	.text\n");

/* released MIPS text pages of region r that are backed again (touched since the release: read or written) */
static unsigned text_touched(int r) {
    unsigned n = 0;
    for (uint32_t a = res[r].tlo; a < res[r].thi; a += DC_VM_FRAME) n += dc_vm_anon_peek(a, 0) == 1;
    return n;
}

/* THREAD fill of the overlay windows (dc_vm_add_paged): page `va` of the attached overlay whose window holds it. */
static int disc_read(uint32_t lba, uint32_t nsct, void *buf) {
    dc_disc_req q;
    memset(&q, 0, sizeof q);
    q.lba = lba; q.nsct = nsct; q.buf = buf;
    if (dc_disc_submit(&q, 1) == 0) return dc_disc_wait(&q);
    return dc_disc_read_lba(lba, nsct, buf);
}
/* always on: one line per >= 2 s with page-ins (steady phases print nothing). disc = read from the disc, l2 = copied
 * from the VRAM L2 (dc_cold.c: overlay pages cycle through it like .cold pages) */
static void report(void) {
    uint64_t now = timer_ns_gettime64();
    if (!rep_t) rep_t = now;
    if (now - rep_t < 2000000000ull) return;
    uint32_t ms = (uint32_t)((now - rep_t) / 1000000u), n = rep_n + rep_l2;
    printf("OVL: rate %lu.%lu pi/s (%lu disc + %lu l2 in %lu ms; total disc %lu l2 %lu, fill %lu ms, %lu us each) | released text pages touched %u/%u\n",
           (unsigned long)(n * 1000 / ms), (unsigned long)(n * 10000 / ms % 10), (unsigned long)rep_n, (unsigned long)rep_l2,
           (unsigned long)ms, (unsigned long)pageins, (unsigned long)l2ins, (unsigned long)(fill_ns / 1000000u),
           (unsigned long)(rep_n ? rep_ns / 1000u / rep_n : 0), text_touched(0) + text_touched(1),
           (unsigned)((res[0].thi - res[0].tlo + res[1].thi - res[1].tlo) / DC_VM_FRAME));
    rep_t = now; rep_n = 0; rep_l2 = 0; rep_ns = 0;
}
/* page pg of h on the disc: its sectors behind code_off (*sct) and their number; *plain: stored as it is. 0 = the header makes no sense */
static uint32_t pg_sct(const dc_ovl_hdr *h, uint32_t pg, uint32_t *sct, int *plain) {
    uint32_t s = 0;
    for (uint32_t k = 0; k < pg; k++) s += ((h->pk[k] & ~DC_LZP_RAW) + 2047) / 2048;
    const uint32_t n = h->pk[pg] & ~DC_LZP_RAW;
    *sct = s; *plain = (h->pk[pg] & DC_LZP_RAW) != 0;
    return n <= DC_VM_FRAME ? (n + 2047) / 2048 : 0;
}
static uint8_t *pg_dst(void *dst, uint32_t nsct, int plain) { return plain ? dst : (uint8_t *)dst + DC_VM_FRAME - nsct * 2048; }
/* the page's sectors are where pg_dst says: decoded in place, the rest of the frame cleared, checked. 0 = right */
static int pg_unpack(const dc_ovl_hdr *h, uint32_t pg, void *dst) {
    uint32_t sct, s = 0; int plain;
    const uint32_t left = h->code - pg * DC_VM_FRAME, len = left < DC_VM_FRAME ? left : DC_VM_FRAME, in = h->pk[pg] & ~DC_LZP_RAW;
    if (!pg_sct(h, pg, &sct, &plain) || (plain && in != len)) return -1;
    if (!plain) {
        uint8_t side[DC_LZP_SIDE] __attribute__((aligned(4)));
        if (dc_lzp_decode(dst, len, (const uint8_t *)dst + DC_VM_FRAME - in, in, side)) return -1;
    }
    if (len < DC_VM_FRAME) memset((uint8_t *)dst + len, 0, DC_VM_FRAME - len);
    for (const uint32_t *w = dst, *e = w + len / 4; w < e; w++) s = ((s << 5 | s >> 27) ^ *w) * 0x9E3779B1u;   /* tools/overlays.py page_sum */
    return s == h->sum[pg] ? 0 : -1;
}
/* the resident overlay whose window holds the page of this key; NULL = none */
static const dc_ovl_hdr *key_hdr(uint32_t key, uint32_t *pg) {
    for (int r = 0; r < 2; r++) if (res[r].on && (*pg = key - DC_OVL_L2KEY - (res[r].h.va - DC_OVL_VA) / DC_VM_FRAME) < res[r].h.npages) return &res[r].h;
    return NULL;
}
uint32_t dc_overlay_packed(uint32_t key) {
    uint32_t pg, sct, n; int plain;
    const dc_ovl_hdr *h = key_hdr(key, &pg);
    return h && (n = pg_sct(h, pg, &sct, &plain)) && !plain ? n : 0;
}
int dc_overlay_unpack(uint32_t key, void *dst) {
    uint32_t pg;
    const dc_ovl_hdr *h = key_hdr(key, &pg);
    return h ? pg_unpack(h, pg, dst) : -1;
}
static int ovl_fill(void *dst, uint32_t va, uint32_t len, void *arg) {
    (void)arg;
    for (int r = 0; r < 2; r++) {
        const dc_ovl_hdr *h = &res[r].h;
        if (!res[r].on || va - h->va >= h->npages * DC_VM_FRAME) continue;
        const uint32_t pg = (va - h->va) / DC_VM_FRAME, key = DC_OVL_L2KEY + (va - DC_OVL_VA) / DC_VM_FRAME;
        uint32_t sct; int rc, plain, tries = 0;
        if (len != DC_VM_FRAME) return -1;
        if ((rc = dc_cold_frame_get(dst, key, dc_vm_fault_va - va)) >= 0) { l2ins++; rep_l2++; report(); return rc; }
        const uint32_t nsct = pg_sct(h, pg, &sct, &plain);
        uint64_t t0 = timer_ns_gettime64();
again:
        if (!nsct || disc_read(res[r].f.lba + h->code_off / 2048 + sct, nsct, pg_dst(dst, nsct, plain))) {
            fill_err++; printf("OVL: %s page %lu: read error\n", h->name, (unsigned long)pg); return -1;
        }
        uint64_t d = timer_ns_gettime64() - t0;
        if (!plain && dc_lzp_got) dc_lzp_got(key, pg_dst(dst, nsct, plain), nsct * 2048);
        if (pg_unpack(h, pg, dst)) {
            fill_err++;
            dc_perf_gd[2]++;
            if (dc_lzp_got) dc_cold_packed_bad(key);
            printf("OVL: %s page %lu: does not decode or wrong checksum, read %d\n", h->name, (unsigned long)pg, tries + 1);
            if (++tries < 6) goto again;
            return -1;
        }
        dc_cold_frame_put(dst, key);
        pageins++; fill_ns += d; rep_n++; rep_ns += d;
        /* names the code that pages from the disc, as "cold: pi" does (tools/overlays.py hot reads it) */
        printf("OVL: pi %lu %08lx disc\n", (unsigned long)(key - DC_OVL_L2KEY), (unsigned long)dc_vm_fault_va);
        report();
        return 0;
    }
    fill_err++;
    printf("OVL: fault at %08lx: no attached overlay holds that window (call into a detached overlay)\n", (unsigned long)va);
    return -1;
}
unsigned dc_overlay_pages(uint32_t *key) {
    if (!res[0].on) return 0;
    *key = DC_OVL_L2KEY + (res[0].h.va - DC_OVL_VA) / DC_VM_FRAME;
    return res[0].h.npages;
}
int dc_overlay_page_submit(uint32_t key, void *dst, dc_disc_req *q) {
    uint32_t pg, sct, n; int plain;
    const dc_ovl_hdr *h = key_hdr(key, &pg);
    if (h != &res[0].h || !(n = pg_sct(h, pg, &sct, &plain))) return -1;
    memset(q, 0, sizeof *q);
    q->lba = res[0].f.lba + h->code_off / 2048 + sct; q->nsct = n; q->buf = pg_dst(dst, n, plain); q->opt = 1;   /* (a read-ahead) */
    return dc_disc_submit(q, DC_DISC_AHEAD);
}
int dc_overlay_page_ok(uint32_t key, void *dst) {
    uint32_t pg, sct, n; int plain;
    const dc_ovl_hdr *h = key_hdr(key, &pg);
    if (h != &res[0].h || !(n = pg_sct(h, pg, &sct, &plain))) return 0;
    if (!plain && dc_lzp_got) dc_lzp_got(key, pg_dst(dst, n, plain), n * 2048);
    return !pg_unpack(h, pg, dst);                        /* (the caller takes a wrong page's packed copy back) */
}
/* registered before main (no TLB miss can see a half-written region entry); frames come from dc_cold_init's pool */
__attribute__((constructor)) static void ovl_region(void) {
    if (dc_vm_add_paged(DC_OVL_VA, DC_OVL_VSIZE, NULL, ovl_fill, NULL)) printf("OVL: paged region setup failed\n");
}

/* Patch-table records [off, off + n * sz) of region r's file; fn(record) each. Whole sectors in as few commands as the buffer allows: the
 * tables follow each other on the disc, and a command per sector cost the attach 34 of them. buf: 32-byte aligned, cap >= 2 sectors.
 * keep: the sector two tables share stays for the next call with the same buffer (reading it again is a step back: a seek). 0 ok */
static uint32_t keep;                                    /* file sector the last call left at buf + 0 (0 = none: that is the header) */
static int stream(int r, uint32_t off, uint32_t n, uint32_t sz, void (*fn)(const uint32_t *), uint8_t *buf, uint32_t cap) {
    uint32_t first = off / 2048, next = first;           /* sectors [first, next) are in buf */
    const uint32_t end = (off + n * sz + 2047) / 2048;
    if (keep && keep == first) next++;
    else if (off % 2048 && n) {                           /* shared with the function table: in the sector cache */
        if (dc_disc_read_bytes(&res[r].f, off, 2048 - off % 2048, buf + off % 2048)) return -1;
        next++;
    }
    for (uint32_t i = 0; i < n; ) {
        const uint32_t held = next - first, room = cap / 2048 - held, k = end - next < room ? end - next : room;
        if (k && disc_read(res[r].f.lba + next, k, buf + held * 2048)) return -1;
        next += k;
        for (; i < n && off + (i + 1) * sz <= next * 2048; i++) fn((const uint32_t *)(buf + (off + i * sz - first * 2048)));
        if (next - first > 1) memcpy(buf, buf + (next - 1 - first) * 2048, 2048);   /* the last one: a record that crosses the end */
        first = keep = next - 1;
    }
    return 0;
}
/* the free part of the table block: region 1's function table too while no boss overlay is resident */
static uint8_t *sbuf(int r, uint32_t *cap) {
    const uint32_t o = r || res[1].on ? DC_OVL_TABBUF : DC_OVL_TAB1;
    *cap = DC_OVL_TAB - o;
    return tab + o;
}
static void own_set(const uint32_t *p) { if (p[1]) *(volatile uint32_t *)(uintptr_t)p[0] = p[1]; }
static void main_set(const uint32_t *p) { if (p[1]) *(volatile uint32_t *)(uintptr_t)p[0] = p[1]; }
static void main_back(const uint32_t *p) { *(volatile uint32_t *)(uintptr_t)p[0] = p[2]; }   /* back to PS2 addresses */

static void detach(int r) {
    if (!res[r].on) return;
    const dc_ovl_hdr *h = &res[r].h;
    res[r].on = 0;                       /* first: its function table is the buffer (the caller loads the next one there) */
    if (stream(r, h->main_off, h->nmain, sizeof(dc_ovl_main), main_back, tab + (r ? DC_OVL_TAB1 : 0), r ? DC_OVL_TAB - DC_OVL_TAB1 : DC_OVL_TAB1)) {
        dc_trace_dump(); printf("OVL: %s: read error restoring main-data code pointers\n", h->name); arch_exit();
    }
    res[r].tlo = res[r].thi = 0;
}

/* BIN/<NAME>.SH4 (name from the MWo3 header +0x20, e.g. "ENM_DAY.BIN"): header + function table -> res[r]; 0 ok */
static int load_image(const char *mwo3, uint32_t id, uint32_t load, int r) {
    char nm[24], path[40]; unsigned k = 0;
    while (k < 16 && mwo3[k] && mwo3[k] != '.') { nm[k] = mwo3[k]; k++; }
    nm[k] = 0;
    snprintf(path, sizeof path, "BIN/%s.SH4", nm);
    if (!tab && !(tab = dc_vm_anon_carve(DC_OVL_TAB)) && !(tab = memalign(32, DC_OVL_TAB))) {
        printf("OVL: %s: no memory for the %u B table block\n", path, DC_OVL_TAB); return -1;
    }
    dc_disc_file f; dc_ovl_hdr *h = (dc_ovl_hdr *)(tab + DC_OVL_TABBUF);
    const uint32_t cap = r ? DC_OVL_TABBUF - DC_OVL_TAB1 : DC_OVL_TAB1;
    if (dc_disc_open(path, &f)) { printf("OVL: %s not on the disc\n", path); return -1; }
    if (dc_disc_read_bytes(&f, 0, sizeof *h, h) || h->magic != DC_OVL_MAGIC || h->id != id || h->load != load
        || h->va < DC_OVL_VA || h->va + h->npages * DC_VM_FRAME > DC_OVL_VA + DC_OVL_VSIZE || h->npages > DC_OVL_MAXPG
        || !h->npages || h->code > h->npages * DC_VM_FRAME || h->nfn * sizeof(dc_ovl_fn) > cap || h->code_off % 2048 || h->code_off > f.size
        || h->main_off + h->nmain * sizeof(dc_ovl_main) > f.size) { printf("OVL: %s: bad header\n", path); return -1; }
    uint32_t last, before; int plain;
    if ((last = pg_sct(h, h->npages - 1, &before, &plain)) == 0 || h->code_off + (before + last) * 2048 > f.size) { printf("OVL: %s: bad page sizes\n", path); return -1; }
    if (h->main_sig != (uint32_t)(uintptr_t)dc_ovl_missing || h->main_nfn != game_funcs_count) {
        printf("OVL: %s is linked against another main ELF (dc_ovl_missing %08lx, %lu functions; this ELF %08lx, %u)\n", path,
               (unsigned long)h->main_sig, (unsigned long)h->main_nfn, (unsigned long)(uintptr_t)dc_ovl_missing, game_funcs_count);
        return -1;
    }
    dc_ovl_fn *fn = (dc_ovl_fn *)(tab + (r ? DC_OVL_TAB1 : 0));
    res[r].h = *h;   /* the stream buffer is reused below */
    if (dc_disc_read_bytes(&f, res[r].h.fn_off, res[r].h.nfn * sizeof *fn, fn)) { printf("OVL: %s: read error\n", path); return -1; }
    res[r].f = f; res[r].fn = fn;
    __asm__ volatile("" : : : "memory");   /* h, f, fn complete before a fill or lookup in another thread sees `on` */
    res[r].on = 1;
    printf("OVL: %s SH-4 image at 0x%08lx: %lu B code + 0 B bss (%lu pages, demand-paged from %s), %lu functions, table %lu B resident\n",
           res[r].h.name, (unsigned long)res[r].h.va, (unsigned long)res[r].h.code, (unsigned long)res[r].h.npages, path,
           (unsigned long)res[r].h.nfn, (unsigned long)(res[r].h.nfn * sizeof *fn));
    return 0;
}

extern void dc_nncull_classes_new(void) __attribute__((weak));   /* dc_nncull.c: class answers kept by vtable address */
static int attach(char *buf) {
    uint32_t *hd = (uint32_t *)buf, id = hd[1], load = hd[2];
    if (hd[0] != 0x336F574Du || load != (uint32_t)(uintptr_t)buf || load < DC_OVL_LO || load >= DC_OVL_HI) {
        printf("OVL: not an MWo3 overlay at %p (id %lu load %08lx)\n", buf, (unsigned long)id, (unsigned long)load); return -1;
    }
    int r = REGION(load);
    const dc_ovl_hdr *h = &res[r].h;
    /* The overlay that is resident already (most stage changes): header, function table and the patched words of main data are what an
     * attach would make them, so only the words of its own data, which the read just rewrote, are set again. */
    const int same = res[r].on && h->id == id && h->load == load;
    if (!same) {
        if (dc_nncull_classes_new) dc_nncull_classes_new();   /* other classes at the same addresses */
        keep = 0;
        detach(r);   /* the region's previous overlay: its PS2 image is being overwritten (as on the PS2) */
        if (load_image(buf + 0x20, id, load, r)) return -1;
    }
    uint32_t cap; uint8_t *b = sbuf(r, &cap);
    keep = 0;                            /* another file, or the buffer was written to */
    if (stream(r, h->own_off, h->nown, sizeof(dc_ovl_own), own_set, b, cap) || (!same && stream(r, h->main_off, h->nmain, sizeof(dc_ovl_main), main_set, b, cap))) {
        printf("OVL: %s: read error (code-pointer tables)\n", h->name); res[r].on = 0; return -1;
    }
    /* The MIPS text [cstart, cend) is never executed and never read (tools/overlays.py image: no load or store of the
     * game's code reaches it, no data word points into it except function entries): its whole pages go back to the pool. */
    uint32_t lo = (h->cstart + DC_VM_FRAME - 1) & ~(DC_VM_FRAME - 1), hi = h->cend & ~(DC_VM_FRAME - 1), rel = 0;
    if (hi > lo) { rel = dc_vm_anon_release(lo, hi - lo); res[r].tlo = lo; res[r].thi = hi; }
    printf("OVL: %s resident (%lu image + %lu main-data code pointers, %lu unresolved); MIPS text pages %08lx-%08lx released: %lu frames\n",
           h->name, (unsigned long)h->nown, (unsigned long)h->nmain, (unsigned long)h->unres, (unsigned long)lo, (unsigned long)hi, (unsigned long)rel);
    return 0;
}

/* func_0053B900(path, buf) (open; size = lseek end; lseek 0; read size; close) without the MIPS text: header, then (an
 * MWo3 file whose size is 0x40 + text + data) lseek past the text and read the data section in place. Same results:
 * 0 (open failed / empty file), the read's negative result, -1 for a short read, else the file size (the caller's bss
 * memset starts there). Any other file is read whole, as the original does. */
static int32_t read_ovl(const char *path, char *buf) {
    int32_t fd = func_0065D770(path, 1), n = 0;
    if (fd < 0) return 0;
    int32_t size = func_0065DB78(fd, 0, 2);
    func_0065DB78(fd, 0, 0);
    if (size > 0) {
        int32_t h = size < 0x40 ? size : 0x40, r = func_0065DDB8(fd, buf, h), skip = 0;
        n = r < 0 ? r : r != h ? -1 : size;
        const uint32_t *hd = (const uint32_t *)buf;
        if (n == size && size > 0x40 && hd[0] == 0x336F574Du && 0x40u + hd[3] + hd[4] == (uint32_t)size) skip = (int32_t)hd[3];
        if (n == size && size > 0x40) {
            r = func_0065DB78(fd, 0x40 + skip, 0) != 0x40 + skip ? -1 : func_0065DDB8(fd, buf + 0x40 + skip, size - 0x40 - skip);
            n = r < 0 ? r : r != size - 0x40 - skip ? -1 : size;
        }
    }
    func_0065DA00(fd);
    return n;
}

/* func_0053B870(path, buf), same steps; the SH-4 image is attached between the read and the init table. FlushCache(0/2)
 * is dropped (the MIPS text is never executed; SH-4 pages are written back / synced by dc_vmem at each page-in). */
/* Entry points only the overlay images call (their links resolve them as absolute main-ELF symbols, tools/overlays.py
 * image): referenced from dc_overlay_load so --gc-sections keeps them in the main image. */
void *const dc_ovl_exports[] = { (void *)dc_ovl_missing };
int32_t dc_overlay_load(const char *path, char *buf) {
    __asm__ volatile("" : : "r"(dc_ovl_exports));
    {   /* the region's released MIPS text pages, before the read rewrites them: touched while the overlay was resident? */
        uint32_t b = (uint32_t)(uintptr_t)buf;
        int r = REGION(b);
        unsigned t = b >= DC_OVL_LO && b < DC_OVL_HI && res[r].on ? text_touched(r) : 0;
        if (t) printf("OVL: %s: %u released MIPS text pages were touched while it was resident\n", res[r].h.name, t);
    }
    int32_t n = read_ovl(path, buf);
    if (n <= 0) {   /* the caller (MActionSonic state 0) retries every frame: report the first few */
        static int nfail;
        if (nfail++ < 4)   /* sceOpen 0x65D770 fails before the RPC when FILEIO init (flag 0x77C00C) stored an IOP version
                            * (0x8A8E28) that is neither the EE library's "3100" (0x77BF5C) nor *(0x77C020) (0x65D478) */
            printf("OVL: read '%s' failed (%ld); FILEIO init %ld, IOP version '%.4s', EE library '%.4s'\n", path, (long)n,
                   (long)*(volatile int32_t *)0x77C00C, (const char *)0x8A8E28, (const char *)0x77BF5C);
        return 0;
    }
    if (attach(buf)) {   /* no translated code for this overlay: running its init table would jump to MIPS code */
        dc_trace_dump(); printf("GAME: MISSING overlay image for %s\n", path); arch_exit();
    }
    int32_t bss = *(int32_t *)(buf + 0x14);
    if (bss) memset(buf + n, 0, bss);
    func_00539FB0(*(void **)(buf + 0x18), *(void **)(buf + 0x1C), 0, 0);
    return 1;
}
