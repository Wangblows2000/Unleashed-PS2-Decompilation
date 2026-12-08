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
#include "fold-const.h"
#include "real.h"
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
/* EE float division (docs/ABI_AUDIT.md section 8/9). The EE COP1 never produces inf/NaN: div.s with a zero divisor
 * (exponent field 0, denormals included) gives ((a ^ b) & sign) | Fmax, rsqrt.s gives (a & sign) | Fmax, an
 * overflowing quotient saturates to sign | Fmax, sqrt.s / rsqrt.s take |x| (PCSX2 pcsx2/FPU.cpp DIV_S, RSQRT_S,
 * SQRT_S; checkDivideByZero). SH-4 IEEE gives inf/NaN, which the matched decomp never guarded against (static scan:
 * 179 linked unguarded/partial decomp sites, build-abi/fdiv_sites.tsv). Before genericization every single-precision
 * a / b whose divisor is not a constant normal number becomes the inline sequence tools/mips2c.py emits for div.s
 * (dc_ee_divf), a / sqrtf(x) the rsqrt.s sequence (dc_ee_rsqrtf: zero test on x), and every other sqrtf(x) call
 * sqrtf(fabsf(x)) (sqrt.s; fabs is one instruction):
 *   (a, b, ((u(b) & 0x7F800000) == 0) ? f(((u(a) ^ u(b)) & 0x80000000) | 0x7F7FFFFF)
 *                                     : (q = a / b, (u(q) & 0x7F800000) == 0x7F800000 ? f((u(q) & 0x80000000) | 0x7F7FFFFF) : q))
 * Operands are SAVE_EXPRs evaluated ahead of the conditional (a SAVE_EXPR first reached in one arm is uninitialised
 * in the other). Constant normal divisors are left untouched (quotient overflow for |c| < 1 is not saturated there).
 * The node is rewritten in place (RDIV_EXPR -> COMPOUND_EXPR, same operand count) so shared references see it.
 * -fplugin-arg-mwret-no-eediv disables the rewrite (measurement); -fplugin-arg-mwret-eediv-stats prints counts;
 * -fplugin-arg-mwret-eediv-nosat drops the quotient saturation (with FPSCR.RM = round-to-zero, src/main.c, a finite
 * quotient never overflows to inf, so it only acts on inf/NaN operands; default keeps parity with mips2c). */
