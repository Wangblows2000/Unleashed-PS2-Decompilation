/* Stack-argument audit plugin (docs/ABI_AUDIT.md section 15; tools/audit/stackarg_sweep.py). Loaded NEXT TO the
 * build's mwret.so on the exact decomp compile command (-S -o /dev/null), writes to -fplugin-arg-stackarg-out=PATH:
 *   D <fn> <stack bytes> <params>          definition (post-IPA): SH-4 incoming stack bytes emulated through the
 *                                          target hooks (INIT_CUMULATIVE_ARGS, pass-by-reference rules incl. mwret's,
 *                                          promote_function_mode, function_arg, arg_partial_bytes, function_arg_advance);
 *                                          params: one per ABI argument (hidden aggregate-return pointer first)
 *                                          <class><R|S@off>[w][a]: w = written in the body, a = address taken
 *   R <fn> <crtl->args.size> <crtl->outgoing_args_size> <frame>   (RTL, after pro_and_epilogue: the real values;
 *                                          args.size validates the emulation, outgoing = the area this function
 *                                          reserves for ITS callees at sp+0 = the callee's incoming area)
 *   C <caller> <callee|*> <stack bytes> <kind> <nargs>   call (post-IPA, inlined bodies included); stack bytes the
 *                                          caller passes; kind d = direct, vt:<record>:<byte offset> = MW vtable
 *                                          slot load (mwabi __mw_ dispatcher), fp = other function pointer
 * Class letters as tools/audit/abidump.cc (i l f d a W A ?). */
#include "gcc-plugin.h"
#include "plugin-version.h"
#include "tree.h"
#include "tree-pass.h"
#include "context.h"
#include "function.h"
#include "basic-block.h"
#include "tree-ssa-alias.h"
#include "internal-fn.h"
#include "gimple-expr.h"
#include "gimple.h"
#include "gimple-iterator.h"
#include "value-range.h"
#include "ssa.h"
#include "memmodel.h"
#include "rtl.h"
#include "emit-rtl.h"
#include "target.h"
#include "calls.h"
#include "explow.h"
#include "tm_p.h"
#include <string>
#include <vector>

int plugin_is_GPL_compatible;
static FILE *out;

static char cls(tree t) {
    if (!t) return '?';
    if (TREE_CODE(t) == REAL_TYPE) return int_size_in_bytes(t) == 4 ? 'f' : 'd';
    if (AGGREGATE_TYPE_P(t) || TREE_CODE(t) == COMPLEX_TYPE || VECTOR_TYPE_P(t)) {
        HOST_WIDE_INT n = int_size_in_bytes(t);
        return (n < 0 || n > 8) ? 'A' : n > 4 ? 'W' : 'a';
    }
    if (INTEGRAL_TYPE_P(t) || POINTER_TYPE_P(t) || TREE_CODE(t) == OFFSET_TYPE || TREE_CODE(t) == NULLPTR_TYPE)
        return int_size_in_bytes(t) > 4 ? 'l' : 'i';
    return '?';
}
static const char *asmname(tree d) {
    if (!d) return "?";
    if (HAS_DECL_ASSEMBLER_NAME_P(d)) { tree a = DECL_ASSEMBLER_NAME(d); if (a) return IDENTIFIER_POINTER(a); }
    return DECL_NAME(d) ? IDENTIFIER_POINTER(DECL_NAME(d)) : "?";
}

