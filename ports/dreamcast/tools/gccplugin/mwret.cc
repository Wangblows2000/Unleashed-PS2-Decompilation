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
#include "tree-pass.h"
#include "context.h"
#include "basic-block.h"
#include "tree-ssa-alias.h"
#include "internal-fn.h"
#include "gimple-expr.h"
#include "gimple.h"
#include "gimple-iterator.h"
#include "gimple-ssa.h"
#include "stringpool.h"
#include <string>
#include <map>
#include <vector>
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
/* Incoming stack arguments (docs/ABI_AUDIT.md section 15). SH-4 GCC passes int arguments 5+, float arguments 9+ and
 * 64-bit pairs / small aggregates that no longer fit in registers in the CALLER's outgoing area at the callee's entry
 * sp. The callee owns those words: GCC keeps a stack parameter's pseudo in its slot (REG_EQUIV) and out-of-SSA may
 * coalesce other variables with it, an assigned or address-taken parameter lives there, so the callee STORES into
 * the caller's area. A caller that declares fewer arguments (per-file decomp declarations, translated MIPS callers,
 * vtable / function-pointer calls) reserves less or none: the store lands in the caller's frame (MAutoSave cold boot,
 * pc = 0x10: func_004FDCE0 wrote its t0 slot = FC550's saved PR; tools/mips2c.py makes translated stack parameters
 * volatile). Decomp definitions: before SSA, every stack-passed parameter (by value; by-reference ones hold a
 * pointer the callee only reads) is replaced in the whole body by a local, `local = parm` is inserted on the entry
 * edge and the parameter becomes a volatile memory object: read once, never a pseudo, never coalesced, never written.
 * Stack-ness follows the target hooks exactly (tools/audit/stackarg.cc validates the same emulation against
 * crtl->args.size). -fplugin-arg-mwret-no-stackarg disables it (measurement); -fplugin-arg-mwret-stackarg-stats lists
 * the rewritten parameters on stderr. */
