/* Helpers used only by generated VU1 code (vu1_gen_*.c). */
#ifndef DC_VU1_RT_H
#define DC_VU1_RT_H
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "dc_vu1.h"
#ifdef DC_VU_SH4
#include <dc/matrix.h>
#endif

#ifndef VU_TR
#define VU_TR(i) ((void)0)
#endif
#define DC_VU_ALIGN __attribute__((aligned(32)))
#define VU_MAXF_BITS 0x7F7FFFFFu

static inline uint32_t vu_f2u(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static inline float vu_u2f(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

/* PS2 VU division: x/0 -> +-MAX (no inf/NaN); result clamped to +-MAX. */
static inline float vu_div(float a, float b) {
    if (fabsf(b) < 1.17549435e-38f) return vu_u2f(((vu_f2u(a) ^ vu_f2u(b)) & 0x80000000u) | VU_MAXF_BITS);
    float r = a / b;
    if (r > 3.40282347e+38f) return 3.40282347e+38f;
    if (r < -3.40282347e+38f) return -3.40282347e+38f;
    return r;
}
static inline float vu_atan2d(float y, float x) { return x == 0.0f ? (y >= 0 ? 1.57079633f : -1.57079633f) : atanf(y / x); }

/* FTOI: truncate toward zero, saturate to int32; result bits stored in a vf lane. */
static inline float vu_ftoi(float x, float sc) {
    float y = x * sc; int32_t i;
    if (y >= 2147483648.0f) i = 0x7FFFFFFF; else if (y <= -2147483648.0f) i = (int32_t)0x80000000; else i = (int32_t)y;
    return vu_u2f((uint32_t)i);
}

/* MAC flag (VU manual / PCSX2 VU_MAC_UPDATE layout): Z bits 0-3, S 4-7, U 8-11, O 12-15; lane x = highest bit of each
 * nibble (Zx = bit 3, Sx = bit 7).  U is not reproduced (SH-4 DN flush); O only for inf results (RZ yields MAXF). */
static inline uint32_t vu_mac1(float f, int c) {
    uint32_t u = vu_f2u(f), e = (u >> 23) & 255, b = 3u - (uint32_t)c, m = (u >> 31) << (4 + b);
    if (e == 0) m |= 1u << b;
    else if (e == 255) m |= 1u << (12 + b);
    return m;
}
static inline uint32_t vu_mac4(float x, float y, float z, float w, unsigned mask) {
    uint32_t m = 0;
    if (mask & 8) m |= vu_mac1(x, 0);
    if (mask & 4) m |= vu_mac1(y, 1);
    if (mask & 2) m |= vu_mac1(z, 2);
    if (mask & 1) m |= vu_mac1(w, 3);
    return m;
}

/* o = M0*v.x + M1*v.y + M2*v.z + M3*v.w, m = {M0[4],M1[4],M2[4],M3[4]} (VU MULAx/MADDAy/MADDAz/MADDw chain). */
static inline void dc_ftrv(const float *m, const float *v, float *o) {
#ifdef DC_VU_SH4
    mat_load((const matrix_t *)m);
    register float x __asm__("fr0") = v[0];
    register float y __asm__("fr1") = v[1];
    register float z __asm__("fr2") = v[2];
    register float w __asm__("fr3") = v[3];
    __asm__ __volatile__("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w));
    o[0] = x; o[1] = y; o[2] = z; o[3] = w;
#else
    float r[4];
    for (int i = 0; i < 4; i++) r[i] = ((m[i] * v[0] + m[4 + i] * v[1]) + m[8 + i] * v[2]) + m[12 + i] * v[3];
    o[0] = r[0]; o[1] = r[1]; o[2] = r[2]; o[3] = r[3];
#endif
}

/* XMTRX kept across FTRV sites (vu1c --ftrv-cache): dc_xm_load once while the matrix registers are unchanged,
 * dc_xm_ftrv per vector.  The generated code tracks which registers are loaded (xmk_, reset on any write to a matrix
 * register, after XGKICK and at function entry).  Host builds model XMTRX in dc_xm_host (dc_vu1.c). */
#ifdef DC_VU_SH4
static inline void dc_xm_load(const float *m) { mat_load((const matrix_t *)m); }
static inline void dc_xm_ftrv(const float *v, float *o) {
    register float x __asm__("fr0") = v[0];
    register float y __asm__("fr1") = v[1];
    register float z __asm__("fr2") = v[2];
    register float w __asm__("fr3") = v[3];
    __asm__ __volatile__("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w));
    o[0] = x; o[1] = y; o[2] = z; o[3] = w;
}
#else
extern float dc_xm_host[16];
static inline void dc_xm_load(const float *m) { memcpy(dc_xm_host, m, sizeof dc_xm_host); }
static inline void dc_xm_ftrv(const float *v, float *o) { dc_ftrv(dc_xm_host, v, o); }
#endif

/* Pending-Q model (chunks that read Q while a divide is in flight). */
#define QUPD()   do { if (cyc >= qt) { q = qp; qt = 0x7FFFFFFF; } } while (0)
#define QISSUE() do { if (qt != 0x7FFFFFFF) { if (cyc < qt) cyc = qt; q = qp; qt = 0x7FFFFFFF; } } while (0)
#define QWAIT()  QISSUE()
#endif
