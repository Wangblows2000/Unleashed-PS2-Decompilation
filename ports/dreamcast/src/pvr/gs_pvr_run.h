/* gs_pvr_run.h: whole upload packets recognised as the ones a set was made from (gs_pvr_set.h; included in src/pvr/gs_pvr.c).
 * The packet (func_00534AB0 / func_00535080 write it once per texture; the main chain calls it): per transfer
 *   cnt 6 | 5, DIRECT: A+D tag, BITBLTBUF, TRXPOS (first transfer of a packet only), TRXREG, TRXDIR, IMAGE tag;  ref: the data
 * then ret.  BITBLTBUF's low word (source buffer and format: no meaning in an upload) is 0 or the format again, by writer.
 * gs_pvr_upl_run takes the whole of it in one step when the uploads it makes are the ones its set holds:
 *  - the packet: every word with a meaning is read and compared with the set's (run_diff), so it names the same GS
 *    addresses, formats, sizes and source addresses whatever wrote it, whenever and wherever it lies;
 *  - the source: the asset's stub (PVN1 magic, check = hash of its block: records with the hash of each transfer's
 *    pixels, block offset, span) is read and still the one the set was made from.  The leaf's data is written once by the asset load
 *    before the stub's address reaches the game, and nothing writes it after (docs/PVR.md "Native leaves"): it is what fpm /
 *    cfm already rest on for every single transfer.  Memory given to another asset has another stub or none; pages that
 *    move or are compressed keep their addresses and bytes; a CLUT the game changes comes from another source address
 *    (another packet) or overwrites the stub;
 *  - the address: the game sends one asset to several GS addresses (one packet each). A set that is asleep as a whole is
 *    moved to the address the packet names (rs_move: the block range and DBP, all an upload keeps of its address: its views hold
 *    block offsets), what the park did with the VRAM of a released upload; a set with a live member stays where it is;
 *  - the uploads: a member is live only while nothing was uploaded or rendered over its blocks, and asleep it is the released
 *    upload itself.  A set ends when one of its members is freed for real.
 *  - no DT binding and no render target content in the way (both make an upload change more than uploads).
 * Anything else goes transfer by transfer through dc_gs_gif_stream, as the chain walker sends it, and makes a set.
 * A packet found once is known by a mark in itself and no longer compared: the ADDR word of its first tag (a cnt tag: the DMA does not
 * read it, the game writes 0) holds the uid of its set.  The game builds a texture's packet once, when its list is made, and the
 * chains call the same memory every update.  What ends it:
 *  - written again: func_00534AB0 / func_00535080 store the whole tag first (func_00538C00 / 00538ED0: sq zero), so the mark is gone,
 *    whatever memory it is and whoever freed it; a copy of a packet takes the mark along and is the same packet;
 *  - func_00539180 moves a packet: it adds one difference to the low 14 bits of all its BITBLTBUFs.  The first one is read every time,
 *    the second transfer goes along by the same difference (rs_shift);
 *  - the set: its uid is gone when the set ends (VRAM taken, aged, the record wanted elsewhere) or its uploads get another distance
 *    (rs_move), or it is given to the other copy of its asset (run_twin);
 *  - what lies at the addresses, the stub, targets and bindings are asked as for a compared packet.
 * New code that changes a packet in place, but for one difference to all destinations, must clear that word.  Stats builds compare one
 * known packet in 61 whole ("known packets differ", 0), GS_PVR_RUN_CHECK all of them. */
