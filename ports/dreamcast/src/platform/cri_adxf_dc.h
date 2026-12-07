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
#define ADXF_FILE_MAX      16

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
#endif
