/* ABI audit dump plugin (tools/audit/abi_sweep.py). Loaded NEXT TO the build's mwret.so on the exact decomp compile
 * command (-S -o /dev/null), it writes one line per fact to the file given by -fplugin-arg-abidump-out=PATH:
 *   D <asm> <pub> <ret> <params> <va>       function defined in the TU (params incl. this / hidden aggregate return)
 *   C <caller> <callee|*> <ret> <args> <nproto> <va> <def>   call; callee '*' = indirect; def 1 = callee has a body here
 *   T <name> <size> <align> <fields>         completed record (fields: name:bitoff:bitsize:kind[:B=bitfield])
 *   E <name> <size> <min> <max>              enum
 *   F <func> <feature> <count>               fix (float->int), fixu (float->unsigned), fix64, flt64 (int64->float),
 *                                            i64mul/i64div/i64shift, va_start, va_arg
 *   M <func> <builtin>                        math builtin calls (sqrtf, acosf, ...): libm semantics differ from EE
 * Argument class letters: i int/pointer <= 4 bytes, l 8-byte integer, f float, d 8-byte real, a aggregate <= 4,
 * W aggregate 5..8 (MW: one 64-bit GPR; GCC: 2 regs), A aggregate > 8 (by reference under mwret), ? other.
 * Return: v void, i, l, f, d, S aggregate (hidden first-argument pointer under mwret). */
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
#include "cgraph.h"
#include "stringpool.h"
#include "stor-layout.h"
#include <string>
#include <map>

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
static char rcls(tree t) {
    if (!t || VOID_TYPE_P(t)) return 'v';
    char c = cls(t);
    return (c == 'a' || c == 'W' || c == 'A') ? 'S' : c;
}
static const char *asmname(tree d) {
    if (!d) return "?";
    if (HAS_DECL_ASSEMBLER_NAME_P(d)) { tree a = DECL_ASSEMBLER_NAME(d); if (a) return IDENTIFIER_POINTER(a); }
    return DECL_NAME(d) ? IDENTIFIER_POINTER(DECL_NAME(d)) : "?";
}
static bool variadic(tree fntype) { return fntype && stdarg_p(fntype); }
static int nproto(tree fntype) {
    if (!fntype || !prototype_p(fntype)) return -1;
    int n = 0;
    for (tree a = TYPE_ARG_TYPES(fntype); a && TREE_VALUE(a) != void_type_node; a = TREE_CHAIN(a)) n++;
    return n;
}

static void on_function(void *, void *) {
    if (!cfun || !current_function_decl || !out) return;
    tree fn = current_function_decl;
    const char *me = asmname(fn);
    std::string ps;
    if (aggregate_value_p(TREE_TYPE(TREE_TYPE(fn)), fn) || rcls(TREE_TYPE(TREE_TYPE(fn))) == 'S') ps += 'R';
    for (tree a = DECL_ARGUMENTS(fn); a; a = DECL_CHAIN(a)) ps += cls(TREE_TYPE(a));
    fprintf(out, "D\t%s\t%d\t%c\t%s\t%d\n", me, TREE_PUBLIC(fn) ? 1 : 0, rcls(TREE_TYPE(TREE_TYPE(fn))),
            ps.empty() ? "-" : ps.c_str(), variadic(TREE_TYPE(fn)) ? 1 : 0);
    std::map<std::string, int> feat;
    basic_block bb;
    FOR_EACH_BB_FN(bb, cfun) {
        for (gimple_stmt_iterator gsi = gsi_start_bb(bb); !gsi_end_p(gsi); gsi_next(&gsi)) {
            gimple *st = gsi_stmt(gsi);
            if (is_gimple_assign(st)) {
                enum tree_code c = gimple_assign_rhs_code(st);
                tree lt = TREE_TYPE(gimple_assign_lhs(st));
                tree r1 = gimple_assign_rhs1(st); tree rt = r1 ? TREE_TYPE(r1) : NULL_TREE;
                if (c == FIX_TRUNC_EXPR) {
                    feat[int_size_in_bytes(lt) > 4 ? "fix64" : TYPE_UNSIGNED(lt) ? "fixu" : "fix"]++;
                } else if (c == FLOAT_EXPR && rt && int_size_in_bytes(rt) > 4) feat["flt64"]++;
                else if (lt && INTEGRAL_TYPE_P(lt) && int_size_in_bytes(lt) > 4) {
                    if (c == MULT_EXPR) feat["i64mul"]++;
                    else if (c == TRUNC_DIV_EXPR || c == TRUNC_MOD_EXPR || c == EXACT_DIV_EXPR) feat["i64div"]++;
                    else if (c == LSHIFT_EXPR || c == RSHIFT_EXPR) feat["i64shift"]++;
                }
                continue;
            }
            if (!is_gimple_call(st)) continue;
            if (gimple_call_internal_p(st)) {
                if (gimple_call_internal_fn(st) == IFN_VA_ARG) feat["va_arg"]++;
                continue;
            }
            tree callee = gimple_call_fndecl(st);
            if (callee && fndecl_built_in_p(callee)) {
                if (fndecl_built_in_p(callee, BUILT_IN_VA_START)) feat["va_start"]++;
                else if (fndecl_built_in_p(callee, BUILT_IN_NORMAL)) fprintf(out, "M\t%s\t%s\n", me, asmname(callee));
                continue;
            }
            tree ft = gimple_call_fntype(st);
            std::string as;
            unsigned n = gimple_call_num_args(st);
            tree rty = gimple_call_return_type(as_a<gcall *>(st));
            if (rcls(rty) == 'S') as += 'R';
            for (unsigned k = 0; k < n; k++) as += cls(TREE_TYPE(gimple_call_arg(st, k)));
            int def = 0;
            if (callee) { cgraph_node *cn = cgraph_node::get(callee); def = cn && cn->definition ? 1 : 0; }
            fprintf(out, "C\t%s\t%s\t%c\t%s\t%d\t%d\t%d\n", me, callee ? asmname(callee) : "*", rcls(rty),
                    as.empty() ? "-" : as.c_str(), nproto(ft), variadic(ft) ? 1 : 0, def);
        }
    }
    for (auto &kv : feat) fprintf(out, "F\t%s\t%s\t%d\n", me, kv.first.c_str(), kv.second);
}