static uint32_t rs_hand, rs_uid;
static uint32_t uid_new(uint32_t s) { if (!(++rs_uid << 8)) rs_uid = 1; return rs_uid << 8 | s; }   /* for set s: never 0 */
#ifdef GS_PVR_RUN_CHECK
#define PK_CHECK(k) 1
#else
#define PK_CHECK(k) ((k) % 61 == 0)
#endif
/* 0: the packet at q is the set's, RD_DBP: but for the destination addresses, RD_NO: another one.  Not asked: a cnt tag's ADDR (the mark) */
enum { RD_NO = 1, RD_DBP };
static uint32_t run_diff(const uint32_t *q, const rset_t *S1) {
    uint32_t f = S1->xpos, a = 0;
    for (uint32_t k = 0; k < S1->n; k++, f >>= 1) {
        const uint32_t x = f & 1, bb = RS_BB(S1, k), nl = S1->nl[k];
        uint32_t d = (q[0] ^ (0x10000005u + x)) | q[2] | (q[3] ^ (0x51000005u + x)) | (q[4] ^ (3 + x)) | (q[5] ^ 0x10000000u) | (q[6] ^ 0xE) | q[7];
        a |= q[9] ^ bb;
        d |= ((q[9] ^ bb) & ~0x3FFFu) | (q[10] ^ 0x50) | q[11];
        if (x) { d |= q[12] | q[13] | (q[14] ^ 0x51) | q[15]; q += 4; }
        d |= ((q[12] | q[13] << 16) ^ S1->rr[k]) | (q[14] ^ 0x52) | q[15] | q[16] | q[17] | (q[18] ^ 0x53) | q[19];
        d |= ((q[20] & ~0x8000u) ^ nl) | (q[21] ^ 0x08000000u) | q[22] | q[23];
        d |= (q[24] ^ (0x30000000u | nl)) | (q[25] ^ RS_SRC(S1, k)) | q[26] | (q[27] ^ (0x51000000u | nl));
        if (d) return RD_NO;
        q += 28;
    }
    return (q[0] ^ 0x60000000u) | q[1] | q[2] | q[3] ? RD_NO : a ? RD_DBP : 0;
}
/* the set asleep to the addresses in packet q (run_diff: RD_DBP); 0: its uploads would overlap there.  Another distance between the two:
 * the packets that know the set move it as a whole (rs_shift), so they know it no longer */
static __attribute__((noinline)) uint32_t rs_move(rset_t *S1, const uint32_t *q) {
    _Static_assert(RS_T == 2, "rs_move: two uploads at most");
    const uint32_t i = S1->slot[0], b0 = q[9] & 0x3FFF, e0 = b0 + ub[i].b1 - ub[i].b0;
    if (e0 >= 0xFFFF) return 0;
    if (S1->n == 2) {
        const uint32_t j = S1->slot[1], b1 = q[28 + ((S1->xpos & 1) << 2) + 9] & 0x3FFF, e1 = b1 + ub[j].b1 - ub[j].b0;
        if (e1 >= 0xFFFF || (b0 < e1 && b1 < e0)) return 0;
        if (((q[9] - S1->bb0) ^ (b1 - S1->bb1)) & 0x3FFF) { S1->uid = uid_new((uint32_t)(S1 - rs)); S1->mv = 0; }
        S1->bb1 = (S1->bb1 & ~0x3FFFu) | b1; ub[j].b0 = (uint16_t)b1; ub[j].b1 = (uint16_t)e1;
    }
    S1->bb0 = (S1->bb0 & ~0x3FFFu) | b0; ub[i].b0 = (uint16_t)b0; ub[i].b1 = (uint16_t)e0;
    rs_span(S1);
    DC_STAT(rc_s.move++);
    return 1;
}
/* the same for a known packet: all its uploads by d blocks; 0: not inside the 14 bits of an address (nothing done) */
static inline __attribute__((always_inline)) uint32_t rs_shift(rset_t *S1, const int32_t d) {
    typedef uint32_t __attribute__((may_alias)) two_t;   /* two block numbers in one word: both stay inside their 16 bits, so one addition does both */
    _Static_assert(offsetof(ub_t, b0) == 0 && offsetof(ub_t, b1) == 2 && !(offsetof(rset_t, lo) & 3) && offsetof(rset_t, hi) == offsetof(rset_t, lo) + 2, "rs_shift: pairs");
    two_t *A = (two_t *)(void *)&ub[S1->slot[0]], *B = (two_t *)(void *)&ub[S1->slot[S1->n - 1]];
    HIDE(A); HIDE(B);
    const uint32_t a = *A, b = *B, dd = ((uint32_t)d << 16) + (uint32_t)d;
    if ((a & 0xFFFF) + (uint32_t)d > 0x3FFF || (b & 0xFFFF) + (uint32_t)d > 0x3FFF) return 0;
    *A = a + dd; S1->bb0 += (uint32_t)d;
    *(two_t *)(void *)&S1->lo += dd;
    if (B != A) { *B = b + dd; S1->bb1 += (uint32_t)d; }
    DC_STAT(rc_s.move++);
    return 1;
}
/* the set of packet q, by the source of its first transfer and its address; else one asleep is moved to the packet's addresses.
 * The packet is compared with the one set these two name (Dragon Road: 1.7 comparisons a packet over all sets of the source). */