/* SH-4 argument passing, as expand_call / assign_parms do it. types[i] = the type as passed; returns stack bytes. */
struct Slot { bool stack; int off, size; };
static int emulate(tree fntype, tree fndecl, int nnamed, const std::vector<tree> &types, std::vector<Slot> *sl) {
    CUMULATIVE_ARGS cum;
    memset(&cum, 0, sizeof cum);
    INIT_CUMULATIVE_ARGS(cum, fntype, NULL_RTX, fndecl, nnamed);
    cumulative_args_t cv = pack_cumulative_args(&cum);
    int bytes = 0;
    for (size_t i = 0; i < types.size(); i++) {
        function_arg_info a(types[i], nnamed < 0 || (int)i < nnamed);
        apply_pass_by_reference_rules(&cum, a);
        int uns = TYPE_UNSIGNED(a.type);
        a.mode = promote_function_mode(a.type, a.mode, &uns, fntype, 0);
        rtx r = targetm.calls.function_arg(cv, a);
        int partial = targetm.calls.arg_partial_bytes(cv, a);
        Slot s = {false, 0, 0};
        if (!r || partial) {
            int bnd = (int)(targetm.calls.function_arg_boundary(a.mode, a.type) / BITS_PER_UNIT);
            if (bnd < PARM_BOUNDARY / BITS_PER_UNIT) bnd = PARM_BOUNDARY / BITS_PER_UNIT;
            bytes = (bytes + bnd - 1) / bnd * bnd;
            HOST_WIDE_INT sz = a.mode == BLKmode ? int_size_in_bytes(a.type) : (HOST_WIDE_INT)GET_MODE_SIZE(a.mode).to_constant();
            sz = (sz + 3) & ~(HOST_WIDE_INT)3;
            s = {true, bytes, (int)sz};
            bytes += (int)sz - partial;
        }
        targetm.calls.function_arg_advance(cv, a);
        if (sl) sl->push_back(s);
    }
    return bytes;
}

static std::string recname(tree t) {
    tree n = t ? TYPE_NAME(t) : NULL_TREE;
    if (n && TREE_CODE(n) == TYPE_DECL) n = DECL_NAME(n);
    return n && TREE_CODE(n) == IDENTIFIER_NODE ? IDENTIFIER_POINTER(n) : "?";
}
/* the called pointer = *(vptr + off) with vptr = obj->__mwvp ? */
static std::string call_kind(tree fn) {
    if (TREE_CODE(fn) == ADDR_EXPR) return "d";
    tree x = fn;
    for (int g = 0; g < 8 && TREE_CODE(x) == SSA_NAME; g++) {
        gimple *d = SSA_NAME_DEF_STMT(x);
        if (!d || !is_gimple_assign(d)) break;
        tree r = gimple_assign_rhs1(d);
        if (gimple_assign_rhs_code(d) == SSA_NAME || CONVERT_EXPR_CODE_P(gimple_assign_rhs_code(d))) { x = r; continue; }
        if (TREE_CODE(r) != MEM_REF) break;
        HOST_WIDE_INT off = mem_ref_offset(r).force_shwi().to_constant();
        tree b = TREE_OPERAND(r, 0);
        for (int h = 0; h < 6 && TREE_CODE(b) == SSA_NAME; h++) {
            gimple *e = SSA_NAME_DEF_STMT(b);
            if (!e || !is_gimple_assign(e)) break;
            enum tree_code c = gimple_assign_rhs_code(e);
            if (c == POINTER_PLUS_EXPR && TREE_CODE(gimple_assign_rhs2(e)) == INTEGER_CST) {
                off += tree_to_shwi(gimple_assign_rhs2(e)); b = gimple_assign_rhs1(e); continue;
            }
            if (c == SSA_NAME || CONVERT_EXPR_CODE_P(c)) { b = gimple_assign_rhs1(e); continue; }
            tree cr = gimple_assign_rhs1(e);
            if (TREE_CODE(cr) == COMPONENT_REF) {
                tree f = TREE_OPERAND(cr, 1);
                if (DECL_NAME(f) && !strcmp(IDENTIFIER_POINTER(DECL_NAME(f)), "__mwvp"))
                    return "vt:" + recname(DECL_CONTEXT(f)) + ":" + std::to_string((long)off);
            }
            break;
        }
        break;
    }
    return "fp";
}

