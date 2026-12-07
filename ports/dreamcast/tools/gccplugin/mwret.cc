/* GCC plugin for decomp game objects: MWCC (PS2 EE) aggregate-return ABI.
 * MW returns EVERY aggregate through a hidden result pointer passed as the FIRST argument (a0), ahead of `this`
 * (verified: SLUS 0x00225E10 UnkList::erase stores the result through a0, this = a1). sh-elf-gcc instead returns
 * aggregates <= 8 bytes in r0:r1 and passes the result address in r2. Translated (mips2c) code and decomp callers
 * that spell the result as an explicit out pointer use the MW convention, so struct-returning decomp functions
 * must too. With -fpcc-struct-return (all aggregates in memory) and struct_value_rtx = NULL (GCC then passes the
 * address as an invisible first argument, in r4), GCC matches MW. Applied only to decomp objects (tools/gamelink.py). */
#include "gcc-plugin.h"
#include "plugin-version.h"
#include "tree.h"
#include "target.h"
#include "rtl.h"
int plugin_is_GPL_compatible;
static rtx mw_struct_value_rtx(tree, int) { return NULL_RTX; }
int plugin_init(struct plugin_name_args *, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    targetm.calls.struct_value_rtx = mw_struct_value_rtx;
    return 0;
}
