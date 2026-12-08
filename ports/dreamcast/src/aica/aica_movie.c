/* Movie audio: one-shot AST1 stream from a sequential byte source, A/V master clock (aica_movie.h).
 * Built on aica_ast.c: the .AST file is read strictly in file order (header, then main blocks channel-interleaved),
 * so a small RAM staging FIFO in front of the AST reader is enough; aica_ast only refills a ring block when the
 * staging FIFO holds all of it (aica_ast_set_avail), so nothing ever blocks on the source. */
#include <kos.h>
#include <arch/timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "aica_ast.h"
#include "aica_movie.h"

#define STAGE  (24u * 1024u)            /* header + 2 stereo blocks (one block = channels x 4 KiB) */
#define LOW    AST_BLOCK                /* underrun: park below one block ahead of the cursor (371 ms at 22,050 Hz) */
#define HIGH   (2u * AST_BLOCK)         /* resume from an underrun at two blocks (or the rest of the stream) */

struct aica_mv {
    aica_mv_src src;
    uint8_t *stage; uint32_t s_rd, s_wr;    /* valid bytes [s_rd, s_wr); stage[s_rd] is file offset base */
    uint32_t base;
    int eof, state, want, started, paused, starved, db;
    int budget;                             /* ring blocks one playing poll may refill (bounds the poll time) */
    aica_ast_t *p;
    uint32_t clk_paused;
    aica_mv_stats_t st;
};

static void pull(aica_mv_t *m) {
    if (m->eof) return;
    if (m->s_rd && STAGE - m->s_wr < 8192u) {          /* compact only when the tail gets short */
        memmove(m->stage, m->stage + m->s_rd, m->s_wr - m->s_rd);
        m->s_wr -= m->s_rd; m->s_rd = 0;
    }
    while (m->s_wr < STAGE) {
        int32_t r = m->src.read(m->src.ctx, m->stage + m->s_wr, STAGE - m->s_wr);
        if (r < 0) { m->eof = 1; break; }
        if (!r) break;
        m->s_wr += (uint32_t)r; m->st.bytes += (uint32_t)r;
    }
}
/* ast_read_fn over the staging FIFO: reads are sequential (gaps, e.g. the header padding, are skipped) */
static int st_read(void *ctx, uint32_t off, void *dst, uint32_t n) {
    aica_mv_t *m = ctx;
    uint32_t have = m->s_wr - m->s_rd, skip = off - m->base;
    if (off < m->base || skip > have) return 0;
    if (n > have - skip) n = have - skip;
    memcpy(dst, m->stage + m->s_rd + skip, n);
    m->s_rd += skip + n; m->base += skip + n;
    return (int)n;
}
static int st_avail(void *ctx, uint32_t end_off) {
    aica_mv_t *m = ctx;
    if (!m->budget || !(m->eof || m->base + (m->s_wr - m->s_rd) >= end_off)) return 0;
    if (m->budget > 0) m->budget--;
    return 1;
}
static void park(aica_mv_t *m) { aica_ast_pause(m->p, m->paused || m->starved); }
static int ready(aica_mv_t *m) {
    return m->p && (aica_ast_buffered(m->p) >= AICA_MV_PREFILL * AST_BLOCK || aica_ast_src_done(m->p));
}
static void go(aica_mv_t *m) {
    park(m);                                            /* paused before key-on: starts parked */
    aica_ast_go(m->p);
    m->started = 1; m->state = AICA_MV_PLAYING;
}