#include "tree-pass.h"
#include "context.h"
#include "basic-block.h"
#include "tree-ssa-alias.h"
#include "internal-fn.h"
#include "gimple-expr.h"
#include "gimple.h"
#include "gimple-iterator.h"
#include "gimple-walk.h"
#include "cfg.h"
#include "explow.h"
#include "tm_p.h"
#include "tree-cfg.h"
#include "tree-into-ssa.h"
#include "ssa.h"
#include "stor-layout.h"   /* value-range, SSA names, PHIs, immediate uses (mwret-uninit) */
#include "memmodel.h"
#include "emit-rtl.h"   /* crtl */
#include <vector>
static bool sa_on = true, sa_stats = false;
static void sa_stack_params(tree fn, std::vector<tree> &outp) {
    tree fty = TREE_TYPE(fn);
    CUMULATIVE_ARGS cum;
    memset(&cum, 0, sizeof cum);
    INIT_CUMULATIVE_ARGS(cum, fty, NULL_RTX, fn, -1);
    cumulative_args_t cv = pack_cumulative_args(&cum);
    std::vector<std::pair<tree, tree> > args;   /* (passed type, parm or NULL for the hidden result pointer) */
    if (aggregate_value_p(DECL_RESULT(fn), fn) && !targetm.calls.struct_value_rtx(fty, 1)) args.push_back({ptr_type_node, NULL_TREE});
    for (tree a = DECL_ARGUMENTS(fn); a; a = DECL_CHAIN(a)) args.push_back({DECL_ARG_TYPE(a), a});
    for (auto &x : args) {
        if (!x.first || x.first == error_mark_node) return;
        function_arg_info a(x.first, true);
        bool byref = apply_pass_by_reference_rules(&cum, a);
        int uns = TYPE_UNSIGNED(a.type);
        a.mode = promote_function_mode(a.type, a.mode, &uns, fty, 0);
        rtx r = targetm.calls.function_arg(cv, a);
        int partial = targetm.calls.arg_partial_bytes(cv, a);
        if ((!r || partial) && x.second && !byref && !DECL_BY_REFERENCE(x.second) && !DECL_HAS_VALUE_EXPR_P(x.second)
            && !TREE_THIS_VOLATILE(x.second) && COMPLETE_TYPE_P(TREE_TYPE(x.second))
            && TREE_CODE(TYPE_SIZE_UNIT(TREE_TYPE(x.second))) == INTEGER_CST)
            outp.push_back(x.second);
        targetm.calls.function_arg_advance(cv, a);
    }
}
static tree sa_subst(tree *tp, int *walk_sub, void *data) {
    walk_stmt_info *wi = (walk_stmt_info *)data;
    if (TYPE_P(*tp)) { *walk_sub = 0; return NULL_TREE; }
    if (TREE_CODE(*tp) == PARM_DECL) {
        hash_map<tree, tree> *m = (hash_map<tree, tree> *)wi->info;
        if (tree *r = m->get(*tp)) { *tp = *r; wi->changed = true; }
        *walk_sub = 0;
    }
    return NULL_TREE;
}
namespace {
const pass_data sa_data = {GIMPLE_PASS, "mw_stackarg", OPTGROUP_NONE, TV_NONE, PROP_cfg, 0, 0, 0, 0};
struct sa_pass : gimple_opt_pass {
    sa_pass(gcc::context *c) : gimple_opt_pass(sa_data, c) {}
    unsigned int execute(function *f) final override {
        tree fn = current_function_decl;
        if (!fn || !f->cfg || !DECL_ARGUMENTS(fn)) return 0;
        std::vector<tree> sp;
        sa_stack_params(fn, sp);
        if (sp.empty()) return 0;
        hash_map<tree, tree> m;
        gimple_seq init = NULL;
        for (tree p : sp) {
            tree l = build_decl(DECL_SOURCE_LOCATION(p), VAR_DECL, DECL_NAME(p), TREE_TYPE(p));
            DECL_CONTEXT(l) = fn; TREE_USED(l) = 1; DECL_ARTIFICIAL(l) = DECL_ARTIFICIAL(p); DECL_IGNORED_P(l) = DECL_IGNORED_P(p);
            TREE_ADDRESSABLE(l) = TREE_ADDRESSABLE(p); DECL_NOT_GIMPLE_REG_P(l) = DECL_NOT_GIMPLE_REG_P(p);
            TREE_READONLY(l) = 0; DECL_SEEN_IN_BIND_EXPR_P(l) = 1;
            add_local_decl(f, l);
            m.put(p, l);
            gimple_seq_add_stmt(&init, gimple_build_assign(l, p));
            if (sa_stats) fprintf(stderr, "mwret-stackarg: %s %s\n", IDENTIFIER_POINTER(DECL_ASSEMBLER_NAME(fn)),
                                  DECL_NAME(p) ? IDENTIFIER_POINTER(DECL_NAME(p)) : "?");
        }
        basic_block bb;
        FOR_ALL_BB_FN(bb, f)
            for (gimple_stmt_iterator gsi = gsi_start_bb(bb); !gsi_end_p(gsi); gsi_next(&gsi)) {
                walk_stmt_info wi;
                memset(&wi, 0, sizeof wi);
                wi.info = &m;
                walk_gimple_op(gsi_stmt(gsi), sa_subst, &wi);
            }
        for (tree p : sp) { TREE_THIS_VOLATILE(p) = 1; TREE_SIDE_EFFECTS(p) = 1; TREE_ADDRESSABLE(p) = 0; }
        gsi_insert_seq_on_edge_immediate(single_succ_edge(ENTRY_BLOCK_PTR_FOR_FN(f)), init);
        return 0;
    }
};
}
/* EE integer semantics GCC treats as undefined (docs/COMPATIBILITY.md "MW semantics: variable shifts, bool bytes";
 * tools/audit/mwsem.py). Applied before genericization to every decomp function, like the division rewrite:
 * 1. Variable shift counts. sllv/srlv/srav use the count's low 5 bits (dsllv/dsrlv/dsrav: 6), so `~0u >> (32 - n)`
 *    is ~0u for n = 0 on the EE. SH-4 shld/shad take the count as signed and shift right for a negative one; GCC
 *    shifts right by negating the count, and shld with a negative multiple of 32 gives 0: 0xFFFFFFFF >> 32 = 0, and
 *    `x << n` with n >= 0x80000000 shifts right. Every shift whose count is not a constant gets `count & 31`
 *    (& 63 for 64-bit operands), as tools/mips2c.py already does for translated code (one `and #31` on SH-4).
 * 2. bool bytes that are not 0/1 (fields a different per-file layout or the data files store other values into,
 *    uninitialised heap fields). MW normalises a bool read wherever it is used as a truth value (`!b` = sltu+xori,
 *    `b && c` = sltu each) and compares the raw byte otherwise (`b == true` = xori+sltiu, `(int)b` = lbu); GCC
 *    assumes the byte is 0 or 1 (`!b` = xor #1: 2 -> 3, `b && c` returns c's byte, `b == true` returns b).
 *    A bool read from memory (field, array element, dereference, global; not a local or parameter) is rewritten:
 *    as an operand of !, &&, ||, ?: and the if/while/do/for conditions -> `(unsigned char)byte != 0`; converted to
 *    another integer type -> the raw byte; == / != against a bool constant or another such read -> raw byte compare.
 *    bool-to-bool copies stay as they are (a byte copy in both). A call declared to return bool, used as a truth
 *    value, is tested on the whole register like MW (`!f()` = sltu+xori, `f() && g()` = sltu each; GCC: xor #1 and
 *    the raw r0): per-file decomp declarations often give bool to functions that return an int or a pointer, which
 *    the MW caller's code cannot tell apart. bool parameters: see ms_bool_parms. */
