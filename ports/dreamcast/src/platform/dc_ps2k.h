/* Shared declarations for the PS2 EE kernel service modules (dc_ps2kernel.c dispatcher; dc_ps2k_intc.c,
 * dc_ps2k_thread.c, dc_ps2k_sys.c implement groups of the EE syscall table). */
#ifndef DC_PS2K_H
#define DC_PS2K_H
#include <stdint.h>
void *mips_resolve(uint32_t addr);
typedef uint32_t (*mips_fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                            float, float, float, float, float, float, float, float);
/* Calls into translated game code from platform threads (interrupt handlers, thread entry). The caller-sp
 * global used for EE stack arguments (dc_mips_argsp) is preserved: a handler may pre-empt a translated call
 * between its argsp store and the callee's copy. */
extern volatile uint32_t dc_mips_argsp;
#define MIPS_CALL_(f, a, b, c, d) ({ uint32_t sv_ = dc_mips_argsp; \
    uint32_t r_ = ((mips_fn)(f))((a), (b), (c), (d), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); dc_mips_argsp = sv_; r_; })
#define CALL1(f, a)          MIPS_CALL_(f, a, 0, 0, 0)
#define CALL2(f, a, b)       MIPS_CALL_(f, a, b, 0, 0)
#define CALL3(f, a, b, c)    MIPS_CALL_(f, a, b, c, 0)
#define CALL4(f, a, b, c, d) MIPS_CALL_(f, a, b, c, d)
/* Group handler: n = |syscall number|, num = raw number (negative = interrupt-context "i" variant),
 * a[0..5] = a0..a3, t0, t1. Returns 1 and sets *ret if the group implements n, else 0. */
typedef int dc_ps2k_group(int n, int32_t num, const uint32_t *a, uint32_t *ret);
dc_ps2k_group dc_ps2k_intc, dc_ps2k_thread, dc_ps2k_sys;
void dc_ps2k_fatal(const char *what, int num);   /* prints trace + message, halts */
uint32_t dc_vblank_count(void);
/* Run translated fn(arg) on the interrupt dispatcher thread (interrupt context for the game), e.g. a SIF RPC end
 * function whose call completed on a platform worker thread. Safe from any thread; FIFO order. */
void dc_ps2k_post_call(uint32_t mips_fn, uint32_t arg);
/* EE scheduling (dc_ps2k_thread.c, docs/ABI_AUDIT.md section 31): a deferred preemption is applied by the token
 * holder at a poll point (EE syscall return, EI); dc_ee_run_k / dc_ee_run_di = holder's kthread and EIE = 0 flag. */
extern volatile int dc_ps2k_pending;
struct kthread;
extern struct kthread *volatile dc_ee_run_k;
extern volatile int dc_ee_run_di;
void dc_ps2k_thread_poll(void);
/* Asynchronous preemption of the holder in game code (docs/ABI_AUDIT.md section 34): check from IRQ / foreign context
 * (vblank IRQ, INTC dispatcher); run by the redirected holder itself. */
void dc_ps2k_async_check(void);
void dc_ps2k_async_run(int me);
/* Pure platform I/O of an EE thread (docs/ABI_AUDIT.md section 36): the token goes to the other EE threads meanwhile, as
 * an EE thread sleeps in the kernel during an IOP request. Returns a cookie for io_end (0: nothing was released). Weak
 * references from modules that also link into host tests. */
int dc_ps2k_io_begin(void);
void dc_ps2k_io_end(int me);
#endif
