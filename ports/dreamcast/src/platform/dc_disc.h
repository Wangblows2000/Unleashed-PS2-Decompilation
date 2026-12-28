#ifndef DC_DISC_H
#define DC_DISC_H
/* Raw GD-ROM access to the high-density data track (ISO9660 with absolute extents; KOS /cd only mounts the
 * low-density track of a GD-ROM). Thread-safe: every drive command is issued under one lock, either by the
 * caller (synchronous calls) or by the reader thread (asynchronous requests). Reads use G1 ATA DMA
 * (dc_gdread.h) into 32-byte aligned SH-4 RAM (P1); any other destination (PS2 heap
 * addresses mapped by the TLB, unaligned buffers) goes through a DMA bounce buffer + memcpy. Failed reads are
 * repeated, with a restart of the drive; one that stays bad stops the game with the drive's error. See docs/GDROM.md. */
#include <stdint.h>
typedef struct { uint32_t lba; uint32_t size; } dc_disc_file;
int dc_disc_init(void);                                       /* 0 ok */
int dc_disc_open(const char *path, dc_disc_file *out);        /* '/' or '\\' separators, case-insensitive */
int dc_disc_read(const dc_disc_file *f, uint32_t sct, uint32_t nsct, void *buf); /* sectors rel. to file; 0 ok */
int dc_disc_read_lba(uint32_t lba, uint32_t nsct, void *buf); /* absolute LBA; 0 ok */
int dc_disc_read_on(uint32_t lba, uint32_t nsct, void *buf, int seek);  /* only if the drive is idle and (seek 0) stands at lba: else 1, nothing read */
int dc_disc_idle(void);                                             /* no request waits or runs */
/* Byte-granular read (head/tail sectors through a small sector cache, whole sectors straight to buf); 0 ok. */
int dc_disc_read_bytes(const dc_disc_file *f, uint32_t off, uint32_t len, void *buf);
/* Whole file into dst (capacity cap): a DCZ1 file ('DCZ1', u32 raw size, u32 deflate size, u32 0, raw deflate) is
 * inflated while its later sectors are still being read; any other file is read as stored. Returns the bytes
 * written (raw size), or -1 (read error, corrupt stream, cap too small). Not for IRQ / reader-thread context. */
long dc_disc_read_file_z(const dc_disc_file *f, void *dst, uint32_t cap);

/* ---- asynchronous requests (reader thread, started on first use) ----
 * The reader thread runs above the EE threads' KOS priority and sleeps while the DMA runs, so the game keeps
 * the CPU. done() (optional) runs on the reader thread after state is final; it may set up and resubmit the
 * same request (chained transfers). Requests are FIFO; front = 1 queues ahead of pending work (latency-critical
 * small reads: file headers, audio streaming). */
enum { DC_DISC_REQ_IDLE = 0, DC_DISC_REQ_QUEUED, DC_DISC_REQ_BUSY, DC_DISC_REQ_OK, DC_DISC_REQ_ERR };
typedef struct dc_disc_req dc_disc_req;
#define DC_DISC_TRY 2
struct dc_disc_req {
    uint32_t lba, nsct;
    void *buf;
    void (*done)(dc_disc_req *r);
    void *user;
    volatile int32_t state;
    dc_disc_req *next;
    uint8_t opt;          /* 0: a read that stays bad (about 30 s of tries) stops the game on the hang screen. 1: may fail (a read-ahead), two
                           * tries at once. DC_DISC_TRY + k: may fail, one try, the caller's k-th: it pauses, others read meanwhile (music) */
    uint8_t ahead;        /* set by dc_disc_submit: DC_DISC_AHEAD */
    uint8_t urgent;       /* the same: at the front, opt 0: the game stands still for it */
    uint32_t t0;          /* the same: ms */
};
#define DC_DISC_AHEAD (-1)   /* dc_disc_submit's `front`: at the end, and not begun while the drive is held (dc_disc_hold) */
/* on: several commands follow each other, with work between them (a page of a game file read again); a read-ahead or a piece of music
 * (opt >= DC_DISC_TRY) does not get in between.
 * Every other read goes on as usual. Calls may nest; each on needs its off.
 * In play they also wait DC_DISC_NEXT ms after a read the game stood still for (often it needs the next page at once), but not once they are DC_DISC_LATE ms old. */
#define DC_DISC_NEXT 60u
#define DC_DISC_LATE 250u
#define DC_DISC_ROW 150u     /* a piece of music that ended this long ago has no next one waiting behind it */
int  dc_disc_music(void);                         /* 1: pieces of music follow each other: no code page is read ahead now (dc_cold.c) */
void dc_disc_hold(int on);
int  dc_disc_submit(dc_disc_req *r, int front);   /* 0 queued, -1 no reader thread */
int  dc_disc_wait(dc_disc_req *r);                /* blocks (not for IRQ context) until OK/ERR; 0 = OK */
void dc_disc_wait_any(void);                      /* blocks until the next request completes */

/* ---- statistics / test hooks ---- */
typedef struct {
    uint32_t reqs, sectors, dma_sectors, bounce_sectors, pio_sectors, retries, errors, cache_hits, cache_misses;
    uint32_t p0_sectors;           /* DMA straight into TLB-mapped (PS2) memory via its physical pages */
    uint64_t busy_us;           /* time spent inside drive commands */
} dc_disc_stats_t;
extern dc_disc_stats_t dc_disc_stats;
void dc_disc_stats_print(const char *tag);
int dc_disc_on_reader(void);     /* on the reader thread: nothing here may wait for a lock whose holder can fault (dc_dbgio.c) */
/* Benchmark model of a slower drive (0 = off): each transfer takes at least seek_us + bytes / kbps. Test ELFs
 * only (emulator drive reads are near-instant); never set in game builds. */
extern uint32_t dc_disc_sim_kbps, dc_disc_sim_seek_us;
extern int dc_disc_p0_direct;   /* 1 (default): TLB-mapped destinations by direct DMA when src/dma is linked */
extern int dc_disc_use_dma;     /* 1 (default): DMA; 0: PIO (benchmark comparison) */
#endif