static unsigned ms_nshift, ms_nbool;
static bool ms_bool_mem(tree e) {   /* a non-volatile bool lvalue in memory */
    if (!e || TREE_CODE(TREE_TYPE(e)) != BOOLEAN_TYPE || TREE_THIS_VOLATILE(e)) return false;
    switch (TREE_CODE(e)) {
    case COMPONENT_REF: return !DECL_BIT_FIELD(TREE_OPERAND(e, 1));
    case ARRAY_REF: case INDIRECT_REF: case MEM_REF: return true;
    case VAR_DECL: return TREE_STATIC(e) || DECL_EXTERNAL(e);
    default: return false;
    }
}
static tree *ms_strip(tree *tp) {   /* through location wrappers, NON_LVALUE_EXPR and bool->bool conversions */
    while (*tp && (TREE_CODE(*tp) == NON_LVALUE_EXPR || location_wrapper_p(*tp)
                   || (CONVERT_EXPR_P(*tp) && TREE_CODE(TREE_TYPE(*tp)) == BOOLEAN_TYPE
                       && TREE_CODE(TREE_TYPE(TREE_OPERAND(*tp, 0))) == BOOLEAN_TYPE)))
        tp = &TREE_OPERAND(*tp, 0);
    return tp;
}
static tree ms_byte(tree e) { return build1(VIEW_CONVERT_EXPR, unsigned_char_type_node, e); }
static tree ms_int_call(tree c) {   /* a bool-returning call -> the same call returning the whole int register, or NULL */
    if (TREE_CODE(c) != CALL_EXPR || !CALL_EXPR_FN(c) || TREE_CODE(TREE_TYPE(c)) != BOOLEAN_TYPE) return NULL_TREE;
    tree fn = CALL_EXPR_FN(c), pt = TREE_TYPE(fn);
    if (!pt || !POINTER_TYPE_P(pt)) return NULL_TREE;
    tree ft = TREE_TYPE(pt);
    if (TREE_CODE(ft) != FUNCTION_TYPE && TREE_CODE(ft) != METHOD_TYPE) return NULL_TREE;
    tree d = get_callee_fndecl(c);
    if (d && fndecl_built_in_p(d)) return NULL_TREE;
    tree nt = build_function_type(integer_type_node, TYPE_ARG_TYPES(ft));
    tree n = copy_node(c);
    CALL_EXPR_FN(n) = build1(NOP_EXPR, build_pointer_type(nt), fn);
    TREE_TYPE(n) = integer_type_node;
    return n;
}
static void ms_truth(tree *tp) {   /* truth-value use: byte != 0; a bool call result: register != 0 */
    if (!*tp) return;
    tree *p = ms_strip(tp);
    if (tree n = ms_int_call(*p)) {
        *p = build2(NE_EXPR, boolean_type_node, n, integer_zero_node);
        ms_nbool++;
        return;
    }
    if (!ms_bool_mem(*p)) return;
    *p = fold_build2(NE_EXPR, boolean_type_node, ms_byte(*p), build_int_cst(unsigned_char_type_node, 0));
    ms_nbool++;
}
static tree ms_walk(tree *tp, int *walk_sub, void *) {
    tree t = *tp;
    if (TYPE_P(t)) { *walk_sub = 0; return NULL_TREE; }
    enum tree_code c = TREE_CODE(t);
    if ((c == LSHIFT_EXPR || c == RSHIFT_EXPR) && INTEGRAL_TYPE_P(TREE_TYPE(t)) && TREE_CODE(TREE_OPERAND(t, 1)) != INTEGER_CST) {
        unsigned prec = TYPE_PRECISION(TREE_TYPE(t));
        tree n = TREE_OPERAND(t, 1), nt = TREE_TYPE(n);
        if ((prec == 32 || prec == 64) && INTEGRAL_TYPE_P(nt)) {
            TREE_OPERAND(t, 1) = build2(BIT_AND_EXPR, nt, n, build_int_cst(nt, prec - 1));
            ms_nshift++;
        }
        return NULL_TREE;
    }
    switch (c) {
    case TRUTH_NOT_EXPR: ms_truth(&TREE_OPERAND(t, 0)); break;
    case TRUTH_ANDIF_EXPR: case TRUTH_ORIF_EXPR: case TRUTH_AND_EXPR: case TRUTH_OR_EXPR: case TRUTH_XOR_EXPR:
        ms_truth(&TREE_OPERAND(t, 0)); ms_truth(&TREE_OPERAND(t, 1)); break;
    case COND_EXPR: ms_truth(&TREE_OPERAND(t, 0)); break;
    case EQ_EXPR: case NE_EXPR: {
        tree *a = ms_strip(&TREE_OPERAND(t, 0)), *b = ms_strip(&TREE_OPERAND(t, 1));
        bool ma = ms_bool_mem(*a), mb = ms_bool_mem(*b);
        bool ka = TREE_CODE(*a) == INTEGER_CST && TREE_CODE(TREE_TYPE(*a)) == BOOLEAN_TYPE;
        bool kb = TREE_CODE(*b) == INTEGER_CST && TREE_CODE(TREE_TYPE(*b)) == BOOLEAN_TYPE;
        if ((ma && (mb || kb)) || (mb && ka)) {
            tree x = ma ? ms_byte(*a) : fold_convert(unsigned_char_type_node, *a);
            tree y = mb ? ms_byte(*b) : fold_convert(unsigned_char_type_node, *b);
            TREE_OPERAND(t, 0) = x; TREE_OPERAND(t, 1) = y;
            ms_nbool++;
        }
        break;
    }
    CASE_CONVERT:
        if (INTEGRAL_TYPE_P(TREE_TYPE(t)) && TREE_CODE(TREE_TYPE(t)) != BOOLEAN_TYPE) {
            tree *p = ms_strip(&TREE_OPERAND(t, 0));
            if (ms_bool_mem(*p)) { *p = ms_byte(*p); ms_nbool++; }
        }
        break;
    default: {
        const char *nm = get_tree_code_name(c);
        if (!strcmp(nm, "if_stmt") || !strcmp(nm, "while_stmt") || !strcmp(nm, "do_stmt")) ms_truth(&TREE_OPERAND(t, 0));
        else if (!strcmp(nm, "for_stmt")) ms_truth(&TREE_OPERAND(t, 1));
    }
    }
    return NULL_TREE;
}
/* Uninitialised scalar locals (MW: the register's leftover value; GCC: an undefined value that constant propagation
 * replaces by whatever simplifies, e.g. `int x; if (c) x = 5; return x;` -> return 5). Right after SSA construction,
 * before any folding, every default definition of a local variable that has a real use is reported:
 *   mwret-uninit: FILE:LINE: FUNCTION: 'x' definite|maybe
 * definite = read where no path assigned it, maybe = only some paths (a PHI argument). gamelink keeps the lines in
 * <obj>.uninit; tools/audit/mwsem.py uninit lists the units for src/game/force_bin.txt (translated from the binary:
 * the original register semantics). Diagnostic only. */
