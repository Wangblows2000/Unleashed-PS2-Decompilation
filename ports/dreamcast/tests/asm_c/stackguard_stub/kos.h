/* Minimal KOS stand-ins for the host build of src/platform/dc_stackguard.c (tests/asm_c/test_stackguard.sh). */
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#define THD_KERNEL_STACK_SIZE (64 * 1024)
typedef struct kthread { int tid; const char *label; void *stack; uint32_t stack_size; } kthread_t;
extern kthread_t *sg_stub_cur;   /* the "running thread": set by tests/asm_c/test_stackguard.c */
static inline kthread_t *thd_get_current(void) { return sg_stub_cur; }
static uint32_t sg_stub_memtop[1];
#define _arch_mem_top ((uintptr_t)sg_stub_memtop)
static inline int dbgio_printf(const char *f, ...) { va_list a; va_start(a, f); int r = vprintf(f, a); va_end(a); return r; }
static inline void arch_abort(void) { _Exit(134); }
void _Exit(int);
extern char _etext;   /* end of host .text (GNU ld) */
uintptr_t sg_host_sp(void);   /* stand-in for the SH-4 `mov r15` (tests/asm_c/test_stackguard.c) */
