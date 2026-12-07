/* GCC plugin for decomp game objects: MWCC (PS2 EE) aggregate-return and aggregate-argument ABI.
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
#include "calls.h"
#include "function.h"
/* Aggregate ARGUMENTS: MW passes an aggregate of <= 8 bytes by value in one GPR (64-bit for 8 bytes; GCC SH-4: two
 * 32-bit registers, which the translated ABI mirrors, tools/mips2c.py gcc_slots) and anything larger BY REFERENCE: a
 * pointer in the argument register, the callee copies (verified: SLUS 0x00224410 reads a 12-byte vector through a3
 * and copies it to its own frame; no call site in the main text loads a 16-byte argument with lq). sh-elf-gcc copies
 * large aggregates onto the stack instead, so decomp code passing a Vec3 by value to a translated or differently
 * declared function read the vector's x component as a pointer. Here: > 8 bytes -> invisible reference, callee
 * copies (a translated MW caller passes a pointer to its ORIGINAL object). */
int plugin_is_GPL_compatible;
static rtx mw_struct_value_rtx(tree, int) { return NULL_RTX; }
static bool (*sh_pass_by_reference)(cumulative_args_t, const function_arg_info &);
static bool (*sh_callee_copies)(cumulative_args_t, const function_arg_info &);
static bool mw_large_aggregate(const function_arg_info &arg) {
    if (!arg.type || !AGGREGATE_TYPE_P(arg.type)) return false;
    HOST_WIDE_INT n = int_size_in_bytes(arg.type);
    return n < 0 || n > 8;
}
static bool mw_pass_by_reference(cumulative_args_t ca, const function_arg_info &arg) {
    return mw_large_aggregate(arg) || (sh_pass_by_reference && sh_pass_by_reference(ca, arg));
}
static bool mw_callee_copies(cumulative_args_t ca, const function_arg_info &arg) {
    return mw_large_aggregate(arg) || (sh_callee_copies && sh_callee_copies(ca, arg));
}
/* Data alignment: the EE ABI keeps sp 16-aligned and MW places EVERY aggregate local on a 16-byte boundary (probed
 * with mwccps2: 8-, 12-, 20- and 64-byte locals all at 16-aligned offsets; int scalars 4-aligned). Original quadword
 * code (lq/sq/lqc2/sqc2, translated with the EE address masking `ea & ~15`) relies on it: SLUS 0x001FA230 passes a
 * 64-byte matrix local to 0x00520CF0, which writes it with sqc2; GCC SH-4 put it at sp+4, the masked stores landed
 * 4 bytes low over the saved `this`. Aggregate locals (incl. compiler temporaries) and static definitions of >= 8
 * bytes get 16-byte alignment (GCC realigns the frame area dynamically). */
static void mw_align(tree var) {
    if (!var || TREE_CODE(var) != VAR_DECL || DECL_EXTERNAL(var)) return;
    tree t = TREE_TYPE(var);
    if (!t || !AGGREGATE_TYPE_P(t)) return;
    HOST_WIDE_INT n = int_size_in_bytes(t);
    if (n < 8 || DECL_ALIGN(var) >= 128) return;
    SET_DECL_ALIGN(var, 128); DECL_USER_ALIGN(var) = 1;
}
static void mw_align_locals(void *, void *) {   /* PLUGIN_ALL_PASSES_START: per function, before stack slots exist */
    if (!cfun) return;
    unsigned ix; tree var;
    FOR_EACH_LOCAL_DECL(cfun, ix, var) mw_align(var);
}
static void mw_align_decl(void *gcc_data, void *) {   /* PLUGIN_FINISH_DECL: file-scope / static definitions */
    tree d = (tree)gcc_data;
    if (d && TREE_CODE(d) == VAR_DECL && TREE_STATIC(d)) mw_align(d);
}
int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    targetm.calls.struct_value_rtx = mw_struct_value_rtx;
    sh_pass_by_reference = targetm.calls.pass_by_reference; targetm.calls.pass_by_reference = mw_pass_by_reference;
    sh_callee_copies = targetm.calls.callee_copies; targetm.calls.callee_copies = mw_callee_copies;
    register_callback(info->base_name, PLUGIN_ALL_PASSES_START, mw_align_locals, NULL);
    register_callback(info->base_name, PLUGIN_FINISH_DECL, mw_align_decl, NULL);
    return 0;
}