namespace {
const pass_data un_data = { GIMPLE_PASS, "mwret-uninit", OPTGROUP_NONE, TV_NONE, PROP_cfg | PROP_ssa, 0, 0, 0, 0 };
struct un_pass : gimple_opt_pass {
    un_pass(gcc::context *c) : gimple_opt_pass(un_data, c) {}
    unsigned int execute(function *f) final override {
        unsigned i; tree name;
        FOR_EACH_SSA_NAME(i, name, f) {
            if (!SSA_NAME_IS_DEFAULT_DEF(name) || virtual_operand_p(name)) continue;
            tree v = SSA_NAME_VAR(name);
            if (!v || TREE_CODE(v) != VAR_DECL || TREE_STATIC(v) || DECL_EXTERNAL(v)) continue;
            int kind = 0; gimple *at = NULL;   /* 2 definite, 1 maybe */
            imm_use_iterator it; use_operand_p u;
            FOR_EACH_IMM_USE_FAST(u, it, name) {
                gimple *s = USE_STMT(u);
                if (is_gimple_debug(s)) continue;
                int k = gimple_code(s) == GIMPLE_PHI ? 1 : 2;
                if (k > kind) { kind = k; at = s; }
            }
            if (!kind) continue;
            location_t l = at && gimple_location(at) != UNKNOWN_LOCATION ? gimple_location(at) : DECL_SOURCE_LOCATION(v);
            fprintf(stderr, "mwret-uninit: %s:%d: %s: '%s' %s\n", l != UNKNOWN_LOCATION ? LOCATION_FILE(l) : "?",
                    l != UNKNOWN_LOCATION ? LOCATION_LINE(l) : 0, IDENTIFIER_POINTER(DECL_ASSEMBLER_NAME(current_function_decl)),
                    DECL_NAME(v) ? IDENTIFIER_POINTER(DECL_NAME(v)) : "<tmp>", kind == 2 ? "definite" : "maybe");
        }
        return 0;
    }
    opt_pass *clone() final override { return new un_pass(m_ctxt); }
};
}
/* 3. bool parameters. MW tests the whole argument register (`if (b)` = beqz a0, `!b` = sltu+xori), which is also
 *    exactly the code of an int parameter tested for zero, so decomp definitions declare bool where the original
 *    may take an int (counts, masks, pointers). GCC reads a bool parameter's low byte (`tst #255`): 0x100 was false.
 *    A bool parameter that is never written and whose address is not taken becomes an int parameter (same register,
 *    callers unchanged: the function's type and mangled name keep bool) and every use reads `param != 0`. */
