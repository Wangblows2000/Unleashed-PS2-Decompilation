/* gs_pvr_run.h: whole upload packets recognised as the ones a set was made from (gs_pvr_set.h; included in src/pvr/gs_pvr.c).
 * The packet (func_00534AB0 / func_00535080 write it once per texture; the main chain calls it): per transfer
 *   cnt 6 | 5, DIRECT: A+D tag, BITBLTBUF, TRXPOS (first transfer of a packet only), TRXREG, TRXDIR, IMAGE tag;  ref: the data
 * then ret.  gs_pvr_upl_run takes the whole of it in one step when the uploads it makes are the ones its set holds:
 *  - the packet: every word is read and compared with the set's (run_diff), so it names the same GS addresses,
 *    formats, sizes and source addresses whatever wrote it or moved it since;
 *  - the source: the asset's stub (PVN1 magic, check = hash of its block: records with the hash of each transfer's
 *    pixels, block offset, span) is read and still the one the set was made from.  The leaf's data is written once by the asset load
 *    before the stub's address reaches the game, and nothing writes it after (docs/PVR.md "Native leaves"): it is what fpm /
 *    cfm already rest on for every single transfer.  Memory given to another asset has another stub or none; pages that
 *    move or are compressed keep their addresses and bytes; a CLUT the game changes comes from another source address
 *    (another packet) or overwrites the stub;
 *  - the address: the game sends one asset to several GS addresses (one packet each). A set that is asleep as a whole is
 *    moved to the address the packet names (rs_move: the block range, DBP and the ghosts' TBP0, all an upload keeps of its
 *    address), what the park did with the VRAM of a released upload; a set with a live member stays where it is;
 *  - the uploads: a member is live only while nothing was uploaded or rendered over its blocks, and asleep it is the released
 *    upload itself.  A set ends when one of its members is freed for real.
 *  - no DT binding and no render target content in the way (both make an upload change more than uploads).
 * Anything else goes transfer by transfer through dc_gs_gif_stream, as the chain walker sends it, and makes a set. */
#define PK_N 256u
#define PK_H(a) (((a) >> 5 ^ (a) >> 11 ^ (a) >> 17) & (PK_N - 1))
static uint32_t pk_at[PK_N];           /* packet address -> 1 + set */
static uint8_t pk_set[PK_N];
static uint32_t rs_hand;
/* 0: the packet at q is the set's, RD_DBP: but for the destination addresses, RD_NO: another one */
enum { RD_NO = 1, RD_DBP };
static uint32_t run_diff(const uint32_t *q, const rset_t *S1) {
    uint32_t f = S1->xpos, a = 0;
    for (const rst_t *t = S1->t, *e = t + S1->n; t != e; t++, f >>= 1) {
        const uint32_t x = f & 1;
        uint32_t d = (q[0] ^ (0x10000005u + x)) | q[1] | q[2] | (q[3] ^ (0x51000005u + x)) | (q[4] ^ (3 + x)) | (q[5] ^ 0x10000000u) | (q[6] ^ 0xE) | q[7];
        a |= q[9] ^ t->bb;
        d |= q[8] | ((q[9] ^ t->bb) & ~0x3FFFu) | (q[10] ^ 0x50) | q[11];
        if (x) { d |= q[12] | q[13] | (q[14] ^ 0x51) | q[15]; q += 4; }
        d |= ((q[12] | q[13] << 16) ^ t->rr) | (q[14] ^ 0x52) | q[15] | q[16] | q[17] | (q[18] ^ 0x53) | q[19];
        d |= ((q[20] & ~0x8000u) ^ t->nl) | (q[21] ^ 0x08000000u) | q[22] | q[23];
        d |= (q[24] ^ (0x30000000u | t->nl)) | (q[25] ^ t->src) | q[26] | (q[27] ^ (0x51000000u | t->nl));
        if (d) return RD_NO;
        q += 28;
    }
    return (q[0] ^ 0x60000000u) | q[1] | q[2] | q[3] ? RD_NO : a ? RD_DBP : 0;
}
/* the set asleep to the addresses in packet q (run_diff: RD_DBP); 0: its uploads would overlap there */
static uint32_t rs_move(rset_t *S1, const uint32_t *q) {
    uint32_t b0[RS_T], n = S1->n;
    for (uint32_t k = 0; k < n; k++, q += 28) {
        b0[k] = q[9] & 0x3FFF;
        q += (S1->xpos >> k & 1) << 2;
        const uint32_t e = b0[k] + ub1[S1->t[k].slot] - ub0[S1->t[k].slot];
        if (e >= 0xFFFF) return 0;
        for (uint32_t j = 0; j < k; j++) if (b0[j] < e && b0[k] < b0[j] + ub1[S1->t[j].slot] - ub0[S1->t[j].slot]) return 0;
    }
    for (uint32_t k = 0; k < n; k++) {
        const int i = S1->t[k].slot;
        S1->t[k].bb = (S1->t[k].bb & ~0x3FFFu) | b0[k];
        ub1[i] = (uint16_t)(ub1[i] - ub0[i] + b0[k]); ub0[i] = (uint16_t)b0[k];
        upl[i].dbp = b0[k];
        if (uhv[i]) for (uint16_t g = upl[i].vhead; g; g = views[g - 1].unext) views[g - 1].tbp0 = b0[k];
    }
    rc_s.move++;
    return 1;
}
/* the set of packet q, by the source of its first transfer; one asleep is moved to the packet's addresses */
static rset_t *run_find(const uint32_t *q) {
    const uint32_t src = q[25 + ((q[0] & 2) << 1)];
    rset_t *M = NULL;
    for (rset_t *S1 = rs; S1 != rs + RS_N; S1++) {
        if (!S1->n || S1->t[0].src != src) continue;
        const uint32_t d = run_diff(q, S1);
        if (!d) return S1;
        if (d == RD_DBP && S1->nz == S1->n) M = S1;
    }
    return M && rs_move(M, q) ? M : NULL;
}
#ifdef GS_PVR_RUN_CHECK
static void run_chk(const rset_t *S1, const uint32_t *q, const void *ic);
static uint8_t chk_ic[sizeof ictx + sizeof(blkcopy_t)];
#endif
/* The packet at q by its transfers, the calls the chain walker would make for its tags; then a set for next time. 0: not such a
 * packet, nothing done. */
