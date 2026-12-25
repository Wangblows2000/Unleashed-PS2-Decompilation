/* Runtime for IOP modules translated ahead of time by src/aica/tools/irx2c.py (MIPS-I -> C, see the tool's header).
 * IOP addresses are host (SH-4) pointers: the module image is relocated to its C array, IOP heap allocations are
 * host allocations, and the per-thread MIPS stacks are host buffers. Imports are IMP_<module>_<ordinal>(), all with
 * the same signature (a0..a3 in registers, further o32 arguments at sp + 0x10). Return value = v0, v1 in iop_v1. */
#ifndef IOP_RT_H
#define IOP_RT_H
#include <stdint.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
typedef int8_t s8; typedef int16_t s16; typedef int32_t s32; typedef int64_t s64;

#define MW(a) (*(u32 *)(uintptr_t)(a))
#define MH(a) (*(u16 *)(uintptr_t)(a))
#define MB(a) (*(u8 *)(uintptr_t)(a))
/* MIPS div/divu leave HI/LO unpredictable on a zero divisor (the IOP code guards with teq); keep them unchanged. */
#define IOP_DIV(a, b)  do { s32 n_ = (s32)(a), d_ = (s32)(b); if (d_ && !(n_ == INT32_MIN && d_ == -1)) { LO = (u32)(n_ / d_); HI = (u32)(n_ % d_); } \
                            else if (d_) { LO = (u32)n_; HI = 0; } } while (0)
#define IOP_DIVU(a, b) do { u32 n_ = (a), d_ = (b); if (d_) { LO = n_ / d_; HI = n_ % d_; } } while (0)

extern u32 iop_v1;
void iop_trap(u32 pc, u32 code);
void iop_break(u32 pc);
void iop_syscall(u32 pc);
void iop_badjump(u32 pc, u32 target);
static inline u32 iop_lwl(u32 rt, u32 a) { u32 s = (a & 3) * 8, w = MW(a & ~3u); return (rt & (0x00FFFFFFu >> s)) | (w << (24 - s)); }
static inline u32 iop_lwr(u32 rt, u32 a) { u32 s = (a & 3) * 8, w = MW(a & ~3u); return (rt & ~(0xFFFFFFFFu >> s)) | (w >> s); }
static inline void iop_swl(u32 rt, u32 a) { u32 s = (a & 3) * 8, *p = (u32 *)(uintptr_t)(a & ~3u); *p = (*p & ~(0xFFFFFFFFu >> (24 - s))) | (rt >> (24 - s)); }
static inline void iop_swr(u32 rt, u32 a) { u32 s = (a & 3) * 8, *p = (u32 *)(uintptr_t)(a & ~3u); *p = (*p & ~(0xFFFFFFFFu << s)) | (rt << s); }

#define IMP(n) u32 IMP_##n(u32 a0, u32 a1, u32 a2, u32 a3, u32 sp)
#define SARG(sp, i) MW((sp) + 0x10 + 4 * (i))     /* o32 stack argument i (5th argument = 0) */
/* kernel (iop_env.c) */
IMP(sysmem_4); IMP(sysmem_5); IMP(intrman_17); IMP(intrman_18); IMP(loadcore_6); IMP(loadcore_7);
IMP(sifcmd_14); IMP(sifcmd_17); IMP(sifcmd_19); IMP(sifcmd_22); IMP(sifcmd_24); IMP(sifcmd_25);
IMP(sifman_7); IMP(sifman_8); IMP(stdio_4); IMP(sysclib_12); IMP(sysclib_14);
IMP(thbase_4); IMP(thbase_5); IMP(thbase_6); IMP(thbase_10); IMP(thbase_20); IMP(thbase_24); IMP(thbase_26);
IMP(thbase_33); IMP(thbase_34); IMP(thbase_40);
IMP(timrman_4); IMP(timrman_6); IMP(timrman_20); IMP(timrman_22); IMP(timrman_23);
/* libsd on the AICA (aica_sd.c) */
IMP(libsd_4); IMP(libsd_5); IMP(libsd_6); IMP(libsd_7); IMP(libsd_8); IMP(libsd_9); IMP(libsd_11);
IMP(libsd_17); IMP(libsd_19); IMP(libsd_23);

/* Store log of the driver's status block, channel table and voice records (irx2c.py STATUS): iop_dm[g] != 0 = something was stored in
 * bytes [32 g, 32 g + 32) from the block's start since the group was last visited. Set after the store, by the translated
 * stores and by iop_mark() for the platform's writes into IOP memory; cleared before the group is read. */
#define IOP_DM_S 0x3080u               /* status block bytes (the first IOP_DM_S / 32 groups) */
#define IOP_DM_N 1312u
extern u8 iop_dm[];
void iop_mark(const void *p, u32 n);

/* generated module interface (PREFIX = sndfi) */
extern u8 sndfi_img[];                 /* module image from offset sndfi_lo (the leading code is translated, not stored) */
extern const u32 sndfi_size, sndfi_lo;  /* module image size; module address B = sndfi_img - sndfi_lo */
extern const u32 sndfi_dm_lo;          /* module address of the status block */
u32 sndfi_call(u32 addr, u32 a0, u32 a1, u32 a2, u32 a3, u32 sp);
void sndfi_relocate(void);
u32 sndfi_entry(void);
int sndfi_idle(u32 ask[2]);            /* after a tick: 1 = the next ones do nothing while the voices ask[core] sound */
int sndfi_skip(u32 k);                 /* k such ticks left out; 1 = the status block would have been sent */
const void *sndfi_batch0(const void *send);   /* an SFSV call without requests: its reply, or NULL (make the call) */
#endif
