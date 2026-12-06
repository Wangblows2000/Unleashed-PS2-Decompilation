/* Runtime support for code translated from MIPS by tools/mips2c.py. */
#include <stdio.h>
#include <stdint.h>
#include <arch/arch.h>
void mips_bad_jump(const char *fn, uint32_t target) {
    printf("GAME: bad computed jump in %s to %08x\n", fn, (unsigned)target);
    arch_exit();
}

/* Metrowerks runtime: register a constructed static object for destruction at exit.
 * MW layout of the caller-provided node: { next, destructor, object }. Returns object. The game never
 * exits normally, so destruction order is only recorded (same as the PS2 build, where exit is not reached). */
typedef struct mw_dtor_node { struct mw_dtor_node *next; void *dtor; void *obj; } mw_dtor_node;
static mw_dtor_node *mw_global_dtors;
void *__register_global_object(void *obj, void *dtor, mw_dtor_node *node) {
    node->next = mw_global_dtors; node->dtor = dtor; node->obj = obj;
    mw_global_dtors = node;
    return obj;
}

/* Privileged / PS2-kernel instruction reached in translated code (syscall, mfc0, ...): the caller needs a
 * platform replacement. Reported with the function name so it can be implemented. */
void mips_trap_insn(const char *insn, const char *fn) {
    printf("GAME: PS2 instruction '%s' in %s needs platform replacement\n", insn, fn);
    arch_exit();
}