static std::string qname(tree t) {
    tree n = TYPE_NAME(t);
    if (!n) return "";
    tree id = TREE_CODE(n) == TYPE_DECL ? DECL_NAME(n) : n;
    if (!id || TREE_CODE(id) != IDENTIFIER_NODE) return "";
    std::string s = IDENTIFIER_POINTER(id);
    if (s.find("._anon") != std::string::npos || s.find("<anon") != std::string::npos || s.rfind("__anon", 0) == 0) return "";
    tree ctx = TREE_CODE(n) == TYPE_DECL ? DECL_CONTEXT(n) : NULL_TREE;
    while (ctx && TREE_CODE(ctx) != TRANSLATION_UNIT_DECL) {
        if (TREE_CODE(ctx) == NAMESPACE_DECL) { if (DECL_NAME(ctx)) s = std::string(IDENTIFIER_POINTER(DECL_NAME(ctx))) + "::" + s; ctx = DECL_CONTEXT(ctx); }
        else if (TYPE_P(ctx)) { std::string p = qname(ctx); if (p.empty()) return ""; return p + "::" + s; }
        else if (TREE_CODE(ctx) == FUNCTION_DECL) return "";   /* function-local class */
        else break;
    }
    return s;
}
static char fkind(tree t) {
    if (!t) return '?';
    switch (TREE_CODE(t)) {
    case ENUMERAL_TYPE: return 'e';
    case POINTER_TYPE: case REFERENCE_TYPE: return 'p';
    case RECORD_TYPE: case UNION_TYPE: return 'r';
    case ARRAY_TYPE: return 'y';
    case OFFSET_TYPE: return 'm';
    case REAL_TYPE: return int_size_in_bytes(t) == 4 ? 'f' : 'd';
    case INTEGER_TYPE: case BOOLEAN_TYPE: return int_size_in_bytes(t) > 4 ? 'l' : 'i';
    default: return '?';
    }
}
static void on_type(void *gcc_data, void *) {
    tree t = (tree)gcc_data;
    if (!out || !t || !TYPE_P(t)) return;
    if (TREE_CODE(t) == ENUMERAL_TYPE && COMPLETE_TYPE_P(t)) {
        std::string nm = qname(t);
        HOST_WIDE_INT lo = 0, hi = 0; bool first = true;
        for (tree v = TYPE_VALUES(t); v; v = TREE_CHAIN(v)) {
            tree val = TREE_VALUE(v);
            if (TREE_CODE(val) == CONST_DECL) val = DECL_INITIAL(val);
            if (!val || TREE_CODE(val) != INTEGER_CST || !tree_fits_shwi_p(val)) continue;
            HOST_WIDE_INT x = tree_to_shwi(val);
            if (first || x < lo) lo = x;
            if (first || x > hi) hi = x;
            first = false;
        }
        fprintf(out, "E\t%s\t%d\t%ld\t%ld\n", nm.empty() ? "-" : nm.c_str(), (int)int_size_in_bytes(t), (long)lo, (long)hi);
        return;
    }
    if (!RECORD_OR_UNION_TYPE_P(t) || !COMPLETE_TYPE_P(t)) return;
    if (!TYPE_SIZE(t) || TREE_CODE(TYPE_SIZE(t)) != INTEGER_CST) return;   /* template pattern / dependent type */
    std::string nm = qname(t);
    if (nm.empty()) return;
    std::string fs;
    for (tree f = TYPE_FIELDS(t); f; f = DECL_CHAIN(f)) {
        if (TREE_CODE(f) != FIELD_DECL) continue;
        if (!DECL_FIELD_OFFSET(f) || !DECL_FIELD_BIT_OFFSET(f)) continue;
        const char *fn = DECL_NAME(f) ? IDENTIFIER_POINTER(DECL_NAME(f)) : "_";
        long off = tree_fits_shwi_p(bit_position(f)) ? (long)int_bit_position(f) : -1;
        long sz = DECL_SIZE(f) && tree_fits_shwi_p(DECL_SIZE(f)) ? (long)tree_to_shwi(DECL_SIZE(f)) : -1;
        char buf[512];
        snprintf(buf, sizeof buf, "%s%s:%ld:%ld:%c%s", fs.empty() ? "" : ",", fn, off, sz, fkind(TREE_TYPE(f)),
                 DECL_BIT_FIELD_TYPE(f) ? ":B" : "");
        fs += buf;
    }
    fprintf(out, "T\t%s\t%ld\t%d\t%s\n", nm.c_str(), (long)int_size_in_bytes(t), (int)TYPE_ALIGN(t), fs.empty() ? "-" : fs.c_str());
}

int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    for (int i = 0; i < info->argc; i++)
        if (!strcmp(info->argv[i].key, "out") && info->argv[i].value) out = fopen(info->argv[i].value, "w");
    if (!out) return 1;
    register_callback(info->base_name, PLUGIN_ALL_PASSES_START, on_function, NULL);
    register_callback(info->base_name, PLUGIN_FINISH_TYPE, on_type, NULL);
    return 0;
}
