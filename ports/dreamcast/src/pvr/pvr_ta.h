#ifndef PVR_TA_H
#define PVR_TA_H
/* PVR Tile Accelerator submission layer for the GS backend (src/pvr/gs_pvr.c).
 *
 * The GS backend writes PVR parameter words (32-byte headers / vertices) straight into RAM. One frame may contain several
 * PVR scenes (render-to-texture passes + the screen); a scene is a set of entry ranges per list (OP / PT / TR).
 * ta_scene() opens the scene, sends each list's ranges to the TA and closes it.
 *
 * Storage: one pool of TA_POOL_ENTRIES 32-byte entries shared by the three lists, handed out in 4 KiB chunks (128
 * entries) in frame order. A list is its chunk table ta_chunk[l][]: entry i of list l is entry i % 128 of pool chunk
 * ta_chunk[l][i / 128]; every chunk but the list's last is full, so entry indices (ta_cnt, scene ranges) are the
 * list's logical positions. Chunks of one list that follow each other in the pool are sent as one range. The pool
 * is reset at the end of each frame (ta_frame_end); ta_release() returns one list's chunks early (OP streaming, see
 * gs_pvr.c op_spill). Previous layout: three fixed arenas (OP 384 + PT 64 + TR 128 KiB).
 *
 * Submission modes (ta_mode):
 *  TA_SUBMIT_DMA (default): ranges >= TA_DMA_MIN (4 KiB) by SH-4 DMAC ch2 -> TA FIFO through the shared queue of
 *                           src/dma (dc_dma_pvr DC_DMA_TA) straight from the pool; smaller ranges by store queues.
 *                           CPU cost: cache write-back of the range + DMA setup; the transfer runs on the bus.
 *  TA_SUBMIT_SQ           : store-queue copy (pvr_prim = sq_fast_cpy), the previous dc_gs_pvr.c behaviour. */
#include <stdint.h>
#include <kos.h>

enum { TA_OP = 0, TA_PT = 1, TA_TR = 2, TA_NLISTS = 3 };
enum { TA_SUBMIT_DMA = 0, TA_SUBMIT_SQ = 1 };

#ifndef TA_POOL_ENTRIES
#define TA_POOL_ENTRIES 4096    /* 128 KiB for all lists (stock 16 MiB memory plan item 3; was 256 KiB). One list streams to
                                   * the TA (gs_pvr.c list_spill); the others wait here. Full of waiting entries: OP is ended, TR
                                   * streams and takes the opaque draws still to come (strm_next, late_tr). Punch-through entries
                                   * alone filling it: flushed mid-frame (batch_flush, "flush scn / pool" counters), not dropped */
#endif
#ifndef TA_CHUNK_SHIFT
#define TA_CHUNK_SHIFT 7                                /* tests: smaller chunks (tests/pvr pvrtest_flush) */
#endif
#define TA_CHUNK (1u << TA_CHUNK_SHIFT)                 /* entries per chunk (4 KiB) */
#define TA_NCHUNKS (TA_POOL_ENTRIES / TA_CHUNK)

/* PVR buffers (gs_pvr.c dc_gs_pvr_init_params -> KOS pvr_init; also the TA stream check in pvr_ta.c).
 * Object pointer bins, words per tile and list (KOS PVR_BINSIZE_*): when a tile's block is full the TA links a new block
 * of the same size from the overflow area (TA_NEXT_OPB_INIT .. TA_OL_LIMIT = TA_OPB_OVF x the bins of all tiles).
 * Per buffer set: OP bins 300 x 16 words, TR 300 x 16, PT 300 x 8 = 12,000 words, then the shared overflow area
 * (TA_ALLOC_CTRL bit 20 = 0: it grows up). A block holds B - 1 pointers and, in its
 * last word, the link to the next block or the end of list. At TA_OL_LIMIT the TA raises an interrupt and stops storing
 * pointers: a tile whose block is full loses every later object, i.e. what is sent last (HUD, map). */
