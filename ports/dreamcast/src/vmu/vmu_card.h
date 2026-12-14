/* Virtual PS2 memory card on a Dreamcast VMU (portable C over vmu_fs; host-testable).
 *
 * The game's libmc/CMemoryCard code is retained unchanged; dc_rpc_mc.c decodes its mcserv RPCs and calls this
 * layer with PS2 paths. PS2 model: root -> top-level directories -> files (this game: BASLUS-21846SYS and
 * BASLUS-21846DAT0..5, each holding the data file, vew.ico and icon.sys).
 *
 * Storage: one VMU file per PS2 top-level directory ("SONICUL" + 4-char code + copy letter A/B, e.g. SONICULDAT0A),
 * each a standard VMS data file (BIOS-visible header + one 32x32 icon frame, no eyecatch) whose payload is a
 * versioned container:
 *   0x00 u32 'SUVM'  0x04 u16 version (2; 1 is still read)  0x06 u16 flags (bit0 LZ body)  0x08 u32 generation
 *   0x0C u32 body length  0x10 u32 stored length  0x14 u32 CRC-32(body)  0x18 u32 CRC-32(header 0..0x17)  0x1C body
 *   body: u8 namelen, dir name, u16 nfiles, per file {u8 namelen, name, u32 size, u16 attr, u8 flags (bit0 virtual,
 *         bit1 (v2) stored as XOR with the directory's icon.sys template, see mcc_isys_template), u8 time[8]
 *         (sceMcStDateTime)}, then the stored file contents in table order.
 * The game writes icon.sys (964 B) from fixed data: colours, lights, the title "SONIC UNLEASHED SYSTEM DATA" /
 * "SONIC UNLEASHED GAME DATA<n>" and "vew.ico" three times; XOR with the template rebuilds it exactly (lossless for
 * any bytes; all zero, so nearly free after LZ, when the game's bytes equal the template).
 * Atomic update: a directory is rewritten as the OTHER copy letter with generation+1, read back and compared, and
 * only then is the previous copy deleted. Load picks the valid copy with the highest generation, so an interruption
 * at any point leaves either the previous or the new save (never neither). Copies failing magic/version/CRC are
 * ignored; a directory with no valid copy is shown with no files, which the game's own check (icon.sys must exist
 * with 964 bytes) reports as damaged data.
 * Virtual files: *.ico (PS2 3D browser icons, 61,888 B here; the game never reads them back -- only libmc Read
 * calls from the load state machine 0x4F7DC0 read the data file) keep their size but not their bytes; reads
 * return zeros. The Dreamcast BIOS shows the VMS header icon instead.
 * Commit points (when RAM changes reach the VMU): close of a written "icon.sys" (the PS2 save convention: the game
 * deletes icon.sys first and writes it last, state machines 0x4F7B10 / 0x4F8020), Flush, rmdir, any operation on
 * another directory, GetInfo, Format, and mcc_idle_commit (adapter timer). */
#ifndef VMU_CARD_H
#define VMU_CARD_H
#include "vmu_fs.h"
#include <stdint.h>

/* libmc (mcserv) result codes */
#define MC_OK 0
#define MC_CHANGED (-1)
#define MC_NOFORMAT (-2)
#define MC_FULL (-3)
#define MC_NOENTRY (-4)
#define MC_DENIED (-5)
#define MC_NOTEMPTY (-6)
#define MC_UPLIMIT (-7)
#define MC_NOCARD (-10)
#define MC_WOULDBLOCK (-1000)   /* internal: the call needs VMU I/O and io == 0 */

#define MC_NAMELEN 32
#define MC_MAXDIR 12
#define MC_MAXFILE 20
#define MC_MAXFD 3

/* Capacity mapping for GetInfo free clusters. The game compares the free-cluster count with PS2 directory sizes
 * (0x4F7960: files + (entries+1)/2 + 2 clusters): SYS = icon.sys 1 + vew.ico 61 + data (0x10 B) 1 + 2 + 2 = 67, a DAT
 * slot = 1 + 61 + data (0x5490 B) 22 + 2 + 2 = 88. The pre-save check (0x4F8D90 state 5 -> 0x4F9100) uses ONE
 * directory; the boot auto-load decision (0x50BE30) uses DAT0 + SYS = 155 when the card holds neither, SYS alone when
 * only DAT slots exist, DAT0 alone when only SYS exists. 123 of those 155 KiB are the two vew.ico 3D icons, which
 * the VMU does not store (virtual files); the real payload is 0x10 + 964 B (SYS) and 21,648 + 964 B (DAT).
 * Block budgets of one VMU copy, VMS header + icon included: MCC_SYS_BLOCKS (the game's SYS: 16 B + the template
 * icon.sys, always 2 blocks) and MCC_SLOT_BLOCKS (a DAT slot: real early saves 3 blocks, a synthesized complete save
 * with every stage record and table of the 0x546C-byte progress object filled 10 blocks, host_test test_real; an
 * incompressible 21,648 B slot would need 46). One budget DAT copy stays free for an atomic rewrite. With
 * avail = free blocks - MCC_SLOT_BLOCKS the reported count is the PS2 size of the largest SYS + n DAT combination
 * whose budget copies fit in avail:
 *   avail / MCC_SLOT_BLOCKS * MCC_PS2_SLOT_CLUSTERS + (avail % MCC_SLOT_BLOCKS >= MCC_SYS_BLOCKS ? MCC_PS2_SYS_CLUSTERS : 0)
 * (0 below MCC_SYS_BLOCKS). Both orders agree (SYS < DAT < SYS+DAT < 2 DAT ... in clusters and in blocks), so every
 * check against such a sum passes exactly when those copies fit: SYS >= 13 free blocks, DAT >= 22, SYS + DAT >= 24;
 * see mcc_free_clusters (assets/tools/vmutext words the game's "at least N KB" messages in VMU blocks with the same
 * mapping). A copy larger than its budget (data no real save reaches) is still written when it fits; when it does
 * not, the commit fails with MC_FULL and the previous copy stays (the game reports the save as failed). */