static bool ee_on = true, ee_stats = false, ee_sat = true;
static unsigned ee_ndiv, ee_nrsq, ee_nsqrt, ee_nconst;
static hash_set<tree> *ee_made;
static bool ee_sf(tree ty) { return ty && SCALAR_FLOAT_TYPE_P(ty) && TYPE_PRECISION(ty) == 32; }
static tree ee_k(unsigned v) { return build_int_cst(unsigned_type_node, v); }
static tree ee_u(tree f) { return fold_build1(VIEW_CONVERT_EXPR, unsigned_type_node, f); }
static tree ee_f(tree u, tree ft) { return fold_build1(VIEW_CONVERT_EXPR, ft, u); }
static tree ee_unlikely(tree c) {   /* __builtin_expect(c, 0) != 0, as in the mips2c prelude */
    tree l0 = build_int_cst(long_integer_type_node, 0);
    tree e = build_call_expr(builtin_decl_explicit(BUILT_IN_EXPECT), 2, fold_convert(long_integer_type_node, c), l0);
    return build2(NE_EXPR, boolean_type_node, e, l0);
}
static tree ee_fmax(tree signsrc, tree ft) {   /* f((signsrc & 0x80000000) | 0x7F7FFFFF) */
    tree u = unsigned_type_node;
    return ee_f(fold_build2(BIT_IOR_EXPR, u, fold_build2(BIT_AND_EXPR, u, signsrc, ee_k(0x80000000u)), ee_k(0x7F7FFFFFu)), ft);
}
static tree ee_sqrt_arg(tree d) {   /* sqrtf(x) builtin call -> x, else NULL */
    d = tree_strip_any_location_wrapper(d);
    if (TREE_CODE(d) != CALL_EXPR || call_expr_nargs(d) != 1) return NULL_TREE;
    tree fn = get_callee_fndecl(d);
    return fn && fndecl_built_in_p(fn, BUILT_IN_SQRTF) ? CALL_EXPR_ARG(d, 0) : NULL_TREE;
}
static bool ee_const_divisor(tree d) {   /* REAL_CST with a normal single-precision encoding */
    d = tree_strip_any_location_wrapper(d);
    while (CONVERT_EXPR_P(d) || TREE_CODE(d) == NON_LVALUE_EXPR) d = TREE_OPERAND(d, 0);
    if (TREE_CODE(d) != REAL_CST) return false;
    long w[2] = {0, 0};
    real_to_target(w, TREE_REAL_CST_PTR(d), SFmode);
    unsigned e = ((unsigned long)w[0] >> 23) & 0xFF;
    return e != 0 && e != 0xFF;
}
static void ee_rewrite_div(tree t) {
    tree ft = TREE_TYPE(t), u = unsigned_type_node;
    tree a = save_expr(TREE_OPERAND(t, 0)), b0 = TREE_OPERAND(t, 1);
    tree sx = ee_sqrt_arg(b0);
    tree x = save_expr(sx ? sx : b0);   /* the operand whose exponent decides the zero case */
    tree den = x;
    if (sx) {
        tree fn = get_callee_fndecl(tree_strip_any_location_wrapper(b0));
        den = build_call_expr(fn, 1, fold_build1(ABS_EXPR, TREE_TYPE(x), x));
        ee_made->add(den);
        ee_nrsq++;
    } else ee_ndiv++;
    tree zc = ee_unlikely(fold_build2(EQ_EXPR, boolean_type_node, fold_build2(BIT_AND_EXPR, u, ee_u(x), ee_k(0x7F800000u)), ee_k(0)));
    tree zr = ee_fmax(sx ? ee_u(a) : fold_build2(BIT_XOR_EXPR, u, ee_u(a), ee_u(x)), ft);
    tree q = build2(RDIV_EXPR, ft, a, den);
    ee_made->add(q);
    q = save_expr(q);   /* C++ cp_fold may drop it (a / b of SAVE_EXPRs counts as invariant): the pure quotient is CSE'd */
    tree oc = ee_unlikely(fold_build2(EQ_EXPR, boolean_type_node, fold_build2(BIT_AND_EXPR, u, ee_u(q), ee_k(0x7F800000u)), ee_k(0x7F800000u)));
    tree nz = ee_sat ? build3(COND_EXPR, ft, oc, ee_fmax(ee_u(q), ft), q) : q;   /* q is first evaluated in the condition */
    tree body = build2(COMPOUND_EXPR, ft, x, build3(COND_EXPR, ft, zc, zr, nz));
    TREE_SIDE_EFFECTS(body) = 1;
    TREE_SET_CODE(t, COMPOUND_EXPR);
    TREE_OPERAND(t, 0) = a; TREE_OPERAND(t, 1) = body;
    TREE_SIDE_EFFECTS(t) = 1; TREE_READONLY(t) = 0; TREE_CONSTANT(t) = 0;
}
static tree ee_walk(tree *tp, int *walk_sub, void *) {
    tree t = *tp;
    if (TYPE_P(t)) { *walk_sub = 0; return NULL_TREE; }
    if (ee_made->contains(t)) return NULL_TREE;
    if (TREE_CODE(t) == RDIV_EXPR && ee_sf(TREE_TYPE(t))) {
        if (ee_const_divisor(TREE_OPERAND(t, 1))) ee_nconst++;
        else ee_rewrite_div(t);
    } else if (TREE_CODE(t) == CALL_EXPR && ee_sqrt_arg(t) && ee_sf(TREE_TYPE(t))) {
        tree x = CALL_EXPR_ARG(t, 0);
        CALL_EXPR_ARG(t, 0) = fold_build1(ABS_EXPR, TREE_TYPE(x), x);
        ee_made->add(t); ee_nsqrt++;
    }
    return NULL_TREE;
}
static void ee_pre_genericize(void *gcc_data, void *) {
    tree fn = (tree)gcc_data;
    if (!fn || TREE_CODE(fn) != FUNCTION_DECL || !DECL_SAVED_TREE(fn)) return;
    hash_set<tree> made, seen; ee_made = &made;
    walk_tree_1(&DECL_SAVED_TREE(fn), ee_walk, NULL, &seen, NULL);   /* generic operand walk: covers the C++ statement codes (IF_STMT, FOR_STMT, ...) */
    ee_made = NULL;
}
static void ee_finish(void *, void *) {
    fprintf(stderr, "mwret-eediv: div %u rsqrt %u sqrt %u const-skipped %u\n", ee_ndiv, ee_nrsq, ee_nsqrt, ee_nconst);
}
int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    for (int i = 0; i < info->argc; i++) {
        if (!strcmp(info->argv[i].key, "no-eediv")) ee_on = false;
        else if (!strcmp(info->argv[i].key, "eediv-stats")) ee_stats = true;
        else if (!strcmp(info->argv[i].key, "eediv-nosat")) ee_sat = false;
    }
    if (ee_on) register_callback(info->base_name, PLUGIN_PRE_GENERICIZE, ee_pre_genericize, NULL);
    if (ee_on && ee_stats) register_callback(info->base_name, PLUGIN_FINISH, ee_finish, NULL);
    targetm.calls.struct_value_rtx = mw_struct_value_rtx;
    sh_pass_by_reference = targetm.calls.pass_by_reference; targetm.calls.pass_by_reference = mw_pass_by_reference;
    sh_callee_copies = targetm.calls.callee_copies; targetm.calls.callee_copies = mw_callee_copies;
    register_callback(info->base_name, PLUGIN_ALL_PASSES_START, mw_align_locals, NULL);
    register_callback(info->base_name, PLUGIN_FINISH_DECL, mw_align_decl, NULL);
    return 0;
}