static void on_function(void *, void *) {
    if (!cfun || !current_function_decl || !out) return;
    tree fn = current_function_decl, fty = TREE_TYPE(fn);
    const char *me = asmname(fn);
    /* definition: hidden result pointer (mwret: struct_value_rtx NULL -> invisible first argument), then the parms */
    std::vector<tree> ty; std::vector<tree> parms;
    if (aggregate_value_p(DECL_RESULT(fn), fn) && !targetm.calls.struct_value_rtx(fty, 1)) { ty.push_back(ptr_type_node); parms.push_back(NULL_TREE); }
    for (tree a = DECL_ARGUMENTS(fn); a; a = DECL_CHAIN(a)) { ty.push_back(DECL_ARG_TYPE(a)); parms.push_back(a); }
    std::vector<Slot> sl;
    int in = emulate(fty, fn, -1, ty, &sl);
    std::string ps;
    for (size_t i = 0; i < ty.size(); i++) {
        if (i) ps += ',';
        ps += parms[i] ? cls(TREE_TYPE(parms[i])) : 'R';
        ps += sl[i].stack ? "S@" + std::to_string(sl[i].off) : std::string("R");
        tree p = parms[i];
        if (!p) continue;
        bool w = false;
        unsigned k; tree nm;
        if (cfun->gimple_df) FOR_EACH_SSA_NAME(k, nm, cfun)
            if (SSA_NAME_VAR(nm) == p && !SSA_NAME_IS_DEFAULT_DEF(nm)) w = true;
        if (w) ps += 'w';
        if (TREE_ADDRESSABLE(p)) ps += 'a';
    }
    fprintf(out, "D\t%s\t%d\t%s\n", me, in, ps.empty() ? "-" : ps.c_str());
    basic_block bb;
    FOR_EACH_BB_FN(bb, cfun) {
        for (gimple_stmt_iterator gsi = gsi_start_bb(bb); !gsi_end_p(gsi); gsi_next(&gsi)) {
            gimple *st = gsi_stmt(gsi);
            /* stores into a non-register parameter (aggregate / addressable): the slot itself */
            if (gimple_has_lhs(st)) {
                tree b = get_base_address(gimple_get_lhs(st));
                if (b && TREE_CODE(b) == PARM_DECL && DECL_CONTEXT(b) == fn)
                    fprintf(out, "W\t%s\t%s\n", me, DECL_NAME(b) ? IDENTIFIER_POINTER(DECL_NAME(b)) : "?");
            }
            if (!is_gimple_call(st) || gimple_call_internal_p(st)) continue;
            tree callee = gimple_call_fndecl(st);
            if (callee && fndecl_built_in_p(callee)) continue;
            tree ft = gimple_call_fntype(st);
            if (!ft) continue;
            std::vector<tree> at;
            tree rty = gimple_call_return_type(as_a<gcall *>(st));
            bool hidden = rty && !VOID_TYPE_P(rty) && aggregate_value_p(rty, ft) && !targetm.calls.struct_value_rtx(ft, 0);
            if (hidden) at.push_back(ptr_type_node);
            unsigned n = gimple_call_num_args(st);
            for (unsigned k = 0; k < n; k++) at.push_back(TREE_TYPE(gimple_call_arg(st, k)));
            int nn = prototype_p(ft) ? list_length(TYPE_ARG_TYPES(ft)) + (hidden ? 1 : 0) : (int)at.size();
            int b = emulate(ft, callee, nn, at, NULL);
            fprintf(out, "C\t%s\t%s\t%d\t%s\t%u\n", me, callee ? asmname(callee) : "*", b,
                    callee ? "d" : call_kind(gimple_call_fn(st)).c_str(), n);
        }
    }
}

namespace {
const pass_data rtl_data = {RTL_PASS, "stackarg_rtl", OPTGROUP_NONE, TV_NONE, PROP_rtl, 0, 0, 0, 0};
struct rtl_rec : rtl_opt_pass {
    rtl_rec(gcc::context *c) : rtl_opt_pass(rtl_data, c) {}
    unsigned int execute(function *) final override {
        if (out && current_function_decl)
            fprintf(out, "R\t%s\t%ld\t%ld\t%ld\n", asmname(current_function_decl), (long)crtl->args.size.to_constant(),
                    (long)crtl->outgoing_args_size.to_constant(), (long)get_frame_size().to_constant());
        return 0;
    }
};
}

int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    for (int i = 0; i < info->argc; i++)
        if (!strcmp(info->argv[i].key, "out") && info->argv[i].value) out = fopen(info->argv[i].value, "w");
    if (!out) return 1;
    register_callback(info->base_name, PLUGIN_ALL_PASSES_START, on_function, NULL);
    struct register_pass_info pi = {new rtl_rec(g), "pro_and_epilogue", 1, PASS_POS_INSERT_AFTER};
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &pi);
    return 0;
}
