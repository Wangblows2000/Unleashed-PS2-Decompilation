/* Dev-only detector for game code that depends on EE float semantics (docs/ABI_AUDIT.md "EE float semantics").
 * The EE FPU never produces inf/NaN: overflow saturates to +-Fmax, x/0 and 0/0 give +-Fmax (sign = xor), sqrt of a
 * negative is sqrt(|x|), cvt.w saturates. SH-4 IEEE gives inf/NaN instead. With the FPSCR enable bits set, every such
 * operation takes the SH-4 FPU exception (EXPEVT 0x120); the handler logs the site once (SH-4 pc, PS2 function via the
 * gamelink game_funcs table), writes the EE result and resumes after the instruction (delay slots: the branch is
 * emulated too). Unhandled cases (double precision, unknown opcode) re-execute natively with traps off for the
 * faulting thread; dc_fpu_ee_tick() re-arms them. */
#ifndef DC_FPU_EE_H
#define DC_FPU_EE_H
#include <stdint.h>

#define DC_FPU_EN_I (1u << 7)    /* inexact */
#define DC_FPU_EN_U (1u << 8)    /* underflow */
#define DC_FPU_EN_O (1u << 9)    /* overflow */
#define DC_FPU_EN_Z (1u << 10)   /* division by zero */
#define DC_FPU_EN_V (1u << 11)   /* invalid (0/0, sqrt(-x), ftrc out of range) */
#define DC_FPU_EN_DEFAULT (DC_FPU_EN_V | DC_FPU_EN_Z | DC_FPU_EN_O)

struct irq_context;
/* install the EXC_FPU handler and set `enables` (+DN) in the calling thread's FPSCR; KOS threads created afterwards
 * inherit it (thread context init copies the creator's FPSCR) */
void dc_fpu_ee_init(uint32_t enables);
void dc_fpu_ee_tick(void);       /* re-arm after a native fallback; call once per frame from the game thread */
void dc_fpu_ee_report(void);     /* per-site counts */
unsigned dc_fpu_ee_sites(void);  /* distinct sites logged */
unsigned dc_fpu_ee_traps(void);  /* exceptions taken */
/* test hook: emulate the faulting instruction of `ctx` (EE result, pc advanced). 1 = done, 0 = not handled */
int dc_fpu_ee_emulate(struct irq_context *ctx);
/* EE single-precision results on raw bits (used by the handler; exported for host-side and on-target tests) */
uint32_t dc_ee_div(uint32_t a, uint32_t b, uint32_t rm);
uint32_t dc_ee_mul(uint32_t a, uint32_t b, uint32_t rm);
uint32_t dc_ee_add(uint32_t a, uint32_t b, uint32_t rm);
uint32_t dc_ee_sqrt(uint32_t a, uint32_t rm);
uint32_t dc_ee_cvtw(uint32_t a);
#endif