static rset_t *run_twin(const uint32_t *q);
static int run_stub(rset_t *S1, uint32_t *sv);
static rset_t *run_find(const uint32_t *q) {
    const uint32_t src = q[25 + ((q[0] & 2) << 1)], bb = q[9];
    rset_t *M = NULL;
    for (unsigned s = sh[SH_H(src)]; s; s = rs[s - 1].nx) {
        rset_t *S1 = &rs[s - 1];
        if (S1->stub != src) continue;
        const uint32_t d = S1->bb0 == bb ? run_diff(q, S1) : RD_DBP;
        if (!d) return S1;
        if (d == RD_DBP && rs_idle(S1)) M = S1;
    }
    if (M && run_diff(q, M) != RD_DBP) {   /* another form of the source's packets (TRXPOS or not, other second transfer): the last that fits */
        M = NULL;
        for (unsigned s = sh[SH_H(src)]; s; s = rs[s - 1].nx) {
            rset_t *S1 = &rs[s - 1];
            if (S1->stub == src && rs_idle(S1) && run_diff(q, S1) == RD_DBP) M = S1;
        }
    }
    if (!M) return run_twin(q);
    pd_down(M);
    return rs_move(M, q) ? M : NULL;
}
/* Two copies of one asset in memory, a packet for each: the uploads share the record's VRAM, so each packet, learned, ended the set of the
 * other (rs_steal), every time (Dragon Road: two packets of 12,000 instructions an update). run_learn notes the two sources; the set of
 * one, asleep as a whole, is then given to the other: same stub contents (check = hash of the asset's block), same place of the second transfer in it. */
static struct { uint32_t a, b; } tw[4];
static uint8_t tw_n;
static __attribute__((noinline)) rset_t *run_twin(const uint32_t *q) {
    const uint32_t x = (q[0] & 2) << 1, src = q[25 + x];
    if (src & 0xF000000Fu) return NULL;
    for (unsigned k = 0; k < 4; k++) {
        const uint32_t o = tw[k].a == src ? tw[k].b : tw[k].b == src ? tw[k].a : 0;
        if (!o) continue;
        for (unsigned s = sh[SH_H(o)]; s; s = rs[s - 1].nx) {
            rset_t *S1 = &rs[s - 1];
            if (S1->stub != o || S1->nz != S1->n) continue;
            rset_t T = *S1;
            T.stub = src; T.sn = 0;
            if (T.n == 2) T.src1 += src - o;
            if (run_diff(q, &T) == RD_NO || !run_stub(&T, &rs_sv[s - 1])) continue;
            if (rl.set == S1) rl_put();
            uint8_t *h = &sh[SH_H(o)];
            while (*h != s) h = &rs[*h - 1].nx;
            *h = S1->nx;
            T.nx = sh[SH_H(src)]; sh[SH_H(src)] = (uint8_t)s;
            T.uid = uid_new(s - 1);   /* the other copy's packet knows the set no longer: its source is not this one */
            *S1 = T;
            rc_s.twin++;
            return S1->bb0 == q[9] && !run_diff(q, S1) ? S1 : rs_move(S1, q) ? S1 : NULL;
        }
    }
    return NULL;
}
#ifdef GS_PVR_RUN_CHECK
static void run_chk(const rset_t *S1, const uint32_t *q, const void *ic);
static uint8_t chk_ic[sizeof ictx + sizeof(blkcopy_t)];
#endif
static int rs_differ(const rset_t *A, const rset_t *B) {   /* other transfers or slots (same n) */
    if (A->stub != B->stub) return 1;
    for (uint32_t k = 0; k < A->n; k++) if (RS_BB(A, k) != RS_BB(B, k) || A->rr[k] != B->rr[k] || RS_SRC(A, k) != RS_SRC(B, k) || A->nl[k] != B->nl[k] || A->slot[k] != B->slot[k]) return 1;
    return 0;
}
/* The packet at q by its transfers, the calls the chain walker would make for its tags; then a set for next time. 0: not such a
 * packet, nothing done. */
