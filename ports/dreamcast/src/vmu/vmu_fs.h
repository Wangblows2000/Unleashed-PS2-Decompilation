/* Crash-safe VMU filesystem layer (portable C, host-testable through a block-device callback pair).
 *
 * Standard VMU layout (Sega VMS spec, matches KOS vmufs): 512-byte blocks; root block 255 (16 x 0x55 format magic,
 * fat_loc/fat_size/dir_loc/dir_size/user block count at 0x46..0x50); FAT = 256 x u16 (0xFFFC free, 0xFFFA end of
 * chain); directory = dir_size blocks from dir_loc DOWNWARD, 16 x 32-byte entries per block
 * {u8 type 0x33/0xCC, u8 copy, u16 first block, char name[12], u8 BCD time[8], u16 size blocks, u16 header block, 4 pad}.
 *
 * The root/FAT/directory are cached after vfs_mount. Every update is ordered so that an interruption at ANY block
 * write (including a partially written block, at 128-byte write-phase granularity) never damages an existing file:
 *   create:  data blocks (into blocks the on-card FAT marks free) -> FAT block -> the ONE directory block holding the
 *            new entry. Before the directory write the file does not exist; leaked blocks are reclaimed later.
 *   delete:  directory block (entry cleared) -> FAT block (chain freed). Interruption = leaked blocks only.
 * Leaked blocks (allocated in the FAT, unreachable from any directory entry) are freed by the next create, in the
 * same FAT write. Files are never rewritten in place; replacing a file = create the new copy, verify it, delete the
 * old one (done one layer up, vmu_card.c). */
#ifndef VMU_FS_H
#define VMU_FS_H
#include <stdint.h>

#define VFS_BLK 512
#define VFS_MAXDIRBLK 16
#define VFS_ENT_PER_BLK 16

enum { VFS_OK = 0, VFS_EIO = -1, VFS_ENOFMT = -2, VFS_EFULL = -3, VFS_ENOENT = -4, VFS_EEXIST = -5, VFS_ECORRUPT = -6,
       VFS_EDIRFULL = -7 };

typedef struct {
    int (*bread)(void *ctx, int blk, uint8_t *buf);          /* 0 = ok */
    int (*bwrite)(void *ctx, int blk, const uint8_t *buf);   /* 0 = ok */
    void *ctx;
    /* cache (valid while mounted) */
    int mounted;
    uint8_t root[VFS_BLK];
    uint16_t fat[256];
    uint8_t dir[VFS_MAXDIRBLK * VFS_BLK];
    int fat_loc, dir_loc, dir_blocks, user_blocks;
    /* statistics (cumulative) */
    uint32_t nreads, nwrites;
} vfs_t;

typedef struct {
    char name[13];        /* NUL-terminated (on-card: 12 bytes, space/NUL padded) */
    uint8_t type;         /* 0x33 data, 0xCC game */
    uint16_t first, blocks, hdroff;
    int index;            /* directory slot */
} vfs_ent_t;

int vfs_mount(vfs_t *v);                       /* VFS_OK, VFS_ENOFMT (root magic/geometry invalid), VFS_EIO */
void vfs_unmount(vfs_t *v);
int vfs_free_blocks(const vfs_t *v);           /* free user blocks (leaked blocks counted as free) */
int vfs_list(const vfs_t *v, vfs_ent_t *out, int max);   /* all non-empty entries; returns count */
int vfs_find(const vfs_t *v, const char *name, vfs_ent_t *e);   /* VFS_OK or VFS_ENOENT */
/* Read a whole file (blocks*512 bytes) into out (cap bytes). Chain is validated (range, cycles, length). */
int vfs_read(vfs_t *v, const vfs_ent_t *e, uint8_t *out, int cap);
/* Create a NEW data file (name must not exist) of nblocks blocks; hdroff = 0 (data file header at block 0).
 * time8 = BCD timestamp or NULL. */
int vfs_create(vfs_t *v, const char *name, const uint8_t *data, int nblocks, const uint8_t *time8);
int vfs_delete(vfs_t *v, const char *name);
/* Write a fresh standard filesystem (200 user blocks). Destroys everything on the card. */
int vfs_format(vfs_t *v, const uint8_t *time8);
/* Number of leaked blocks (allocated, unreachable). */
int vfs_leaked(const vfs_t *v);
#endif