static __attribute__((noinline)) uint32_t run_learn(uint32_t at, const uint32_t *q) {
    rset_t N;
    const uint32_t *hd[RS_T];
    N.n = 0; N.xpos = 0;
    for (const uint32_t *p = q; p[0] != 0x60000000u; ) {
        const uint32_t x = p[0] - 0x10000005u, *r = p + (x ? 28 : 24);
        if (x > 1 || N.n == RS_T) return 0;
        rst_t *t = &N.t[N.n];
        hd[N.n] = p + 4;
        N.xpos |= (uint8_t)(x << N.n);
        t->bb = p[9]; t->rr = r[-12] | r[-11] << 16; t->nl = (uint16_t)r[0]; t->src = r[1]; t->slot = 0;
        if (!t->nl || (t->src & 0xF000000Fu) || ((r[-12] | r[-11]) >> 16)) return 0;
        N.n++; p = r + 4;
    }
    if (!N.n || run_diff(q, &N)) return 0;
    N.nz = 0; N.bytes = 0; N.stub = N.t[0].src;
    for (uint32_t k = 0; k < N.n; k++) {
        dc_gs_gif_stream((const uint64_t *)hd[k], 5 + ((N.xpos >> k) & 1));
        dc_gs_gif_stream((const uint64_t *)(uintptr_t)N.t[k].src, N.t[k].nl);
    }
    rc_s.no++;
    /* its uploads: all live, identified from one asset by this packet, nothing missing that a later try would bring */
    if ((uintptr_t)ictx.stub != N.stub) return N.n;
    unsigned s0 = 0;
    for (uint32_t k = 0; k < N.n; k++) {
        const int i = us_start(N.t[k].bb & 0x3FFF), x = i >= 0 && upl[i].inl && upl[i].r0 ? rc_idx(upl[i].r0) : -1;
        if (x < 0 || !rcx[x].ok || rcx[x].src != N.t[k].src || rcx[x].stub != N.stub || rcx[x].check != ictx.check) return N.n;
        const upl_t *U = &upl[i];
        if (rcx[x].j != (k + 1 < N.n ? rcx[x].j : ictx.next)) return N.n;
        for (uint32_t c = 0; c < U->nr; c++)
            if ((U->r0[c].kind == PVTX_TEX && !U->vram) || (U->r0[c].kind == PVTX_CLUT && U->r0[c].fmt && U->r0[c].fmt <= 256 && !U->cdat)) return N.n;
        N.t[k].slot = (uint16_t)i; N.bytes += U->bytes;
        N.blk = rcx[x].blk; N.span = rcx[x].span; N.check = rcx[x].check; N.nrec = rcx[x].nrec;
        if (!k) s0 = uset[i]; else if (uset[i] != s0) s0 = 0;
    }
    N.next = (uint8_t)ictx.next; N.tick = 0;
    if (s0 && (rs[s0 - 1].n != N.n || rs[s0 - 1].nz || rs[s0 - 1].xpos != N.xpos || memcmp(rs[s0 - 1].t, N.t, N.n * sizeof N.t[0]))) s0 = 0;
    if (!s0) {
        for (uint32_t k = 0; k < N.n; k++) if (uset[N.t[k].slot]) rs_free(uset[N.t[k].slot] - 1u, PF_PARK);
        for (unsigned s = 0; s < RS_N && !s0; s++) if (!rs[s].n) s0 = s + 1;
        if (!s0) { s0 = rs_hand + 1; rs_hand = (rs_hand + 1) % RS_N; rs_free(s0 - 1, PF_PARK); }
        rs[s0 - 1] = N; rc_s.made++;
        for (uint32_t k = 0; k < N.n; k++) {
            const int i = N.t[k].slot;
            uset[i] = (uint8_t)s0; uhv[i] = upl[i].vram || upl[i].vhead;
        }
    }
    const unsigned h = PK_H(at);
    pk_at[h] = at; pk_set[h] = (uint8_t)s0;
    return N.n;
}
/* The upload packet at DMA address at (q: the same, readable), called by the VIF1 chain. Returns its transfers when all of it
 * was done here, 0: not an upload packet, nothing done. *qw: data and header quadwords of its DIRECT codes. */
