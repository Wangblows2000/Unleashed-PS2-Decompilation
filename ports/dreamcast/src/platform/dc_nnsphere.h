/* The bounding spheres of the loaded models, resident (dc_nnsphere.c), so that a model outside the view does not read its file. */
#ifndef DC_NNSPHERE_H
#define DC_NNSPHERE_H
#include <stdint.h>

/* The game's main thread only: a bind moves the entries of a set. Look up only objects that a bind gave (a model's +4), no copies of one. */
#define NS_SETS 64u
#define NS_WAYS 8u
#define NS_MOVED 0x40u   /* the root node moves the object: its transform is in dc_ns_root() or in the file */
#define NS_EMPTY 0x80u   /* no sub-objects */

/* key: object address << 7 | flags; address: a multiple of 4 under 32 MB, so it leaves the low 9 bits. Bits 0-5: some sub-object has type
 * bit p (0-2) and type bit 8 + q (0-1) together: bit 3 q + p. */
extern uint32_t dc_ns_key[NS_SETS][NS_WAYS];
extern float dc_ns_sph[NS_SETS][NS_WAYS][4];   /* centre, radius */

static inline uint32_t ns_set(uint32_t obj) { return (obj * 2654435761u) >> 26; }

/* the object's sphere (centre, radius; as at object + 0) and its flags, or 0: read the file */
static inline const float *dc_ns_find(uint32_t obj, uint32_t *flags) {
    const uint32_t s = ns_set(obj), k = obj << 7;
    if (obj - 4u >= 0x01FFFFFCu || (obj & 3u)) return 0;
    for (uint32_t w = 0; w < NS_WAYS; w++)
        if ((dc_ns_key[s][w] ^ k) < 0x200u) { *flags = dc_ns_key[s][w]; return dc_ns_sph[s][w]; }
    return 0;
}
/* the first 0x70 bytes of the object's root node (flags, +0xC translate, +0x18 rotate, +0x30 matrix), or 0 */
uint32_t dc_ns_root(uint32_t obj);
#if defined(__sh__) && !defined(DC_NOSTATS)
void dc_ns_check(uint32_t obj, const float *sph);   /* stats builds: sph (0: not resident) against the file, where its page is in memory anyway */
#else
#define dc_ns_check(obj, sph) ((void)0)
#endif
#endif