static unsigned ms_nparm;
static hash_set<tree> *mp_made;
static tree mp_write(tree *tp, int *ws, void *data) {   /* a store to / the address of the parameter */
    tree t = *tp, p = (tree)data;
    if (TYPE_P(t)) { *ws = 0; return NULL_TREE; }
    switch (TREE_CODE(t)) {
    case MODIFY_EXPR: case INIT_EXPR: case PREINCREMENT_EXPR: case PREDECREMENT_EXPR: case POSTINCREMENT_EXPR:
    case POSTDECREMENT_EXPR: case ADDR_EXPR:
        return tree_strip_any_location_wrapper(TREE_OPERAND(t, 0)) == p ? t : NULL_TREE;   /* lvalue in a location wrapper */
    default: return NULL_TREE;
    }
}
static tree mp_ne(tree p) {
    tree n = build2(NE_EXPR, boolean_type_node, p, build_int_cst(integer_type_node, 0));
    mp_made->add(n); return n;
}
static tree mp_subst(tree *tp, int *ws, void *data) {   /* every operand slot holding the parameter -> param != 0 */
    tree t = *tp, p = (tree)data;
    if (TYPE_P(t) || mp_made->contains(t)) { *ws = 0; return NULL_TREE; }
    if (TREE_CODE(t) == VAR_DECL && DECL_INITIAL(t) == p) DECL_INITIAL(t) = mp_ne(p);
    if (EXPR_P(t) || STATEMENT_CLASS_P(t))
        for (int i = 0; i < TREE_OPERAND_LENGTH(t); i++)
            if (TREE_OPERAND(t, i) == p) TREE_OPERAND(t, i) = mp_ne(p);
    return NULL_TREE;
}
static void ms_bool_parms(tree fn) {
    for (tree p = DECL_ARGUMENTS(fn); p; p = DECL_CHAIN(p)) {
        if (TREE_CODE(TREE_TYPE(p)) != BOOLEAN_TYPE || TREE_ADDRESSABLE(p) || TREE_THIS_VOLATILE(p)) continue;
        if (walk_tree_without_duplicates(&DECL_SAVED_TREE(fn), mp_write, p)) continue;
        hash_set<tree> made; mp_made = &made;
        walk_tree(&DECL_SAVED_TREE(fn), mp_subst, p, NULL);   /* no pset: the shared PARM_DECL is reached from every parent */
        mp_made = NULL;
        TREE_TYPE(p) = integer_type_node; DECL_ARG_TYPE(p) = integer_type_node;
        relayout_decl(p);
        ms_nparm++;
    }
}
static void ee_pre_genericize(void *gcc_data, void *) {
    tree fn = (tree)gcc_data;
    if (!fn || TREE_CODE(fn) != FUNCTION_DECL || !DECL_SAVED_TREE(fn)) return;
    ms_bool_parms(fn);
    { hash_set<tree> seen; walk_tree_1(&DECL_SAVED_TREE(fn), ms_walk, NULL, &seen, NULL); }
    if (!ee_on) return;
    hash_set<tree> made, seen; ee_made = &made;
    walk_tree_1(&DECL_SAVED_TREE(fn), ee_walk, NULL, &seen, NULL);   /* generic operand walk: covers the C++ statement codes (IF_STMT, FOR_STMT, ...) */
    ee_made = NULL;
}
static void ee_finish(void *, void *) {
    fprintf(stderr, "mwret-eediv: div %u rsqrt %u sqrt %u const-skipped %u\n", ee_ndiv, ee_nrsq, ee_nsqrt, ee_nconst);
}
/* Layout check (docs/ABI_AUDIT.md section 12). Decomp sources redeclare layouts per file; MW gives every aggregate
 * local its own 16-byte-aligned slot, so matched code may write past a local into padding the original frame has
 * (SLUS 0x00504B80: memset 0x18 over a 0x14-byte struct; under GCC it zeroed the saved PR). A GIMPLE pass after
 * "optimized" reports each constant-size memset/memcpy/memmove (builtin or the SLUS aliases func_0067ECC8 /
 * func_0067EB10 / func_0067EBC0) and each constant-offset access that reaches past the end of a local aggregate:
 *   mwret-layout: FILE:LINE: FUNCTION: memset of 24 bytes at +0 over the 20-byte local 'l'
 * on stderr (gamelink prints them and keeps <obj>.layout). Diagnostic only: code generation is unchanged.
 * Callee extents: src/game/layout_extent.txt ($MWRET_LAYOUT_EXT, set by gamelink; tools/audit/layout_audit.py) lists
 * the bytes each ORIGINAL function writes through each MW argument GPR. A local whose address goes to such a callee
 * and is smaller than that extent is reported too (0x201EA0 / 0x2F36C0 / 0x0FE1A0 cases: a decomp struct shorter
 * than the record the callee fills in):
 *   mwret-layout: FILE:LINE: FUNCTION: func_00201EA0(a1) write of 40 bytes at +0 over the 36-byte local 'r' */