#define TA_OPB_OP 16
#define TA_OPB_PT 8
#define TA_OPB_TR 16
/* Two sets of unequal size (pvr_ta.c ta_sets). KOS renders one set while the TA fills the other, and gives both the same
 * size; but a frame is one large scene (the game's picture) and one small one (its copy to the display, usually 81 entries), so the
 * large scene always met the same set and the other half of the memory was nearly empty. Now set 0 takes any scene, set 1 only
 * scenes of up to TA_SET1_MAX pool entries; both framebuffers lie in set 1's bank. In the frame's usual order the sets still
 * alternate and nothing waits; a large scene whose turn is set 1 waits for the render that uses set 0 (ta_set0).
 * Set 0's two limits are chosen to be reached together: Eggmanland's largest frames are 941 KiB of TA input, about 794 KiB
 * stored, and some 45,000 words with opb_ok's reserve (with 1,136 KiB and 36,000 words 18 frames were still cut, at 740 KiB).
 * Set 1's overflow area: 128 entries are at most 42 objects, so at most 32 words more a tile in OP and TR and 40 in PT:
 * 12,000 words hold them wherever they lie. */
#define TA_OPB_OVF 5                                     /* set 0: 60,000 words */
#define TA_OPB_OVF1 1
#define TA_SET1_MAX 128u
#define TA_SET1_VBUF (32u * 1024u)
#ifndef DC_GS_PVR_VBUF   /* set 0. Tests/stress may set it (-DDC_GS_PVR_VBUF=<bytes>, docs/PVR.md) with a bigger TA pool */
#define DC_GS_PVR_VBUF (1043u * 1024u)
#endif
#define TA_VBUF_BYTES DC_GS_PVR_VBUF
#define TA_FB_BYTES (640u * 480u * 2u)
#define TA_BINS_BYTES ((TA_OPB_OP + TA_OPB_PT + TA_OPB_TR) * TA_TILES * 4u)
/* Passes. A scene whose waiting lists fill the pool goes on with a second set of the three lists (gs_pvr.c pass_next): the PVR draws
 * pass after pass, each OP, PT, TR, into the same tile, the depth buffer kept, so the picture is that of one scene. The TA
 * continues (TA_LIST_CONT): vertices and overflow blocks follow those of the pass before; only the bins, one block per tile
 * and list, are new. They come off the end of set 0's overflow area, pass by pass (ta_pass_begin), so scenes of one pass keep all
 * of it. ta_multi: a tile matrix with TA_PASS_MAX entries a tile. It lies in the last TA_MULTI_ROOM bytes of set 0's vertices: a
 * scene of one pass may fill them. One of several must end below: gs_pvr.c VB_PASS by its count, and ta_pass_begin puts the TA's own
 * limit there, so that no vertex can reach the matrix. It is written anew for every such scene (ta_strm_last). */
#define TA_PASS_MAX 4u
/* Passes a scene of the game may have. 1: none is continued, a scene that needs more is cut (gs_pvr.c strm_flush). A console stopped in the only
 * picture of 415 s that had a second pass (disc 1fd5a3342: "L1/0", render never over), and none has confirmed yet that it draws such scenes.
 * 27 Dec 2026: the bench disc a99b0f7dd hung in the test as well (20 render timeouts, 2 passes); hw-ollimit is the likely cure, not proven.
 * TA_PASS_MAX again once ta_passtest.h (tests/pvr/pvrtest_pass.c; on no disc any more) says "PASS2 ok" on a console AND the bins
 * of the passes have a hard guard: now only opb_ok's estimate keeps a pass's overflow blocks off bins written before (pvr_ta.c ta_pass_begin). */
#ifndef TA_GAME_PASSES   /* (tests/pvr try both) */
#define TA_GAME_PASSES 1u
#endif
#define TA_MULTI_BYTES (24u * (1u + TA_TILES * TA_PASS_MAX))
#define TA_MULTI_ROOM ((TA_MULTI_BYTES + 127u) & ~127u)
/* pvr_init's vertex buffer size, so that KOS's halves are as large as the larger of: set 1 and two framebuffers; set 0 */
#define TA_KOS_VBUF (TA_SET1_VBUF + TA_FB_BYTES + TA_FB_BYTES + TA_BINS_BYTES * (1u + TA_OPB_OVF1) >= DC_GS_PVR_VBUF + 896u + TA_BINS_BYTES * (1u + TA_OPB_OVF) \
    ? TA_SET1_VBUF + TA_FB_BYTES : DC_GS_PVR_VBUF + 896u + TA_BINS_BYTES * (TA_OPB_OVF - TA_OPB_OVF1) - TA_FB_BYTES)
