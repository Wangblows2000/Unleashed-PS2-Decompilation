#ifndef DC_TEX_H
#define DC_TEX_H
#include <kos.h>
/* Converted texture (.DT, pvrtex) in VRAM. Converted textures keep the original
 * SVR file names inside the one. containers; the payload starts with "DcTx". */
typedef struct { pvr_ptr_t vram; uint32_t pvr_type; uint16_t w, h; uint32_t size; const void *hdr_copy; } dc_tex;
int  dc_tex_is_dt(const void *data, uint32_t size);
int  dc_tex_upload(const void *data, uint32_t size, dc_tex *out);   /* 0 ok */
void dc_tex_free(dc_tex *t);
void dc_tex_poly_hdr(pvr_poly_hdr_t *hdr, const dc_tex *t, int list, int blend);
#endif