static __attribute__((noinline)) uint32_t run_learn(const uint32_t *q) {
    rset_t N;
    const uint32_t *hd[RS_T];
    N.n = 0; N.xpos = 0; N.mv = 0; N.sn = 0;
    for (const uint32_t *p = q; p[0] != 0x60000000u; ) {
        const uint32_t x = p[0] - 0x10000005u, *r = p + (x ? 28 : 24);
        if (x > 1) return 0;
        if (N.n == RS_T) { rc_s.other++; return 0; }
        const uint32_t k = N.n;
        hd[N.n] = p + 4;
        N.xpos |= (uint8_t)(x << N.n);
        RS_BB(&N, k) = p[9]; N.rr[k] = r[-12] | r[-11] << 16; N.nl[k] = (uint16_t)r[0]; N.slot[k] = 0;
        if (k) N.src1 = r[1]; else N.stub = r[1];
        if (!N.nl[k] || (r[1] & 0xF000000Fu) || ((r[-12] | r[-11]) >> 16)) return 0;
        N.n++; p = r + 4;
    }
    if (!N.n || run_diff(q, &N)) { rc_s.other++; return 0; }
    N.nz = 0; rs_stolen = 0;
    for (uint32_t k = 0; k < N.n; k++) {
        dc_gs_gif_stream((const uint64_t *)hd[k], 5 + ((N.xpos >> k) & 1));
        dc_gs_gif_stream((const uint64_t *)(uintptr_t)RS_SRC(&N, k), N.nl[k]);
    }
    rc_s.no++;
    /* its uploads: all live, identified from one asset by this packet, nothing missing that a later try would bring */
    if ((uintptr_t)ictx.stub != N.stub) return N.n;
    unsigned s0 = 0;
    for (uint32_t k = 0; k < N.n; k++) {
        const int i = us_start(RS_BB(&N, k) & 0x3FFF), x = i >= 0 && upl[i].inl && upl[i].r0 ? rc_idx(upl[i].r0) : -1;
        if (x < 0 || !rcx[x].ok || rcx[x].src != RS_SRC(&N, k) || rcx[x].stub != N.stub || rcx[x].check != ictx.check) return N.n;
        const upl_t *U = &upl[i];
        if (rcx[x].j != (k + 1 < N.n ? rcx[x].j : ictx.next)) return N.n;
        for (uint32_t c = 0; c < U->nr; c++)
            if ((U->r0[c].kind == PVTX_TEX && !U->vram) || (U->r0[c].kind == PVTX_CLUT && U->r0[c].fmt && U->r0[c].fmt <= 256 && !U->cdat)) return N.n;
        N.slot[k] = (uint16_t)i;
        N.blk = rcx[x].blk; N.span = rcx[x].span; N.check = rcx[x].check; N.nrec = rcx[x].nrec;
        if (!k) s0 = ub[i].set; else if (ub[i].set != s0) s0 = 0;
    }
    N.ser = &dc_dma_chain_serial ? dc_dma_chain_serial : 0;
    if (s0 && (rs[s0 - 1].n != N.n || rs[s0 - 1].nz || rs[s0 - 1].xpos != N.xpos || rs_differ(&rs[s0 - 1], &N))) s0 = 0;
    if (!s0) {
        for (uint32_t k = 0; k < N.n; k++) if (ub[N.slot[k]].set) rs_free(ub[N.slot[k]].set - 1u, PF_PARK);
        for (unsigned w = 0; w < sizeof rs_used / sizeof *rs_used && !s0; w++) if (~rs_used[w]) s0 = w * 32 + (unsigned)__builtin_ctz(~rs_used[w]) + 1;
        if (s0 > RS_N) s0 = 0;
        if (!s0 && rs_evict(PF_FULL)) for (unsigned w = 0; w < sizeof rs_used / sizeof *rs_used && !s0; w++) if (~rs_used[w]) s0 = w * 32 + (unsigned)__builtin_ctz(~rs_used[w]) + 1;   /* the oldest sleeper's */
        if (s0 > RS_N) s0 = 0;
        if (!s0) { s0 = rs_hand + 1; rs_hand = (rs_hand + 1) % RS_N; rs_free(s0 - 1, PF_PARK); }
        N.uid = uid_new(s0 - 1);
        rs_span(&N);
        uint32_t wt = 0;
        for (uint32_t k = 0; k < N.n; k++) { const upl_t *U = &upl[N.slot[k]]; wt += U->vbytes / 32 + (U->cdat ? U->cn & 0x1FF : 0u); }
        rs_wt[s0 - 1] = (uint16_t)(wt < 0xFFFF ? wt : 0xFFFF);
        rs[s0 - 1] = N; rs_next[s0 - 1] = (uint8_t)ictx.next; rs_tick[s0 - 1] = (uint8_t)park_tick; rs_used[(s0 - 1) / 32] |= 1u << (s0 - 1) % 32; rc_s.made++;
        rs[s0 - 1].nx = sh[SH_H(N.stub)]; sh[SH_H(N.stub)] = (uint8_t)s0;
        for (uint32_t k = 0; k < N.n; k++) {
            const int i = N.slot[k];
            ub[i].set = (uint8_t)s0; ub[i].hv = upl[i].vram || upl[i].vhead;
        }
        if (rs_stolen && rs_stolen != N.stub) { tw[tw_n & 3].a = rs_stolen; tw[tw_n++ & 3].b = N.stub; }
    }
    rs_mix[(s0 - 1) / 32] &= ~(1u << (s0 - 1) % 32);       /* the set holds this packet as a whole */
    return N.n;
}
/* What a packet taken whole leaves behind besides its uploads (the transfer registers, no transfer open, the place in its asset's
 * sequence) is only noted (rl) and put in place by rl_sync when a transfer sent another way needs it: at the first write of a
 * transfer register, at image data, or when the set ends.  The GIF parser's state needs nothing: all of the packet's tags are
 * complete and the next one sets its own layout. */
