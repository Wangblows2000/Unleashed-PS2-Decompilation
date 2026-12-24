#ifndef DC_PADLATCH_H
#define DC_PADLATCH_H
/* Pad button latch: no press or release between two reads of the pad is lost.
 *
 * The pad is sampled every vblank, but the game reads it (scePadRead 0x0066E500) once per game update and makes its own press /
 * release edges from two reads. A tap shorter than an update fell between two reads. So: a button that differed from what
 * the last read was told at any vblank since is reported changed at the next read, once; the read after it gets the state of
 * the pad again. A button that did not move in between, and any pad read every vblank, reads as before; an edge is never
 * later than without the latch. Movements older than PL_AGE vblanks without a read (a stage load) are forgotten: only the
 * state of the pad counts then.
 * No KOS headers: host test tests/input/test_padlatch.sh. Callers mask interrupts (pad thread against the reader). */
#include <stdint.h>
#define PL_AGE 30
typedef struct {
    uint16_t told;    /* pressed bits of the last read */
    uint16_t moved;   /* bits that differed from it at a vblank since */
    uint16_t age;     /* vblanks since that read */
} dc_padlatch_t;
static inline uint16_t dc_padlatch_out(const dc_padlatch_t *l) { return l->told ^ l->moved; }   /* the bits to report */
/* one vblank: cur = the pressed bits of the pad; returns the bits to report */
static inline uint16_t dc_padlatch_tick(dc_padlatch_t *l, uint16_t cur) {
    const uint16_t diff = cur ^ l->told;
    if (l->age < PL_AGE) { l->age++; l->moved |= diff; }
    else l->moved = diff;
    return dc_padlatch_out(l);
}
/* one read that was given the bits got: what it was told is done with; a movement that came after its frame stays */
static inline void dc_padlatch_read(dc_padlatch_t *l, uint16_t got) {
    l->moved &= (uint16_t)~(got ^ l->told);
    l->told = got;
    l->age = 0;
}
#endif
