#ifndef DC_DISC_H
#define DC_DISC_H
/* Raw GD-ROM access to the high-density data track (ISO9660 with absolute
 * extents). KOS /cd only mounts the low-density track of a GD-ROM. */
#include <stdint.h>
typedef struct { uint32_t lba; uint32_t size; } dc_disc_file;
int dc_disc_init(void);                                       /* 0 ok */
int dc_disc_open(const char *path, dc_disc_file *out);        /* '/' or '\\' separators, case-insensitive */
int dc_disc_read(const dc_disc_file *f, uint32_t sct, uint32_t nsct, void *buf); /* sectors rel. to file */
#endif