static __attribute__((noinline)) void rl_put(void) {
    const rset_t *S1 = rl.set;
    const uint32_t k = S1->n - 1u;
    rl.set = NULL;
    gs.bitbltbuf = (uint64_t)RS_BB(S1, k) << 32;   /* its low word, the source buffer, has no meaning in an upload */
    gs.trxreg = (S1->rr[k] & 0xFFFF) | (uint64_t)(S1->rr[k] >> 16) << 32;
    if (rl.xpos) gs.trxpos = 0;
    rl.xpos = 0;
    gs.trxdir = 0;
    xfer.u = -1; xfer.same = 0;
    ictx.stub = (const uint8_t *)(uintptr_t)S1->stub; ictx.blk = NULL; ictx.ba = ictx.stub + S1->blk; ictx.span = S1->span; ictx.check = S1->check;
    ictx.nrec = S1->nrec; ictx.next = rs_next[S1 - rs];
    if (&dc_dma_chain_serial) ictx.ser = S1->ser;
}
static __attribute__((noinline)) int run_stub(rset_t *S1, uint32_t *sv) {   /* is the asset still the set's? sv: its rs_sv */
    pvn_stub_t st;
    /* its page still out since the stub was read (nearly all of them at 0x3C: 190 looks an update, 3 us each by dc_vm_peek) */
    if (S1->sn) {
        if (*(const volatile uint32_t *)&dc_vm_snap_ser[S1->sn - 1] == *sv) {
            if (&dc_dma_chain_serial) S1->ser = dc_dma_chain_serial;
            return 1;
        }
        S1->sn = 0;
    }
    /* 155 looks an update at Dragon Road, 3 us each by dc_vm_peek: in a resident page the four words are compared where they are. The
     * page's address is read again after them: a page that left meanwhile (another thread) is asked for the long way */
    const volatile uint32_t *const e = dc_vm_apt && !(S1->stub & 15) ? dc_vm_apt(S1->stub) : NULL;
    const uint32_t f = e ? *e : 0;
    if (f) {
        const volatile uint32_t *const w = (const volatile uint32_t *)(uintptr_t)((f | 0x80000000u) + (S1->stub & 0xFFFFu));
        const uint32_t d = (w[0] ^ PVN_MAGIC) | (w[1] ^ S1->check) | (w[2] ^ (uint32_t)S1->blk) | (w[3] ^ S1->span);
        if (*e == f) {
            if (d) return 0;
            if (&dc_dma_chain_serial) S1->ser = dc_dma_chain_serial;
            return 1;
        }
    }
    const unsigned sn = dc_vm_snap_set ? dc_vm_snap_set(S1->stub) : 0;   /* asked before the read: the same number later, the same bytes */
    const uint32_t v = sn ? *(const volatile uint32_t *)&dc_vm_snap_ser[sn - 1] : 0;
    lrd(&st, (const void *)(uintptr_t)S1->stub, sizeof st);
    if (st.magic != PVN_MAGIC || st.check != S1->check || st.blk != S1->blk || st.span != S1->span) return 0;
    if (v) { S1->sn = (uint8_t)sn; *sv = v; }
    if (&dc_dma_chain_serial) S1->ser = dc_dma_chain_serial;
    return 1;
}
static __attribute__((noinline)) int run_tgt(const rset_t *S1) {   /* a render target's content under one of its uploads? */
    for (uint32_t k = 0; k < S1->n; k++) if (tgt_overlaps_range(ub[S1->slot[k]].b0, ub[S1->slot[k]].b1)) return 1;
    return 0;
}
/* The packet at q, set S1 at its addresses: its transfers, the uploads live; 0: the asset is another one, or a target is in the way.
 * (Calls for what is not done for every packet: inlined they cost this path its registers.) */