static tree lc_local(tree p, long *off, int depth) {   /* pointer operand -> local VAR_DECL it points into (+off) */
    if (!p || depth > 6) return NULL_TREE;
    STRIP_NOPS(p);
    if (TREE_CODE(p) == SSA_NAME && !SSA_NAME_IS_DEFAULT_DEF(p)) {
        gimple *d = SSA_NAME_DEF_STMT(p);
        if (!is_gimple_assign(d)) return NULL_TREE;
        enum tree_code c = gimple_assign_rhs_code(d);
        if (c == ADDR_EXPR || c == SSA_NAME || CONVERT_EXPR_CODE_P(c)) return lc_local(gimple_assign_rhs1(d), off, depth + 1);
        if (c == POINTER_PLUS_EXPR && TREE_CODE(gimple_assign_rhs2(d)) == INTEGER_CST) {
            tree v = lc_local(gimple_assign_rhs1(d), off, depth + 1);
            if (v) *off += (long)wi::to_wide(gimple_assign_rhs2(d)).to_shwi();
            return v;
        }
        return NULL_TREE;
    }
    if (TREE_CODE(p) != ADDR_EXPR) return NULL_TREE;
    poly_int64 bs, bp; tree vo = NULL_TREE; machine_mode mode; int uns = 0, rev = 0, vol = 0;
    tree b = get_inner_reference(TREE_OPERAND(p, 0), &bs, &bp, &vo, &mode, &uns, &rev, &vol);
    if (vo || !bp.is_constant()) return NULL_TREE;
    long o = bp.to_constant() / BITS_PER_UNIT;
    if (TREE_CODE(b) == MEM_REF && TREE_CODE(TREE_OPERAND(b, 1)) == INTEGER_CST) {
        tree v = lc_local(TREE_OPERAND(b, 0), off, depth + 1);
        if (v) *off += o + (long)wi::to_wide(TREE_OPERAND(b, 1)).to_shwi();
        return v;
    }
    if (TREE_CODE(b) != VAR_DECL || TREE_STATIC(b) || DECL_EXTERNAL(b)) return NULL_TREE;
    *off += o;
    return b;
}
static void lc_report(gimple *st, const char *what, long n, long off, tree var) {
    long sz = int_size_in_bytes(TREE_TYPE(var));
    if (sz < 0 || off + n <= sz) return;
    location_t l = gimple_location(st);
    fprintf(stderr, "mwret-layout: %s:%d: %s: %s of %ld bytes at +%ld over the %ld-byte local '%s'\n",
            l != UNKNOWN_LOCATION ? LOCATION_FILE(l) : "?", l != UNKNOWN_LOCATION ? LOCATION_LINE(l) : 0,
            IDENTIFIER_POINTER(DECL_ASSEMBLER_NAME(current_function_decl)), what, n, off, sz,
            DECL_NAME(var) ? IDENTIFIER_POINTER(DECL_NAME(var)) : "<tmp>");
}
static int lc_memfn(tree callee) {   /* 1 memset, 2 memcpy / memmove */
    if (!callee) return 0;
    if (fndecl_built_in_p(callee, BUILT_IN_NORMAL)) {
        enum built_in_function c = DECL_FUNCTION_CODE(callee);
        return c == BUILT_IN_MEMSET ? 1 : (c == BUILT_IN_MEMCPY || c == BUILT_IN_MEMMOVE) ? 2 : 0;
    }
    const char *n = IDENTIFIER_POINTER(DECL_ASSEMBLER_NAME(callee));
    if (!strcmp(n, "memset") || !strcmp(n, "func_0067ECC8")) return 1;
    if (!strcmp(n, "memcpy") || !strcmp(n, "memmove") || !strcmp(n, "func_0067EB10") || !strcmp(n, "func_0067EBC0")) return 2;
    return 0;
}
static void lc_access(gimple *st, tree ref, const char *what) {
    poly_int64 bs, bp; tree vo = NULL_TREE; machine_mode mode; int uns = 0, rev = 0, vol = 0;
    tree b = get_inner_reference(ref, &bs, &bp, &vo, &mode, &uns, &rev, &vol);
    if (vo || !bs.is_constant() || !bp.is_constant() || TREE_CODE(b) != MEM_REF || TREE_CODE(TREE_OPERAND(b, 1)) != INTEGER_CST) return;
    long off = 0;
    tree v = lc_local(TREE_OPERAND(b, 0), &off, 0);
    if (!v) return;
    off += (long)wi::to_wide(TREE_OPERAND(b, 1)).to_shwi() + bp.to_constant() / BITS_PER_UNIT;
    lc_report(st, what, (bs.to_constant() + BITS_PER_UNIT - 1) / BITS_PER_UNIT, off, v);
}
static std::map<std::string, std::vector<long> > lc_ext;   /* callee -> write extent per MW argument GPR */
static bool lc_ext_loaded;
static void lc_ext_load() {   /* lines: ADDRESS W0,W1,.. [NAMES] -> func_ADDRESS and each name */
    lc_ext_loaded = true;
    const char *p = getenv("MWRET_LAYOUT_EXT");
    FILE *f = p ? fopen(p, "r") : NULL;
    if (!f) return;
    char ln[1024];
    while (fgets(ln, sizeof ln, f)) {
        if (ln[0] == '#') continue;
        char *sv = NULL, *ad = strtok_r(ln, " \t\n", &sv), *ws = strtok_r(NULL, " \t\n", &sv);
        if (!ad || !ws) continue;
        std::vector<long> v;
        for (char *e = ws; *e; ) { v.push_back(strtol(e, &e, 10)); if (*e == ',') e++; else break; }
        lc_ext[std::string("func_") + ad] = v;
        for (char *nm; (nm = strtok_r(NULL, " \t\n", &sv)); ) lc_ext[nm] = v;
    }
    fclose(f);
}
static void lc_callee(gimple *st, tree fd) {   /* MW GPRs: hidden aggregate result first, float args take none */
    if (!lc_ext_loaded) lc_ext_load();
    if (lc_ext.empty()) return;
    std::map<std::string, std::vector<long> >::iterator it = lc_ext.find(IDENTIFIER_POINTER(DECL_ASSEMBLER_NAME(fd)));
    if (it == lc_ext.end()) return;
    const std::vector<long> &ext = it->second;
    char what[480];
    int gpr = 0;
    tree rt = gimple_call_return_type(as_a<gcall *>(st));
    if (rt && (AGGREGATE_TYPE_P(rt) || TREE_CODE(rt) == COMPLEX_TYPE || VECTOR_TYPE_P(rt))) {
        tree l = gimple_call_lhs(st);
        if (l && !ext.empty() && ext[0] > 0) {
            poly_int64 bs, bp; tree vo = NULL_TREE; machine_mode mode; int uns = 0, rev = 0, vol = 0;
            tree b = get_inner_reference(l, &bs, &bp, &vo, &mode, &uns, &rev, &vol);
            if (!vo && bp.is_constant() && TREE_CODE(b) == VAR_DECL && !TREE_STATIC(b) && !DECL_EXTERNAL(b)) {
                snprintf(what, sizeof what, "%s(result) write", it->first.c_str());
                lc_report(st, what, ext[0], bp.to_constant() / BITS_PER_UNIT, b);
            }
        }
        gpr = 1;
    }
    for (unsigned k = 0; k < gimple_call_num_args(st) && gpr < (int)ext.size(); k++) {
        tree a = gimple_call_arg(st, k), t = TREE_TYPE(a);
        if (TREE_CODE(t) == REAL_TYPE && int_size_in_bytes(t) == 4) continue;
        if (ext[gpr] > 0 && POINTER_TYPE_P(t)) {
            long off = 0;
            tree v = lc_local(a, &off, 0);
            if (v) { snprintf(what, sizeof what, "%s(a%d) write", it->first.c_str(), gpr); lc_report(st, what, ext[gpr], off, v); }
        }
        gpr++;
    }
}
namespace {
const pass_data lc_data = { GIMPLE_PASS, "mwret-layout", OPTGROUP_NONE, TV_NONE, PROP_cfg | PROP_ssa, 0, 0, 0, 0 };
struct lc_pass : gimple_opt_pass {
    lc_pass(gcc::context *c) : gimple_opt_pass(lc_data, c) {}
    unsigned int execute(function *f) final override {
        basic_block bb;
        FOR_EACH_BB_FN(bb, f)
            for (gimple_stmt_iterator gsi = gsi_start_bb(bb); !gsi_end_p(gsi); gsi_next(&gsi)) {
                gimple *st = gsi_stmt(gsi);
                if (gimple_clobber_p(st)) continue;
                if (is_gimple_assign(st)) {
                    tree l = gimple_assign_lhs(st);
                    if (TREE_CODE(l) != SSA_NAME) lc_access(st, l, "store");
                    if (gimple_assign_single_p(st) && TREE_CODE(gimple_assign_rhs1(st)) != SSA_NAME && !CONSTANT_CLASS_P(gimple_assign_rhs1(st))
                        && TREE_CODE(gimple_assign_rhs1(st)) != ADDR_EXPR) lc_access(st, gimple_assign_rhs1(st), "load");
                    continue;
                }
                if (!is_gimple_call(st) || gimple_call_internal_p(st)) continue;
                tree fd = gimple_call_fndecl(st);
                int mf = lc_memfn(fd);
                if (fd && !mf && !fndecl_built_in_p(fd)) { lc_callee(st, fd); continue; }
                if (gimple_call_num_args(st) < 3) continue;
                tree n = gimple_call_arg(st, 2);
                if (!mf || TREE_CODE(n) != INTEGER_CST) continue;
                for (int k = 0; k < (mf == 2 ? 2 : 1); k++) {
                    long off = 0;
                    tree v = lc_local(gimple_call_arg(st, k), &off, 0);
                    if (v) lc_report(st, mf == 1 ? "memset" : k ? "memcpy source" : "memcpy", (long)wi::to_wide(n).to_shwi(), off, v);
                }
            }
        return 0;
    }
    opt_pass *clone() final override { return new lc_pass(m_ctxt); }
};
}
/* Hidden aggregate result slots (docs/ABI_AUDIT.md section 12, 2026-12-20). mw_align only reaches VAR_DECLs; the
 * result slot of a call returning an aggregate in memory is GCC's own expand-time stack temporary (assign_temp, type
 * alignment, sp-relative) whenever the call has no LHS (result discarded) or no return-slot optimization (`x = f()`
 * copies out of the temporary). MW gives that slot a 16-byte-aligned frame offset, and the result writers rely on
 * it: SLUS 0x001FA2C0 (and its 0x001FA0F0-0x001FA500 / 0x001F8A30 siblings) build a matrix and copy it to the result
 * with func_005182E0 (lq/sq: `ea & ~15`). In func_0038C3F0 (CScenarioPlay command 4, `func_001FA2C0(e->i20);`
 * discarded) the slot was sp+0; at an sp = 8 (mod 16) the masked copy wrote 64 bytes 8 below it, over 0x1FA2C0's
 * saved pr / r8: FAULT pc = pr = 3F800000 (identity matrix word) at the stg155 night boss load (b197p). Right before
 * expand, every such call gets an aligned VAR_DECL as its return slot (RSO: the callee writes it directly), followed
 * by `lhs = slot` when the result was used; locals made after PLUGIN_ALL_PASSES_START are aligned here too.
 * -fplugin-arg-mwret-rslot-stats prints each rewritten call: mwret-rslot: FUNCTION CALLEE discarded|copied N */
