/* Dreamcast replacement for the CRI ADXF file-system API used by the game.
 * CRI middleware is excluded from the decompilation (library code), so the
 * port re-implements the subset the game calls, keeping the CRI contract:
 * sector (2048-byte) units, partition ids, AFS file ids, status codes.
 * Address mapping (SLUS_218.46, STRONG HYPOTHESIS from call sites and CRI
 * error strings; uppercase wrapper sits 0x38 before the lowercase impl):
 *   0x006A03A8 ADXF_LoadPartitionNw   0x006A0D90 ADXF_GetPtStat
 *   0x006A15C8 ADXF_Open              0x006A1BF0 ADXF_OpenAfs
 *   0x006A1D38 ADXF_Close             0x006A2370 ADXF_ReadNw
 *   0x006A29F8 ADXF_GetFsizeSct       0x006A2D00 ADXF_GetStat */
#ifndef CRI_ADXF_DC_H
#define CRI_ADXF_DC_H
#include <stdint.h>

#define ADXF_SCT_SIZE      2048
#define ADXF_STAT_STOP     1
#define ADXF_STAT_READING  2
#define ADXF_STAT_READEND  3
#define ADXF_STAT_ERROR    4
#define ADXF_SEEK_SET      0
#define ADXF_SEEK_CUR      1
#define ADXF_SEEK_END      2
#define ADXF_PART_MAX      4
#define ADXF_FILE_MAX      8       /* 236 bytes each; peak 3 open at once in every logged run of c24 and c25 */

typedef struct ADXF_OBJ *ADXF;

/* Directory prefix prepended to partition and file names (game passes
 * "\\PS2ROOT\\" through its own path setup; on DC this is e.g. "/cd"). */
void    ADXF_DcSetRoot(const char *root);

int32_t ADXF_LoadPartitionNw(int32_t ptid, const char *fname, void *dir, void *ptinfo);
int32_t ADXF_GetPtStat(int32_t ptid);
int32_t ADXF_GetPtNumFiles(int32_t ptid);
ADXF    ADXF_Open(const char *fname, void *atr);
ADXF    ADXF_OpenAfs(int32_t ptid, int32_t flid);
void    ADXF_Close(ADXF adxf);
int32_t ADXF_ReadNw(ADXF adxf, int32_t nsct, void *buf);
int32_t ADXF_Stop(ADXF adxf);
int32_t ADXF_GetStat(ADXF adxf);
int32_t ADXF_Seek(ADXF adxf, int32_t pos, int32_t type);
int32_t ADXF_Tell(ADXF adxf);
int32_t ADXF_GetFsizeSct(ADXF adxf);
int32_t ADXF_GetFsizeByte(ADXF adxf);
int32_t ADXF_GetNumReadSct(ADXF adxf);
int32_t ADXF_DcIsOpenDone(ADXF adxf);   /* 0x6A16B8 */

/* Dreamcast helpers (not CRI API). ADXF_ReadNw is asynchronous (CRI contract): poll ADXF_GetStat until
 * ADXF_STAT_READEND before using the data. Platform code that needs the data at once uses ADXF_DcReadSync
 * (= ReadNw + wait; returns sectors read, or <= 0 on error). */
int32_t ADXF_DcReadSync(ADXF adxf, int32_t nsct, void *buf);
int32_t ADXF_DcReadTry(ADXF adxf, int32_t nsct, void *buf, int k);   /* music: one try (k = 0, 1, ..), a failure stops nothing */
ADXF    ADXF_DcOpenAfsSoft(int32_t ptid, int32_t flid);
typedef struct {
    uint32_t opens, reads, read_sct, jobs, errors, open_waits, boosts, pf_hits, ra_issued, ra_hits;
    uint64_t job_us, job_max_us, inflate_us, blocked_us, zin_bytes, zout_bytes, zwait_us;
} ADXF_DcStats;
extern int adxf_dc_yield_bytes, adxf_dc_prefetch, adxf_dc_readahead;   /* test hooks (defaults 0, 1, 1) */
/* Read-ahead successor table: npairs pairs {closed flid, next flid} (-1 = after the first partition load); the
 * array must stay valid. Default: the measured boot order. NULL disables. */
void    ADXF_DcSetReadAhead(const int32_t *pairs, int npairs);
extern ADXF_DcStats adxf_stats;
void ADXF_DcStatsPrint(const char *tag);

/* Platform callers (main.c, showcase.c, dc_adx.c) were written for the old synchronous ReadNw and use the data
 * at once: their calls map to ADXF_DcReadSync. Game code reaches the real asynchronous ADXF_ReadNw through
 * sdk_map (0x006A2370), never through this header. Define ADXF_DC_ASYNC_API before the include to call the
 * CRI-semantics ReadNw directly (cri_adxf_dc.c, tests/gdrom). */
#ifndef ADXF_DC_ASYNC_API
#define ADXF_ReadNw ADXF_DcReadSync
#endif
#endif