#define TA_TILES 300u                                    /* 640 x 480 */
#define TA_OPB_CAP ((TA_OPB_OP + TA_OPB_PT + TA_OPB_TR) * TA_TILES * TA_OPB_OVF)   /* words of set 0's overflow area */
#define TA_OPB_GAP (4u * TA_OPB_OP)                       /* between the overflow words a pass may use, by the count, and the bins behind them: the largest overflow block (OP, TR). TA_OL_LIMIT is not there but behind all bins (ta_pass_begin) */
#define TA_OPB_CAPP(p) (TA_OPB_CAP - (p) * ((TA_BINS_BYTES + TA_OPB_GAP) / 4u))   /* the same after p further passes */
/* Strip length of a polygon header (PCW bits 19-18, group enable bit 23): the TA cuts a strip into objects of at most
 * 1 / 2 / 4 / 6 triangles; each object costs one pointer per tile of its box, 12 bytes and its own copy of the shared
 * vertices. KOS headers (PVR_CMD_POLYHDR) say 2: up to 3x the pointers and 1.94 bytes stored per byte sent, more than
 * the vertex buffer bound (gs_pvr.c TA_VRAM_NUM / DEN 5 / 4) allows for. This backend's headers say 6. */
#define TA_PCW_STRIP6 (3u << 18)
/* Clip state of a strip in one word: 0 not clipped, else 1 << 31 | x0 << 15 | y0 << 10 | x1 << 5 | y1 (tiles). ta_none: 4 entries, an invisible
 * strip (depth test NEVER) of list l in one tile of that state. The TA applies a change of the user clip, rectangle or mode, one strip early
 * (Dev.Box bug 18, every chip revision): this strip stands between the last visible one and the change. The end of a list is a change
 * too, where that strip is clipped: KOS closes each list with a header without clip (pvr_blank_polyhdr). */
static inline void ta_none(uint32_t *e, int l, uint32_t clip) {
    static const uint32_t type[TA_NLISTS] = { [TA_OP] = PVR_LIST_OP_POLY, [TA_PT] = PVR_LIST_PT_POLY, [TA_TR] = PVR_LIST_TR_POLY };
    const float x = (float)((clip >> 15 & 31) * 32), y = (float)((clip >> 10 & 31) * 32);
    for (int i = 0; i < 32; i++) e[i] = 0;
    e[0] = PVR_CMD_POLYHDR | TA_PCW_STRIP6 | type[l] << 24 | (clip ? PVR_USERCLIP_INSIDE << 16 : 0);
    e[1] = PVR_DEPTHCMP_NEVER << 29 | 1u << 26;
    e[2] = (l == TA_PT ? PVR_BLEND_SRCALPHA << 29 | PVR_BLEND_INVSRCALPHA << 26 : PVR_BLEND_ONE << 29 | PVR_BLEND_ZERO << 26) | PVR_FOG_DISABLE << 22 | (uint32_t)(l != TA_OP) << 20;
    for (int i = 0; i < 3; i++) {
        const float v[3] = { x + (i == 1 ? 2.25f : 0.25f), y + (i == 2 ? 2.25f : 0.25f), 1.0f / 65536 };   /* far away: ta_pass.h takes every punch-through strip for one that writes depth */
        e[8 * i + 8] = i == 2 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
        __builtin_memcpy(e + 8 * i + 9, v, 12);
    }
}
extern uint32_t ta_end_clip[TA_NLISTS];                 /* clip state of the last strip of each list of the scene being sent: set before ta_scene and the ta_send_list that ends a list */
/* Small-triangle cull (ISP/TSP word culling mode 1 "cull if small": |det| < FPU_CULL_VAL, register 0x078, KOS
 * PVR_OBJECT_CLIP; det = twice the screen area in pixels^2). A zero-area triangle (repeated vertex in a strip, collinear
 * vertices) is drawn by the GS as nothing; the CLX2 ISP derives its edge and depth planes from 1/det and draws it as a
 * one-scanline span across the triangle's box, over the geometry (console b cc29e8dd: red / white / blue streaks at
 * the sides of Sonic and Chip). Flycast's GL rasterizer drops it and ignores mode 1. 1/8: removes exact and float-noise
 * zero areas; a GS triangle of < 1/16 px^2 covers a pixel centre with probability < 1/16. */
#define TA_CULL_DET 0.125f

typedef struct { uint32_t s[TA_NLISTS], e[TA_NLISTS], ls[TA_NLISTS], le[TA_NLISTS]; } ta_seg_t;   /* entry ranges [s,e) per list; ta_less there */

