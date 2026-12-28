/* Packed code pages in VRAM (included by dc_cold.c; tests/mem/l2file_host.c). A page of COLD.BIN or of a code overlay (BIN/NAME.SH4) comes from the disc as an LZ block
 * of ~41 KiB; its sectors are kept as they are in units of 4 KiB, spread over 64 KiB blocks that were victim slots: 3 pages where two slots hold 2.
 * A page-in from here is a VRAM read and a decode (~3 ms, estimated) instead of a disc read of 130-200 ms. Pages the play runs all the time go on to
 * a victim slot at their next eviction (0.1 ms a part): after PK_HOT page-ins the packed copy no longer counts as one (pk_cold).
 * Entries change with IRQs masked; a copy in either direction runs with them on and holds the entry busy. The unit map belongs to the
 * entries: a unit is free, or of exactly one entry (or of a put or a move under way). Every page out of here is checked: against COLDSUM.BIN
 * (dc_cold.c cold_fill), an overlay's against its own header (dc_overlay_unpack: ov_sum is of the pages in slots, a row for several overlays). */
#define PK_BLK   16u                         /* blocks at most */
#define PK_UNIT  4096u
#define PK_UPB   (DC_VM_FRAME / PK_UNIT)     /* units a block */
#define PK_PG    40u                         /* pages at most */
#define PK_HOT   3u
typedef struct { uint16_t pg; uint8_t n, busy, hits, dead, sct; uint32_t use; uint8_t u[PK_UPB]; } pk_ent;   /* n 0: free entry; dead: goes when it is no longer busy */
static pk_ent pk_e[PK_PG];
static uint8_t *pk_b[PK_BLK];                /* block -> VRAM, NULL none */
static uint16_t pk_fr[PK_BLK];               /* its free units */
static uint32_t pk_n, pk_use, pk_short;      /* blocks held; stamp; a page found no room since the last grow */
static uint32_t pk_hits, pk_puts, pk_drops, pk_ref, pk_ins, pk_outs;
static uint64_t pk_ns;
static uint32_t pk_out = PK_BLK;             /* the block that is being emptied (pk_shrink): nothing in it becomes free */
static uint32_t pk_free(void) { uint32_t n = 0; for (uint32_t b = 0; b < PK_BLK; b++) n += (uint32_t)__builtin_popcount(pk_fr[b]); return n; }
static pk_ent *pk_find(uint32_t pg) {
    for (uint32_t i = 0; i < PK_PG; i++) if (pk_e[i].n && !pk_e[i].dead && pk_e[i].pg == pg) return &pk_e[i];
    return NULL;
}
static int pk_has(uint32_t pg) { const int old = irq_disable(); const int r = pk_find(pg) != NULL; irq_restore(old); return r; }
static void pk_give(pk_ent *e) {             /* IRQs masked, not busy */
    for (uint32_t k = 0; k < e->n; k++) if (e->u[k] / PK_UPB != pk_out) pk_fr[e->u[k] / PK_UPB] |= (uint16_t)(1u << (e->u[k] % PK_UPB));
    e->n = 0; e->dead = 0;
}
static void pk_drop(pk_ent *e) { if (e->busy) e->dead = 1; else pk_give(e); }   /* IRQs masked */
static void pk_done(pk_ent *e) { if (!--e->busy && e->dead) pk_give(e); }      /* IRQs masked */
static void pk_lose(uint32_t pg) { const int old = irq_disable(); pk_ent *e = pk_find(pg); if (e) pk_drop(e); irq_restore(old); }
/* what the loss of an entry costs, as l2_due: ~0 nothing (a victim slot holds the page, and that one counts: pk_cold) */
static uint32_t pk_due(const pk_ent *e) { return l2_of[e->pg] && e->hits >= PK_HOT ? ~0u : l2_due(e->pg); }
static pk_ent *pk_worst(uint32_t *due) {     /* the entry to give up first, NULL = none that is not busy (IRQs masked) */
    pk_ent *w = NULL; uint32_t wd = 0;
    for (uint32_t i = 0; i < PK_PG; i++) {
        pk_ent *e = &pk_e[i];
        if (!e->n || e->busy || e->dead) continue;
        const uint32_t d = pk_due(e);
        if (!w || d > wd || (d == wd && e->use < w->use)) { w = e; wd = d; }
    }
    *due = wd;
    return w;
}
/* n units, from the blocks with the fewest free ones first, none from `not` (IRQs masked; the caller knows there are enough) */
static void pk_take(uint8_t *u, uint32_t n, uint32_t not) {
    uint32_t seen = not < PK_BLK ? 1u << not : 0;
    for (uint32_t k = 0; k < n;) {
        uint32_t b = PK_BLK, f = ~0u;
        for (uint32_t i = 0; i < PK_BLK; i++) {
            const uint32_t c = (uint32_t)__builtin_popcount(pk_fr[i]);
            if (c && c < f && !(seen >> i & 1u)) { b = i; f = c; }
        }
        if (b == PK_BLK) return;             /* cannot happen */
        seen |= 1u << b;
        for (; k < n && pk_fr[b]; k++) { const uint32_t t = (uint32_t)__builtin_ctz(pk_fr[b]); pk_fr[b] &= (uint16_t)(pk_fr[b] - 1u); u[k] = (uint8_t)(b * PK_UPB + t); }
    }
}
static uint32_t pk_sct(uint32_t pg) { return pg < DC_OVL_L2KEY ? dc_lzp_packed(pg) : dc_overlay_packed ? dc_overlay_packed(pg) : 0; }
static uint32_t pk_units(uint32_t pg) { return (pk_sct(pg) * 2048u + PK_UNIT - 1) / PK_UNIT; }   /* 0 = stored plain: not here */
/* would the page get room: free units, or those of entries worth less; spare: only of such as cost nothing */
static int pk_room(uint32_t pg, int spare) {
    const uint32_t n = pg >= L2_HEAD && pg < FK_BASE ? pk_units(pg) : 0;
    if (!n) return 0;
    if (!pk_n) { pk_short = 1; return 0; }
    const int old = irq_disable();
    uint32_t f = pk_free();
    const uint32_t d = spare ? ~0u - 1u : l2_due(pg);
    int e0 = 0;
    for (uint32_t i = 0; i < PK_PG; i++) {
        const pk_ent *e = &pk_e[i];
        if (!e->n) e0 = 1;
        else if (!e->busy && !e->dead && pk_due(e) > d) { f += e->n; e0 = 1; }
    }
    if (f < n || !e0) pk_short = 1;
    irq_restore(old);
    return f >= n && e0;
}
static uint8_t *pk_at(uint32_t u) { return pk_b[u / PK_UPB] + u % PK_UPB * PK_UNIT; }
/* the sectors of a page as they came from the disc (src 32-aligned); called by the page reader before it decodes them */
static void pk_put(uint32_t pg, const uint8_t *src, uint32_t bytes) {
    const uint32_t n = pg >= L2_HEAD ? (bytes + PK_UNIT - 1) / PK_UNIT : 0;
    if (!n || n > PK_UPB || !pk_room(pg, 0)) { pk_ref += pk_n != 0; return; }
    int old = irq_disable();
    pk_ent *e = pk_find(pg);
    if (e) { irq_restore(old); return; }     /* two readers of the same page */
    for (;;) {
        e = NULL;
        for (uint32_t i = 0; i < PK_PG && !e; i++) if (!pk_e[i].n) e = &pk_e[i];
        if (e && pk_free() >= n) break;
        uint32_t d; pk_ent *w = pk_worst(&d);
        if (!w || d <= l2_due(pg)) { pk_ref++; irq_restore(old); return; }
        pk_drop(w); pk_drops++;
    }
    pk_take(e->u, n, PK_BLK);
    e->pg = (uint16_t)pg; e->n = (uint8_t)n; e->sct = (uint8_t)(bytes / 2048); e->hits = 0; e->use = ++pk_use; e->busy = 1; e->dead = 1;   /* not found before it is written */
    irq_restore(old);
    for (uint32_t k = 0; k < n; k++) vram_put_n(pk_at(e->u[k]), src + k * PK_UNIT, ((bytes - k * PK_UNIT < PK_UNIT ? bytes - k * PK_UNIT : PK_UNIT) + 255) / 256);
    old = irq_disable();
    e->busy = 0; e->dead = 0;                /* (nobody finds a dead entry: no other holder) */
    irq_restore(old);
    pk_puts++;
}
/* page pg out of its packed copy into the frame: 0, -1 = not here. The caller checks a .cold page's sum (and calls pk_lose when it is wrong); an overlay page is checked */
static int pk_get(uint32_t pg, uint8_t *frame) {
    if (!pk_n) return -1;
    int old = irq_disable();
    pk_ent *e = pk_find(pg);
    if (e) { e->busy++; e->use = ++pk_use; if (e->hits < 255) e->hits++; }
    irq_restore(old);
    if (!e) return -1;
    const uint64_t t0 = DC_STAT_NS();
    const uint32_t bytes = e->sct * 2048u;            /* (busy: it stays as it is) */
    uint8_t *d = frame + DC_VM_FRAME - bytes;
    for (uint32_t o = 0; o < bytes; o += 256) {
        old = irq_disable();
        dc_vram_rd_lines(d + o, pk_at(e->u[o / PK_UNIT]) + o % PK_UNIT, 256 / 32);
        irq_restore(old);
    }
    old = irq_disable(); pk_done(e); irq_restore(old);
    if (pg < DC_OVL_L2KEY ? dc_lzp_page_unpack(pg, frame) < 0 : !dc_overlay_unpack || dc_overlay_unpack(pg, frame) != 0) { pk_lose(pg); return -1; }
    pk_hits++; pk_ns += DC_STAT_NS() - t0;
    return 0;
}
static int pk_cold(uint32_t pg) { const pk_ent *e = pk_n ? pk_find(pg) : NULL; return e && e->hits < PK_HOT; }   /* a victim slot with this page is a spare copy (IRQs masked) */
/* a victim slot's VRAM becomes a block */
static int pk_add(uint8_t *p) {
    const int old = irq_disable();
    uint32_t b = 0;
    while (b < PK_BLK && pk_b[b]) b++;
    if (b < PK_BLK) { pk_b[b] = p; pk_fr[b] = 0xFFFF; pk_n++; pk_ins++; pk_short = 0; }
    irq_restore(old);
    return b < PK_BLK;
}
/* one block out of the store, with its address in [lo, hi), the lowest: its units move to free ones elsewhere, entries go (worst first) until they fit.
 * Its VRAM, NULL = none could go (a copy runs). Texture backend thread, the only one that adds or takes blocks */