static bool rs_stats = false;
static bool mw_rslot_type(tree t) {
    return t && AGGREGATE_TYPE_P(t) && !TREE_ADDRESSABLE(t) && COMPLETE_TYPE_P(t) && int_size_in_bytes(t) >= 8;
}
static tree rs_slot(function *f, tree type) {
    tree v = build_decl(UNKNOWN_LOCATION, VAR_DECL, create_tmp_var_name("mwrs"), type);
    DECL_ARTIFICIAL(v) = 1; DECL_IGNORED_P(v) = 1; TREE_USED(v) = 1; DECL_CONTEXT(v) = current_function_decl;
    TREE_ADDRESSABLE(v) = 1;   /* memory, never a pseudo: the callee gets its address */
    DECL_SEEN_IN_BIND_EXPR_P(v) = 1;
    add_local_decl(f, v);
    mw_align(v);
    return v;
}
namespace {
const pass_data rs_data = { GIMPLE_PASS, "mwret-rslot", OPTGROUP_NONE, TV_NONE, PROP_cfg, 0, 0, 0, 0 };
struct rs_pass : gimple_opt_pass {
    rs_pass(gcc::context *c) : gimple_opt_pass(rs_data, c) {}
    unsigned int execute(function *f) final override {
        unsigned ix; tree var; bool vops = false;
        FOR_EACH_LOCAL_DECL(f, ix, var) mw_align(var);
        basic_block bb;
        FOR_EACH_BB_FN(bb, f)
            for (gimple_stmt_iterator gsi = gsi_start_bb(bb); !gsi_end_p(gsi); gsi_next(&gsi)) {
                gcall *c = dyn_cast<gcall *>(gsi_stmt(gsi));
                if (!c || gimple_call_internal_p(c)) continue;
                tree rt = gimple_call_return_type(c), lhs = gimple_call_lhs(c);
                if (!mw_rslot_type(rt) || !aggregate_value_p(rt, gimple_call_fntype(c))) continue;
                if (lhs && gimple_call_return_slot_opt_p(c)) {   /* callee writes lhs itself */
                    tree b = get_base_address(lhs);
                    if (b && VAR_P(b) && !is_global_var(b)) mw_align(b);
                    continue;
                }
                bool ends = stmt_ends_bb_p(c), noret = gimple_call_noreturn_p(c);
                if (lhs && ends && !noret && !single_succ_p(bb)) {
                    if (rs_stats) fprintf(stderr, "mwret-rslot: %s %s skipped (call ends a block)\n", function_name(f),
                                          gimple_call_fndecl(c) ? IDENTIFIER_POINTER(DECL_ASSEMBLER_NAME(gimple_call_fndecl(c))) : "(indirect)");
                    continue;
                }
                tree t = rs_slot(f, rt);
                gimple_call_set_lhs(c, t);
                gimple_call_set_return_slot_opt(c, true);
                update_stmt(c);
                if (lhs && !noret) {
                    gassign *cp = gimple_build_assign(lhs, t);
                    if (ends) gsi_insert_on_edge_immediate(single_succ_edge(bb), cp);
                    else gsi_insert_after(&gsi, cp, GSI_SAME_STMT);
                }
                vops = true;
                if (rs_stats) fprintf(stderr, "mwret-rslot: %s %s %s %ld\n", function_name(f),
                                      gimple_call_fndecl(c) ? IDENTIFIER_POINTER(DECL_ASSEMBLER_NAME(gimple_call_fndecl(c))) : "(indirect)",
                                      lhs ? "copied" : "discarded", (long)int_size_in_bytes(rt));
            }
        if (vops && gimple_in_ssa_p(f)) { mark_virtual_operands_for_renaming(f); return TODO_update_ssa_only_virtuals; }
        return 0;
    }
    opt_pass *clone() final override { return new rs_pass(m_ctxt); }
};
}
/* Tail calls (jmp @Rn): only from functions without stack arguments of their own. A caller that declares fewer arguments
 * reserves no room for them, so a tail call that writes its own stack arguments there would hit the caller's frame
 * (docs/COMPATIBILITY.md, 0x502660). With no incoming stack arguments GCC refuses every callee that needs some. */