extern uint8_t ta_pool[];
extern uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS];
/* what every writer of entries reads and writes, in two cache lines */
typedef struct {
    uint32_t *wp[TA_NLISTS]; uint32_t cnt[TA_NLISTS], free, used;
    uint32_t *we[TA_NLISTS]; uint32_t less[TA_NLISTS], lim, pass;
} ta_hot_t;
extern ta_hot_t ta_hot;
#define ta_wp ta_hot.wp                                  /* next free slot */
#define ta_we ta_hot.we                                  /* end of the list's current chunk */
#define ta_cnt ta_hot.cnt                                /* entries of each list this frame */
#define ta_less ta_hot.less
#define ta_free ta_hot.free                              /* a bit a chunk: not in use. The lowest is handed out next (long runs for the DMA) */
#define TA_FREE_ALL (~0u >> (32u - TA_NCHUNKS))
_Static_assert(TA_NCHUNKS <= 32, "ta_free");
#define ta_used ta_hot.used                              /* chunks in use */
#define ta_nfree 0u                                      /* (the readers' ta_used - ta_nfree: branches under way still write it) */
#define ta_lim ta_hot.lim                                /* chunks that may be in use: TA_NCHUNKS, or less while a streamed
                                                          * scene's vertex-buffer budget bounds the pool (gs_pvr.c strm_lim) */
#define ta_pass ta_hot.pass                              /* pass of the open scene, 0 first */
/* Parameter bytes the entries of list l in the pool certainly store less than TA_VRAM_NUM / TA_VRAM_DEN of their input: added by
 * the writers that know (headers and clips store nothing; dc_strip.c: its strips' lengths), never too much: ta_less. */
/* Entries of list l whose writer knows that they are vertices of whole strips with a depth below TA_FAR_Q, or at most ta_farz[l], as ascending ranges [s, e) (ta_pass.h
 * tz_pass need not read them), in the translucent list also with an alpha above 0. Below 1 also after gs_pvr.c rs_z (8 steps of 2^-15). Full: the rest is read. */
#define TA_FAR_MAX 128u
#define TA_FAR_W 1.002f                                  /* w above it: depth certainly below TA_FAR_Q */
#define TA_FAR_Q 0.9985f
extern uint16_t ta_farr[TA_NLISTS][TA_FAR_MAX][2];
extern uint32_t ta_farn[TA_NLISTS];
extern int32_t ta_farz[TA_NLISTS];                      /* no depth in the list's ranges is above it (float bits; to within TZ_ULP steps); below 1: they are below TA_FAR_Q */
/* a / b for a + b < 2^24, b > 0: exact in both rounding modes (a quotient below n is at least 1 / b away from it, half a step of the float at n is less), one FDIV instead of __udivsi3 */
static inline __attribute__((always_inline)) uint32_t ta_udiv(const uint32_t a, const uint32_t b) { return (uint32_t)(int32_t)((float)(int32_t)a / (float)(int32_t)b); }
/* The n entries before d (where the next one goes; the same chunk as ta_wp, not committed yet) of the list whose ta_less that is. */
static inline void ta_far_add(uint32_t l, uint32_t s, uint32_t e) {   /* [s, e) of list l, behind its other ranges */
    const uint32_t k = ta_farn[l];
    uint16_t *const r = ta_farr[l][k];
    if (k && r[-1] == s) r[-1] = (uint16_t)e;
    else if (k < TA_FAR_MAX) { r[0] = (uint16_t)s; r[1] = (uint16_t)e; ta_farn[l] = k + 1; }
}
static inline void ta_far(const uint32_t *less, const uint32_t *d, uint32_t n, uint32_t a) {   /* a: none is drawn with alpha 0 */
    if (!a && less == &ta_less[TA_TR]) return;
    const uint32_t l = (uint32_t)(less - ta_less), e = ta_cnt[l] + (uint32_t)((d - ta_wp[l]) >> 3);
    ta_far_add(l, e - n, e);
}
static inline void ta_far_z(const uint32_t *less, float q) {   /* ... whose depths are at most q (to within ta_pass.h TZ_ULP steps) */
    int32_t *const z = &ta_farz[less - ta_less], b;
    __builtin_memcpy(&b, &q, 4);
    if (b > *z) *z = b;
}
extern uint32_t ta_peak;                                 /* most chunks in one frame */
extern uint32_t ta_ovf;
extern int ta_mode;
extern int ta_is_open;                                   /* between ta_open and ta_close */
extern uint32_t ta_set_waits, ta_set_wait_us;            /* large scenes that had to wait for set 0 */
uint32_t ta_wait_idle(void);                             /* until the PVR has drawn every closed scene; returns us */
void ta_peak_report(void);                               /* PVR-PEAK line (not with DC_NOSTATS) */
extern uint32_t ta_guard_n;                              /* PVR-GUARD events (tests) */
void ta_guard_type(int l, uint32_t pcw);                   /* dev builds: every state header a list gets: pcw must name list l */
void ta_guard_bg(uint32_t what);                         /* dev builds: a scene began without its first strip (2) or its background (0 no capture, 1 copy, 3 flat) */
extern uint32_t ta_guard_own;                            /* those of a scene that samples its own target (dev builds) */
/* Object pointers the TA will need for entries [s, e) of list l, from one run of `run` entries per chunk (TA_OPB_RUN: an
 * estimate; TA_CHUNK: all entries); also added tile by tile to ta_opb_pool[l]. */