static inline __attribute__((always_inline)) uint32_t run_take(rset_t *S1, const uint32_t *q) {
    const uint32_t n = S1->n;
    if ((!&dc_dma_chain_serial || S1->ser != dc_dma_chain_serial) && !run_stub(S1, &rs_sv[S1 - rs])) return 0;   /* once a chain: nothing wrote game memory since */
    const uint32_t lo = S1->lo, hi = S1->hi;
    if ((tgr_chg || (lo < tgr_hi && tgr_lo < hi)) && run_tgt(S1)) return 0;   /* no target near (the span of all of them): nearly every packet */
#ifdef GS_PVR_RUN_CHECK
    static uint32_t chk;
    if (!(++chk & 3)) { rl_sync(); memcpy(chk_ic, &ictx, sizeof ictx); memcpy(chk_ic + sizeof ictx, &ib[ibk], sizeof ib[0]); }
#endif
    DC_STAT(for (uint32_t k = 0; k < n; k++) {   /* in place: counted as a park reuse */
                const int i = S1->slot[k];
                S.uploads++; TS.inl++; S.upl_bytes += upl[i].bytes; TS.inl_bytes += upl[i].bytes;
                if (!upl_asleep(i) && ub[i].hv && upl[i].vram) { TS.inl_reuse++; TS.inl_reuse_bytes += upl[i].vbytes; uc.same++; }
            }
            rc_s.run++; rc_s.xfer += n);
    const uint32_t s = (uint32_t)(S1 - rs);
    if (pd_n ? pd[pd_n - 1].s != s : S1->nz) {               /* else what it writes lies there already */
        if (__builtin_expect(pd_n == PD_N, 0)) pd_pack();
        __typeof__(&pd[0]) P = &pd[pd_n++];
        HIDE(P);
        P->lo = (uint16_t)lo; P->hi = (uint16_t)hi; P->s = (uint16_t)s;
        S1->nz |= PD_BIT;
        const uint32_t t = S1->slot[n - 1];                      /* its texture, sent last: tex_view looks under its block (and asks its b0) */
        ubh[DBH(ub[t].b0)].slot = (uint16_t)(t + 1);
        dirty |= D_UPL;
        DC_STAT(rc_s.put++);
    }
    rl.set = S1; rl.xpos |= S1->xpos;
#ifdef GS_PVR_RUN_CHECK
    if (chk & 3) for (uint32_t k = 0; k < n; k++) { const uint32_t u = S1->slot[k]; cm_put(ub[u].b0, ub[u].b1, (uint32_t)(upl[u].id >> 32), (uint32_t)upl[u].id); }
    else { pd_sync(); rl_put(); run_chk(S1, q, chk_ic); }
#endif
    return n;
}
/* a packet not known: found by its content (from now on known), or learned */
static __attribute__((noinline)) uint32_t run_new(const uint32_t *q) {
    pd_sync();
    rset_t *S1 = dt_any() ? NULL : run_find(q);
    if (S1) {
        ((uint32_t *)(uintptr_t)q)[1] = S1->uid;
        const uint32_t n = run_take(S1, q);
        if (n) return n;
    }
    return run_learn(q);
}
#ifdef DC_NOSTATS
#define PK_OK(q, s) 1
#else
#define PK_OK(q, s) (!pk_chk(q, s))
static int pk_chk(const uint32_t *q, const rset_t *S1) {   /* a known packet compared all the same; 1: it is not the set's */
    rc_s.known++;
    if (!PK_CHECK(rc_s.known)) return 0;
    rc_s.kcmp++;
    if (!run_diff(q, S1)) return 0;
    if (!rc_s.kbad++) printf("GS-PVR SET: known packet %08lx differs\n", (unsigned long)(uintptr_t)q);
    return 1;
}
#endif
/* n sub-chains the VIF1 chain calls, addresses at pic (0..2^31: game memory). Returns how many, from the first on, were upload packets done here; the
 * one behind them is something else, nothing of it is done. A model's textures come in one row (func_00528A10): while one is taken, the lines of the
 * next ones are fetched. */