#define MCC_PS2_SLOT_CLUSTERS 88
#define MCC_PS2_SYS_CLUSTERS 67
#define MCC_SLOT_BLOCKS 11
#define MCC_SYS_BLOCKS 2
#define MCC_ISYS_LEN 964

typedef struct {
    char name[MC_NAMELEN];
    uint32_t size;
    uint16_t attr;
    uint8_t virt;
    uint8_t time[8];
    uint8_t *data;          /* size bytes (NULL when size 0 or virtual) */
} mcc_file_t;

typedef struct {
    char name[MC_NAMELEN];  /* PS2 name; "" = files in the root */
    char code[5];           /* VMU key */
    uint8_t has[2];         /* copy A/B present on the VMU (directory scan) */
    int8_t cur;             /* committed valid copy (0/1), -1 unknown or none */
    uint32_t gen;
    uint8_t exists, loaded, corrupt, dirty, used;
    uint32_t dirty_ms, lru;
    int nfile;
    mcc_file_t f[MC_MAXFILE];
} mcc_dir_t;

typedef struct {
    int used, dir, file;
    uint32_t pos, flags;
    int written;
} mcc_fd_t;

typedef struct {
    vfs_t vfs;
    int mounted, unformatted;
    mcc_dir_t d[MC_MAXDIR];
    mcc_fd_t fd[MC_MAXFD];
    char cwd[MC_NAMELEN];        /* "" = root, else top-level dir name */
    uint32_t list_pos;           /* GetDir continuation */
    uint32_t lru_clock;
    /* configuration */
    void (*now_bcd)(uint8_t bcd8[8]);          /* VMU timestamp (cent, year, month, day, hour, min, sec, dow) */
    const uint16_t *icon_pal;                  /* 16 x ARGB4444 */
    const uint8_t *icon_bmp;                   /* 32x32 4bpp */
    uint32_t mem_budget;                       /* bytes of clean loaded file data kept cached */
    /* Scratch for one call's temporary buffers (commit image + LZ tables + read-back, load image + LZ body; ~78 KiB
     * for a DAT slot): work_get (adapter) is asked for a block on the first such buffer of a call and returns it with
     * its size in *len, or NULL; the adapter takes the block back after the call (mcc_work_end). Without a block, or
     * when one does not fit, the buffer comes from malloc. */
    void *(*work_get)(uint32_t *len);
    uint8_t *work;
    uint32_t work_len, work_top, work_peak;
    uint32_t work_off[8];                      /* allocation stack: start offsets; bit 31 = freed */
    int work_n;
    /* statistics */
    uint32_t commits, loads, commit_blocks;
    int last_err;
} mcc_t;

void mcc_init(mcc_t *c, int (*bread)(void *, int, uint8_t *), int (*bwrite)(void *, int, const uint8_t *), void *ctx);
void mcc_reset(mcc_t *c);                          /* card removed/changed: drop everything (fds too) */
int mcc_free_clusters(int free_blocks);                 /* the mapping above */
void mcc_isys_template(const char *dir, uint8_t *out);   /* the MCC_ISYS_LEN-byte icon.sys the game writes into dir */
int mcc_getinfo(mcc_t *c, int io, int *type, int *free_clusters, int *formatted);
int mcc_open(mcc_t *c, int io, const char *path, uint32_t flags);   /* returns fd (>= 0) or MC_* */
int mcc_close(mcc_t *c, int io, int fd);
int mcc_flush(mcc_t *c, int io, int fd);
int mcc_seek(mcc_t *c, int fd, int32_t off, int whence);
int mcc_read(mcc_t *c, int fd, void *dst, uint32_t n);
int mcc_write(mcc_t *c, int fd, const void *src, uint32_t n);
int mcc_chdir(mcc_t *c, int io, const char *path, char *old /* >= 64 B or NULL */);
/* mode 0 = from the first entry, else continue; maxent < 0 = count only (table untouched). table: 64-byte
 * sceMcTblGetDir records {create[8], modify[8], u32 size @0x10, u16 attr @0x14, ..., name[32] @0x20}. */
int mcc_getdir(mcc_t *c, int io, const char *path, uint32_t mode, int32_t maxent, uint8_t *table);
int mcc_delete(mcc_t *c, int io, const char *path);
int mcc_rename(mcc_t *c, int io, const char *path, const char *newname);
int mcc_format(mcc_t *c, int io);
int mcc_unformat(mcc_t *c, int io);
/* Commit dirty directories whose last change is older than ms_idle (now_ms from the caller). Returns MC_OK, an
 * error, or MC_WOULDBLOCK when io == 0 and work is pending. */
int mcc_idle_commit(mcc_t *c, int io, uint32_t now_ms, uint32_t ms_idle);
int mcc_dirty(const mcc_t *c);
void mcc_set_time_ms(uint32_t ms);
void *mcc_work_end(mcc_t *c);                      /* after a call: the work_get block (to release) or NULL */                 /* adapter: current time for dirty_ms bookkeeping */
#endif