#define TA_OPB_RUN 12u
extern uint8_t ta_whole[TA_NCHUNKS];                     /* pool chunks ta_opb_est reads whole: large objects are known to be there; 0 when a chunk is handed out */
static inline void ta_look(const uint32_t *end) {        /* end: behind an entry of the chunk (a chunk's end counts to it) */
    const uint32_t c = (uint32_t)((uintptr_t)end - 32 - (uintptr_t)ta_pool) >> (TA_CHUNK_SHIFT + 5);
    if (c < TA_NCHUNKS) ta_whole[c] = 1;
}
extern uint32_t ta_tight;                                /* scenes were not rendered for want of pointer room (pvr_ta.c scene_over): eighths of it to leave free */
uint32_t ta_opb_est(int l, uint32_t s, uint32_t e, uint32_t run);
extern uint32_t ta_opb_draw[TA_NLISTS];                   /* += vertices of those entries in objects on the target (same sample) */
extern uint32_t ta_opb_i[TA_NLISTS];                      /* entries of list l counted in ta_opb_pool (gs_pvr.c opb_scan); 0 with its chunks */
void ta_opb_add(int l);
extern uint16_t ta_opb_tile[TA_NLISTS][TA_TILES], ta_opb_pool[TA_NLISTS][TA_TILES];   /* quarter pointers per tile: sent of the
                                                          * streamed scene / of its pool entries (gs_pvr.c opb_ok) */
/* Overflow words, the larger of (ta_opb_tile + ta_opb_pool) x k / 256 and ta_opb_tile + ta_opb_pool x kp / 256;
 * *sent: of ta_opb_tile alone. */
uint32_t ta_opb_words(uint32_t k, uint32_t kp, uint32_t *sent);
/* Overflow words the TA has used for the open scene (TA_NEXT_OPB); 0 when the register is not modelled (Flycast). */
uint32_t ta_opb_sent(void);
/* Parameter bytes the TA has stored for the open scene, all its passes (TA_ITP_CURRENT), once what was sent has arrived; 0 when the registers are not modelled (Flycast). */
uint32_t ta_vb_sent(void);
/* The pointer room needs no look at the entries: the TA's register can be read, the last picture took less than TA_OPB_QUIET words, and so does this one so far:
 * by the register, once all that was sent has arrived (sent entries; 0: no list is open), and for the entries that wait twice their share of that.  A scene that
 * needs more all of a sudden is noticed on its way, at the latest by scene_over, which holds it back. */
#define TA_OPB_QUIET (TA_OPB_CAP / 8u * 3u)
int ta_opb_quiet(uint32_t sent, uint32_t wait);
/* The same up to TA_OPB_MID words in the last picture, for a scene that streams: the words this one has taken, 0: look. gs_pvr.c opb_near does the rest. */
#define TA_OPB_MID (TA_OPB_CAP / 8u * 5u)
uint32_t ta_opb_mid(uint32_t sent);
void ta_strm_begin(void);                                /* after ta_open: more passes may come, the render waits for ta_strm_last */
int ta_pass_begin(void);                                 /* the three lists have ended (ta_send_list): the scene goes on with new ones; 0: it cannot, close it */
void ta_strm_last(void);                                 /* before the last pass's first list end: rendered when its lists are in */
extern uint32_t ta_strm_vram;                            /* bytes the streamed scene being closed is reckoned to store (hang report) */
extern int ta_keepz;                                     /* the scene may go on with a further pass after the list being ended: what it writes to the depth buffer counts (ta_pass.h) */
#ifndef DC_NOSTATS
extern uint32_t ta_strm_open, ta_strm_est;               /* TA check: the next ta_open is a streamed scene; its estimate */
extern uint32_t ta_strm_ref;                             /* streamed scenes ended for the pointer bound */
#endif