#ifndef UP_AT
#define UP_AT(a) ((const uint32_t *)(uintptr_t)((a) & 0x0FFFFFF0u))      /* as dc_ps2hw.c dma_ptr */
#endif
uint32_t gs_pvr_upl_run(const uint32_t *pic, const uint32_t n) {
    uint32_t i = 0;
    if (gif_left) return 0;
    for (; i < n; i++) {
        const uint32_t *const q = UP_AT(pic[i]);
        if (i + 1 < n) { const uint32_t *const q1 = UP_AT(pic[i + 1]); __builtin_prefetch(q1); __builtin_prefetch(q1 + 8); }
        if (q[0] - 0x10000005u > 1 || (q[3] ^ q[0]) != 0x41000000u) break;
        if (!i) VU_SCLOSE1();            /* (a known set: bookkeeping.  An upload that leaves frees its VRAM under its views' last frame, this one for a kept mesh's: vfree puts it off) */
        const uint32_t uid = q[1], s = uid & 255;
        rset_t *S1 = &rs[s];
        HIDE(S1);
        if (uid && s < RS_N && S1->uid == uid && !(dtm_chg | dtm_any)) {   /* known: its first address is read */
            if (i + 1 < n) __builtin_prefetch(&rs[UP_AT(pic[i + 1])[1] & 255]);   /* the next one's set (its packet has come in the meantime; not a set's number: a prefetch does no harm) */
            const uint32_t d = q[9] ^ S1->bb0;
            if (!(d & ~0x3FFFu) && (!d || ((S1->nz == S1->n || pd_off(S1)) && rs_shift(S1, (int32_t)(q[9] - S1->bb0)))) && PK_OK(q, S1) && run_take(S1, q)) continue;
        }
        DC_TP_SYNC();
        if (!run_new(q)) break;
    }
    return i;
}