static bool (*sh_ok_for_sibcall)(tree, tree);
static bool mw_ok_for_sibcall(tree decl, tree exp) {
    return known_eq(crtl->args.size, 0) && sh_ok_for_sibcall(decl, exp);
}
int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    sh_ok_for_sibcall = targetm.function_ok_for_sibcall; targetm.function_ok_for_sibcall = mw_ok_for_sibcall;
    for (int i = 0; i < info->argc; i++) {
        if (!strcmp(info->argv[i].key, "no-eediv")) ee_on = false;
        else if (!strcmp(info->argv[i].key, "eediv-stats")) ee_stats = true;
        else if (!strcmp(info->argv[i].key, "eediv-nosat")) ee_sat = false;
        else if (!strcmp(info->argv[i].key, "no-stackarg")) sa_on = false;
        else if (!strcmp(info->argv[i].key, "stackarg-stats")) sa_stats = true;
        else if (!strcmp(info->argv[i].key, "rslot-stats")) rs_stats = true;
    }
    register_callback(info->base_name, PLUGIN_PRE_GENERICIZE, ee_pre_genericize, NULL);   /* shift/bool always; division unless no-eediv */
    static struct register_pass_info un_rp = {new un_pass(g), "ssa", 1, PASS_POS_INSERT_AFTER};
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &un_rp);
    if (ee_on && ee_stats) register_callback(info->base_name, PLUGIN_FINISH, ee_finish, NULL);
    if (sa_on) {   /* stack-argument pass (section 15) */
        static struct register_pass_info sa_rp = {new sa_pass(g), "cfg", 1, PASS_POS_INSERT_AFTER};
        register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &sa_rp);
    }
    targetm.calls.struct_value_rtx = mw_struct_value_rtx;
    sh_pass_by_reference = targetm.calls.pass_by_reference; targetm.calls.pass_by_reference = mw_pass_by_reference;
    sh_callee_copies = targetm.calls.callee_copies; targetm.calls.callee_copies = mw_callee_copies;
    register_callback(info->base_name, PLUGIN_ALL_PASSES_START, mw_align_locals, NULL);
    register_callback(info->base_name, PLUGIN_FINISH_DECL, mw_align_decl, NULL);
    static struct register_pass_info rs_rp = {new rs_pass(g), "optimized", 1, PASS_POS_INSERT_AFTER};   /* aligned result slots */
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &rs_rp);
    static struct register_pass_info lc_rp;   /* layout check (diagnostic only) */
    lc_rp.pass = new lc_pass(g); lc_rp.reference_pass_name = "optimized"; lc_rp.ref_pass_instance_number = 1;
    lc_rp.pos_op = PASS_POS_INSERT_AFTER;
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &lc_rp);
    return 0;
}