uint32_t ta_more(int l);    /* the chunk behind list l's current one in memory becomes its next, and ta_we[l] that one's end: 1; 0: it is in use, or the pool used up.  The caller
                             * then writes entries beyond the old end before anything else asks about the list (ta_release: ta_wp is in the chunk that ends at ta_we) */
uint32_t *ta_grow(int l);   /* new current chunk for list l (its current one is full); NULL when the pool is used up */
void ta_cut(int l, uint32_t n);   /* list l ends after its first n entries (> 0; those behind are of the open batch: nothing has read them): the chunks behind are free again */

/* Free entries in list l's current chunk (contiguous room for the fast vertex path). */
static inline __attribute__((always_inline)) uint32_t ta_room(int l) { return (uint32_t)(ta_we[l] - ta_wp[l]) >> 3; }
/* Chunks ta_grow may still hand out. */
static inline __attribute__((always_inline)) uint32_t ta_free_chunks(void) { const uint32_t u = ta_used - ta_nfree; return u < ta_lim ? ta_lim - u : 0; }
/* Can list l take n more entries (current chunk + unused chunks)? */
static inline int ta_avail(int l, uint32_t n) { return ta_room(l) + ta_free_chunks() * TA_CHUNK >= n; }
/* Entry i (< ta_cnt[l]) of list l. */
static inline uint32_t *ta_entry(int l, uint32_t i) {
    return (uint32_t *)(ta_pool + ((uint32_t)ta_chunk[l][i >> TA_CHUNK_SHIFT] << (TA_CHUNK_SHIFT + 5)) + ((i & (TA_CHUNK - 1)) << 5));
}
/* After writing n entries at ta_wp[l] (n <= ta_room(l)). */
static inline __attribute__((always_inline)) void ta_commit(int l, uint32_t n) { ta_wp[l] += 8 * n; ta_cnt[l] += n; }

/* 32-byte slot at the end of list l (NULL when the pool is full: counted in ta_ovf). The first longword is
 * written with MOVCA.L by ta_put_vertex() so the cache line is allocated without a read from RAM. */
static inline uint32_t *ta_alloc(int l) {
    uint32_t *d = ta_wp[l];
    if (__builtin_expect(d == ta_we[l], 0) && !(d = ta_grow(l))) { ta_ovf++; return 0; }
    ta_wp[l] = d + 8; ta_cnt[l]++;
    return d;
}
static inline void ta_movca(uint32_t *d, uint32_t w0) {
#if defined(__sh__)
    register uint32_t r0 __asm__("r0") = w0;
    __asm__ __volatile__("movca.l r0,@%1" : : "z"(r0), "r"(d) : "memory");
#else
    d[0] = w0;
#endif
}
/* list l's entries e + up .. t - 1 to e ..: a stretch inside two chunks at a time, forwards (they may overlap) */
static inline void ta_up(int l, uint32_t e, const uint32_t up, const uint32_t t) {
    while (e + up < t) {
        uint32_t n = t - e - up, a = TA_CHUNK - (e & (TA_CHUNK - 1)), b = TA_CHUNK - ((e + up) & (TA_CHUNK - 1));
        uint32_t *d = ta_entry(l, e); const uint32_t *s = ta_entry(l, e + up);
        if (a < n) n = a;
        if (b < n) n = b;
        e += n;
        do {
            __builtin_prefetch(s + 8);
            const uint32_t w0 = s[0], w1 = s[1], w2 = s[2], w3 = s[3], w4 = s[4], w5 = s[5], w6 = s[6], w7 = s[7];
            ta_movca(d, w0); d[1] = w1; d[2] = w2; d[3] = w3; d[4] = w4; d[5] = w5; d[6] = w6; d[7] = w7;
            d += 8; s += 8;
        } while (--n);
    }
}
/* Copy one 32-byte parameter (header/vertex) into list l. Returns 0 on overflow. */
static inline int ta_put32(int l, const uint32_t *src) {
    uint32_t *d = ta_alloc(l);
    if (!d) return 0;
    ta_movca(d, src[0]);
    d[1] = src[1]; d[2] = src[2]; d[3] = src[3]; d[4] = src[4]; d[5] = src[5]; d[6] = src[6]; d[7] = src[7];
    return 1;
}