uint32_t gs_pvr_upl_run(uint32_t at, const uint32_t *q, uint32_t *qw) {
    if (q[0] - 0x10000005u > 1 || (q[3] ^ q[0]) != 0x41000000u || gif.left) return 0;
    VU_SCLOSE();
    const unsigned h = PK_H(at);
    uint32_t n;
    rset_t *S1 = pk_at[h] == at && pk_set[h] ? &rs[pk_set[h] - 1u] : NULL;
    pvn_stub_t st;
    if (dt_any()) goto learn;
    n = S1 && S1->n ? run_diff(q, S1) : RD_NO;
    if (n && !(n == RD_DBP && S1->nz == S1->n && rs_move(S1, q))) {
        if (!(S1 = run_find(q))) goto learn;
        pk_at[h] = at; pk_set[h] = (uint8_t)(S1 - rs + 1); rc_s.find++;
    }
    lrd(&st, (const void *)(uintptr_t)S1->stub, sizeof st);
    if (st.magic != PVN_MAGIC || st.check != S1->check || st.blk != S1->blk || st.span != S1->span) goto learn;
    n = S1->n;
    for (uint32_t k = 0; k < n; k++) if (tgt_overlaps_range(ub0[S1->t[k].slot], ub1[S1->t[k].slot])) goto learn;
#ifdef GS_PVR_RUN_CHECK
    memcpy(chk_ic, &ictx, sizeof ictx); memcpy(chk_ic + sizeof ictx, &ib[ibk], sizeof ib[0]);
#endif
    const uint32_t woke = S1->nz;
    *qw = 0;
    for (uint32_t k = 0; k < n; k++) {
        const int i = S1->t[k].slot;
        *qw += S1->t[k].nl;
        if (!woke || !upl_asleep(i)) {       /* in place: nothing changes (counted as a park reuse) */
            if (uhv[i] && upl[i].vram) { TS.inl_reuse++; TS.inl_reuse_bytes += upl[i].vbytes;
#ifndef DC_NOSTATS
                uc.same++;
#endif
            }
            continue;
        }
        const int kl = us_lt(ub1[i]), no = us_overlap_k(kl, ub0[i], uo);
        if (no) {                            /* the uploads over it leave, as in xfer_start */
            us_keep = 1;
            for (int j = 0; j < no; j++) if (uset[uo[j]]) upl_sleep(uo[j]); else upl_release(uo[j]);
            us_keep = 0;
            us_run_replace(kl - no, no, uo, i); us_repl++;
        } else us_add_at(i, kl);
        dbh[DBH(ub0[i])] = (uint16_t)(i + 1);
        upl_wake(i);
    }
    if (woke) { S1->nz = 0; dirty = 1; rc_s.wake += woke; }
    *qw += 5 * n + (uint32_t)__builtin_popcount(S1->xpos);
    /* what the packet leaves behind: registers, transfer, parser, asset sequence */
    S.uploads += n; S.upl_bytes += S1->bytes; TS.inl += n; TS.inl_bytes += S1->bytes;
    gs.bitbltbuf = (uint64_t)S1->t[n - 1].bb << 32; gs.trxreg = (S1->t[n - 1].rr & 0xFFFF) | (uint64_t)(S1->t[n - 1].rr >> 16) << 32;
    if (S1->xpos) gs.trxpos = 0;
    gs.trxdir = 0;
    xfer.u = -1; xfer.same = 0;
    if (gif.regs || gif.flg != 2 || gif.nreg != 16) gif_layout(0, 2, 16);
    gif.ri = 0;
    ictx.stub = (const uint8_t *)(uintptr_t)S1->stub; ictx.blk = NULL; ictx.ba = ictx.stub + S1->blk; ictx.span = S1->span; ictx.check = S1->check;
    ictx.nrec = S1->nrec; ictx.next = S1->next;
    if (&dc_dma_chain_serial) ictx.ser = dc_dma_chain_serial;
    rc_s.run++; rc_s.xfer += n;
#ifdef GS_PVR_RUN_CHECK
    run_chk(S1, q, chk_ic);
#endif
    return n;
learn:
    n = run_learn(at, q);
    *qw = 0;
    for (const uint32_t *p = q, *e = 0; n && p != e && p[0] != 0x60000000u; ) { *qw += (p[0] & 0xFFFF); p += 4 + 4 * (p[0] & 0xFFFF); *qw += p[0] & 0xFFFF; p += 4; }
    return n;
}
