/* The file pages a play of this stage asks the disc for, in order (src/mem/file_order.txt; docs/GDROM.md "Reading on after a file page").
 * A page = sector of its AFS entry + offset in the entry's unpacked bytes; the heap address may cut an entry elsewhere than in the runs the
 * table comes from, so offsets less than half a page apart are the same page. No list for a stage: everything below says "none". */
#ifndef DC_FILEORDER_H
#define DC_FILEORDER_H
#include <stdint.h>
#define FO_WEAK __attribute__((weak))                    /* test ELFs link dc_vmem.c and dc_cold.c without it */
#define FO_MAX 64u                                       /* pages of a stage at most (tools/file_order.py cuts there) */
void dc_fo_stage(uint32_t id) FO_WEAK;                           /* a load or a play of this stage begins */
uint32_t dc_fo_n(void) FO_WEAK;                                  /* pages in the list */
int dc_fo_find(uint32_t sa, uint32_t eo) FO_WEAK;                /* place of a page in the list, -1 = not in it (any context) */
void dc_fo_asked(uint32_t sa, uint32_t eo) FO_WEAK;              /* the game asked for it */
int dc_fo_next(uint32_t k, uint32_t *sa, uint32_t *off) FO_WEAK; /* k-th page to read ahead: those after the one asked for last, then the ones before it; its place, -1 = no more */
void dc_fo_tried(int i, int ok) FO_WEAK;                         /* read ahead once: ok 0 for nothing (given up), 1 = filed. 4 reads for nothing or 2 filed ones (one counts as two) at most */
int dc_fo_left(int i) FO_WEAK;                                   /* 1 = still to be read ahead: not asked for, not read too often */
int dc_fo_was(int i) FO_WEAK;                                    /* 1 = asked for since the play or load began */
static inline uint32_t fo_count(void) { return dc_fo_n ? dc_fo_n() : 0; }
static inline int fo_find(uint32_t sa, uint32_t eo) { return dc_fo_find ? dc_fo_find(sa, eo) : -1; }
#endif