typedef struct {
    uint64_t wait_ns, submit_ns, scene_ns;   /* last frame: pvr_wait_ready, list submission, whole ta_scene calls */
    uint64_t dmawait_ns;                     /* last frame: waits for queued TA DMA before CPU writes to the TA */
    uint32_t bytes, xfers, scenes, dma_xfers; /* last frame */
    uint32_t chunks, flushes, passes;        /* last frame: most pool chunks used by one batch, mid-frame flushes, further passes (ta_pass_begin) */
    uint32_t lbytes[TA_NLISTS], scene_peak;  /* last frame: bytes sent per list; most bytes of one scene (vertex buffer) */
#define TA_STATS_LISTS 1
} ta_frame_stats_t;
extern uint32_t ta_fogcol;               /* fog colour of the scene being built */
extern float ta_fogl[2];                 /* its fog table's line (ta_fog.h: fa, fb), fb 0: none of its headers asks for the table */
void ta_pal(uint32_t unit, const uint32_t *e);   /* 16 palette colours, never while the PVR draws */
extern ta_frame_stats_t ta_last, ta_cur;

void ta_init(void);
/* Submit one PVR scene. rtt == NULL: on-screen framebuffer; else render-to-texture into rtt (render_w x render_h,
 * stride_px pixels per row, 16-bit). seg[0..nseg): entry ranges, sent in order per list (adjacent ranges and pool-contiguous chunks merged).
 * = ta_open + ta_send_list per list + ta_close. */
void ta_scene(pvr_ptr_t rtt, uint32_t render_w, uint32_t render_h, uint32_t stride_px,
              ta_seg_t *seg, int nseg);   /* (seg[].s[TA_TR] may move on: ta_pass.h tz_lead) */
/* Scene in steps (one scene at the TA at a time). ta_send_list(keep_open = 1): the list stays open at the TA (no
 * end-of-list; the store queues are released) so a later ta_send_list of the same list continues it; the list's ranges may
 * then be released, although the DMA may still read them: ta_grow waits before it hands such a chunk out. Returns the bytes sent. */
/* 1: scene open; 0: not kicked (kick guard, pvr_ta.c: bad render target, reported) - send nothing, no ta_close. */
int ta_open(pvr_ptr_t rtt, uint32_t render_w, uint32_t render_h, uint32_t stride_px, int small);   /* small: at most TA_SET1_MAX entries in all */
/* Movie YUV converter (src/movie/dc_movie.c): ta_yuv_begin before a frame's first macroblock row (the PVR is idle
 * until ta_yuv_end: no render start can reset the converter mid-frame), ta_yuv_end(complete) after it; complete 0
 * (frame short of its macroblock count) is reported by the kick guard. */
void ta_yuv_begin(void);
void ta_yuv_end(int complete);
uint32_t ta_send_list(int l, const ta_seg_t *seg, int nseg, int keep_open);
/* The pass over a list's entries that ta_send_list makes first (ta_pass.h), once per list. Called alone (keep_open 0) for a
 * complete list that will go to the TA after a later one, so that the later one is compared with its depths. */
void ta_depths(int l, const ta_seg_t *seg, int nseg, int keep_open);
void ta_close(void);
/* Depth-only TR entries (clip, header, strips) of the scene last rendered into this capture: *e, returns the count
 * (ta_pass.h "depth kept over a mid-frame flush"). */
uint32_t ta_zkeep(pvr_ptr_t capture, const uint32_t **e);
void ta_zdrop(pvr_ptr_t capture);   /* forget them: a scene that draws this capture anew was made */
/* Return every pool chunk of list l (all its entries are sent or dead) and empty the list. */
void ta_release(int l);
/* End of frame: reset the pool, roll stats. */
void ta_frame_end(void);
/* Mid-frame batch flush (gs_pvr.c batch_flush, after its scenes were submitted): reset the pool, keep the frame stats. */
void ta_flush(void);
/* texture check, stats builds (ta_texchk.h) */
void dc_texchk_upload(const void *blk, const void *dst, const void *src, uint32_t n);
void dc_texchk_report(void);
#endif
