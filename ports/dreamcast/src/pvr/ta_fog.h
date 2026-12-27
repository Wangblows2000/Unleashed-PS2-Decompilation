/* The PVR's fog table from a fog line of the VU programs (host test: tests/pvr/ta_fog_host.c).
 * The fog of a vertex is one line in 1 / w, clamped: alpha = floor(128 + (fa + fb / w) / 2^24) in 0..255 (dc_strip.c rows; 0 = none).  The table's coefficient is a
 * piecewise line in FOG_DENSITY / w, by pixel: the vertices need no fog word (4 bytes each in the vertex buffer), and between them it is the line itself, as the GS's fog, which
 * is linear on the screen, where the PVR's vertex fog runs over a triangle by perspective.
 * FOG_DENSITY / w is clamped to 1 .. 256; entry i of 128 covers (1 + i % 16 / 16) 2^(i / 16) to the next one's: bits 15-8 the coefficient at its far end, 7-0 at the near one (KOS
 * pvr_fog.c, Flycast fog_mode2).  Scale: 256 is where the line reaches 0, or up to 1 / 128 behind it (8 bits of mantissa).  So nothing is lost at the near end, and
 * farther than FOG_DENSITY = 1 / w the line has less than 1 / 256 of its height left.  A line over 255 at 1 / w = 0 bends inside an entry: (B - 255) / 64 at most, so 4 for TA_FOG_TOP. */
#ifndef TA_FOG_H
#define TA_FOG_H
#include <stdint.h>
#define TA_FOG_TOP 511.0f
#define TA_FOG_H0(fa) ((fa) * (1.0f / 16777216.0f) + 128.0f)     /* the line at 1 / w = 0 */
#define TA_FOG_OK(fa, fb) (((fb) < 0.0f) & (TA_FOG_H0(fa) >= 1.0f) & (TA_FOG_H0(fa) <= TA_FOG_TOP) & ((fb) < -1.0f) & ((fb) > -1.0e30f))
/* t[128]: the table's words; returns FOG_DENSITY's */
static inline uint32_t ta_fog_make(uint16_t *const t, const float fa, const float fb) {
    const float h = TA_FOG_H0(fa), s = fb * (1.0f / 16777216.0f);
    union { float f; uint32_t u; } d;
    d.f = -256.0f * s / h;                                       /* 256 w of the line's zero */
    const uint32_t m = d.u >> 16 & 0x7F, e = (d.u >> 23) - 127;  /* (rounded down: the zero lies inside) */
    d.u &= 0xFFFF0000u;
    const float k = s / d.f;
    uint32_t a = 0;
    for (int i = 0; i <= 128; i++) {
        const float x = (float)((16 + (i & 15)) << (i >> 4)) * (1.0f / 16.0f), y = h + k * x;
        const uint32_t b = y >= 255.0f ? 255 : y > 0.0f ? (uint32_t)(int32_t)y : 0;
        if (i) t[i - 1] = (uint16_t)(a << 8 | b);
        a = b;
    }
    return (0x80u | m) << 8 | (e & 255);
}
#endif