static uint8_t *pk_shrink(uint32_t lo, uint32_t hi) {
    int old = irq_disable();
    if (pk_out != PK_BLK) { irq_restore(old); return NULL; }   /* one is under way (the movie player takes slots too) */
    uint32_t b = PK_BLK;
    for (uint32_t i = 0; i < PK_BLK; i++) {
        const uint32_t a = (uint32_t)(uintptr_t)pk_b[i];
        if (a && a >= lo && a < hi && (b == PK_BLK || pk_b[i] < pk_b[b])) b = i;
    }
    if (b == PK_BLK) { irq_restore(old); return NULL; }
    for (uint32_t i = 0; i < PK_PG; i++) if (pk_e[i].n && pk_e[i].busy) for (uint32_t k = 0; k < pk_e[i].n; k++) if (pk_e[i].u[k] / PK_UPB == b) { irq_restore(old); return NULL; }
    for (;;) {                               /* the units in use here fit elsewhere */
        const uint32_t here = (uint32_t)__builtin_popcount(pk_fr[b]);
        if (pk_free() - here >= PK_UPB - here) break;
        uint32_t d; pk_ent *w = pk_worst(&d);
        if (!w) { irq_restore(old); return NULL; }
        pk_drop(w); pk_drops++;
    }
    pk_out = b; pk_fr[b] = 0;                /* no put takes a unit here any more */
    irq_restore(old);
    for (uint32_t i = 0; i < PK_PG; i++) for (uint32_t k = 0; k < PK_UPB; k++) {
        pk_ent *e = &pk_e[i];
        uint8_t t = 0;
        old = irq_disable();
        if (k >= e->n || e->dead || e->u[k] / PK_UPB != b) { irq_restore(old); continue; }
        if (e->busy || !pk_free()) {         /* a page-in reads it, or a put took the room meanwhile */
            if (!e->busy) { pk_drop(e); pk_drops++; }
            irq_restore(old); continue;
        }
        pk_take(&t, 1, b); e->busy = 1;
        irq_restore(old);
        uint8_t c[256] __attribute__((aligned(32)));
        for (uint32_t o = 0; o < PK_UNIT; o += 256) {
            old = irq_disable(); dc_vram_rd_lines(c, pk_at(e->u[k]) + o, 256 / 32); irq_restore(old);
            vram_put_n(pk_at(t) + o, c, 1);
        }
        old = irq_disable();
        if (e->busy == 1) e->u[k] = t;       /* the old unit: of the block that goes */
        else { pk_fr[t / PK_UPB] |= (uint16_t)(1u << (t % PK_UPB)); }   /* a page-in reads the old one now */
        pk_done(e);
        irq_restore(old);
    }
    old = irq_disable();
    pk_out = PK_BLK;
    uint32_t used = 0;
    for (uint32_t i = 0; i < PK_PG; i++) for (uint32_t k = 0; k < pk_e[i].n; k++) if (pk_e[i].u[k] / PK_UPB == b) used |= 1u << (pk_e[i].u[k] % PK_UPB);
    uint8_t *p = NULL;
    if (used) pk_fr[b] = (uint16_t)~used;     /* it stays: what is not in use is free again */
    else { p = pk_b[b]; pk_b[b] = NULL; pk_fr[b] = 0; pk_n--; pk_outs++; }
    irq_restore(old);
    return p;
}
static void pk_play(void) { const int old = irq_disable(); for (uint32_t i = 0; i < PK_PG; i++) pk_e[i].hits = 0; irq_restore(old); }
#ifndef DC_NOSTATS
static void pk_line(void) {                  /* with the "cold: rate" line, when something changed */
    static uint32_t last;
    const uint32_t now = pk_hits + pk_puts + pk_ins + pk_outs;
    if (now == last) return;
    last = now;
    uint32_t n = 0;
    for (uint32_t i = 0; i < PK_PG; i++) n += pk_e[i].n && !pk_e[i].dead;
    printf("cold: packed %lu pages in %lu blocks (%lu units free) | read %lu (%lu us each) put %lu refused %lu gone %lu | blocks taken %lu given back %lu\n",
           (unsigned long)n, (unsigned long)pk_n, (unsigned long)pk_free(), (unsigned long)pk_hits, (unsigned long)(pk_hits ? pk_ns / 1000 / pk_hits : 0),
           (unsigned long)pk_puts, (unsigned long)pk_ref, (unsigned long)pk_drops, (unsigned long)pk_ins, (unsigned long)pk_outs);
}
#endif