aica_mv_t *aica_mv_open(const aica_mv_src *src) {
    aica_mv_t *m = calloc(1, sizeof *m);
    if (!m) return NULL;
    m->stage = malloc(STAGE);
    if (!m->stage) { free(m); return NULL; }
    m->src = *src; m->state = AICA_MV_PREP;
    return m;
}
int aica_mv_poll(aica_mv_t *m) {
    uint64_t t0 = timer_us_gettime64();
    int playing = m->state == AICA_MV_PLAYING;
    m->budget = playing ? 2 : -1;                       /* steady state: 1 block per 371 ms at 22,050 Hz */
    if (m->state == AICA_MV_PREP || m->state == AICA_MV_PLAYING) {
        pull(m);
        if (!m->p && (m->s_wr - m->s_rd >= sizeof(ast_hdr_t) || m->eof)) {
            m->p = aica_ast_open(st_read, m);
            if (!m->p) { printf("AICA MISS movie: not an AST1 stream\n"); m->state = AICA_MV_ERROR; goto out; }
            aica_ast_set_loop(m->p, 0);                 /* movie audio is one-shot (sequential reads) */
            aica_ast_set_avail(m->p, st_avail);
            aica_ast_set_db(m->p, m->db);
        }
        if (m->p && !m->started) {
            for (int k = 0; k < 3 && !ready(m); k++) { aica_ast_prepare(m->p, AICA_MV_PREFILL); pull(m); }
            if (m->want && ready(m)) go(m);
        } else if (m->p && m->state == AICA_MV_PLAYING) {
            int alive = 1;
            for (int k = 0; k < 4; k++) {               /* the staging FIFO holds ~2 blocks: refill, pull, repeat */
                alive = aica_ast_poll(m->p);
                uint32_t b = m->st.bytes;
                if (!alive) break;
                pull(m);
                if (m->st.bytes == b) break;
            }
            if (!alive) m->state = AICA_MV_END;
            else {
                uint32_t buf = aica_ast_buffered(m->p);
                int done = aica_ast_src_done(m->p);
                if (!m->starved && !done && buf < LOW) { m->starved = 1; m->st.underruns++; park(m); }
                else if (m->starved && (done || buf >= HIGH)) { m->starved = 0; park(m); }
            }
        }
    }
out:
    m->st.polls++;
    uint32_t dt = (uint32_t)(timer_us_gettime64() - t0);
    m->st.poll_us += dt;
    if (playing && dt > m->st.poll_us_max) { m->st.poll_us_max = dt; m->st.poll_max_at = m->st.polls; }
    return m->state;
}
int aica_mv_state(aica_mv_t *m) { return m->state; }
int aica_mv_ready(aica_mv_t *m) { return ready(m); }
void aica_mv_start(aica_mv_t *m) {
    m->want = 1;
    if (!m->started && m->state == AICA_MV_PREP && ready(m)) go(m);
}
uint32_t aica_mv_total(aica_mv_t *m) { return m->p ? aica_ast_hdr(m->p)->end : 0; }
uint32_t aica_mv_rate(aica_mv_t *m) { return m->p ? aica_ast_hdr(m->p)->rate : 0; }
uint32_t aica_mv_clock(aica_mv_t *m) {
    if (!m->started) return 0;
    if (m->state == AICA_MV_END) return aica_mv_total(m);
    if (m->paused) return m->clk_paused;
    uint64_t t0 = timer_us_gettime64(), c = aica_ast_clock(m->p);
    m->st.clock_us += timer_us_gettime64() - t0;
    return c > aica_mv_total(m) ? aica_mv_total(m) : (uint32_t)c;
}
uint64_t aica_mv_time_us(aica_mv_t *m) {
    uint32_t r = aica_mv_rate(m);
    return r ? (uint64_t)aica_mv_clock(m) * 1000000u / r : 0;
}
void aica_mv_pause(aica_mv_t *m, int on) {
    on = on != 0;
    if (on == m->paused) return;
    if (on) { m->clk_paused = aica_mv_clock(m); m->paused = 1; }
    else {
        m->paused = 0;                                  /* samples the park consumed while paused */
        if (m->started && m->state == AICA_MV_PLAYING) m->st.pause_skip += (uint32_t)(aica_ast_clock(m->p) - m->clk_paused);
    }
    if (m->p) park(m);
}
void aica_mv_set_db(aica_mv_t *m, int db10) { m->db = db10; if (m->p) aica_ast_set_db(m->p, db10); }
const aica_mv_stats_t *aica_mv_stats(aica_mv_t *m) { return &m->st; }
void aica_mv_close(aica_mv_t *m) {
    if (!m) return;
    if (m->p) { aica_ast_stop(m->p); aica_ast_close(m->p); }
    free(m->stage);
    free(m);
}
