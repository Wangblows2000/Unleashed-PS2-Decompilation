/* Layout-fidelity audit plugin (tools/audit/layout_sweep.py, docs/ABI_AUDIT.md section 12). Loaded next to the build's
 * mwret.so on the exact decomp compile command (-Os, -S -o /dev/null). A GIMPLE pass right after "optimized" (the
 * code GCC is about to expand, so dead accesses are gone as in MW's output) writes, per function, every memory access
 * whose address is a known base plus a CONSTANT byte offset:
 *   D <fn> <ret> <params>                       ret/param classes as abidump.cc (R = hidden aggregate result first)
 *   A <fn> <base> <id> <off> <size> <r|w> <flags>  base: p = pointer value of parameter <id> (DECL_ARGUMENTS index),
 *                                                 P = parameter object (aggregate parm), r = <retval> object,
 *                                                 l = local variable <id>, g = global <id> (assembler name),
 *                                                 a = absolute address (<id> = 0, off = address)
 *                                                 flags: i = from an inlined body, B = bit-field, c = aggregate copy
 *   K <fn> <callee> <arg> <base> <id> <off> <size|->   memset/memcpy/memmove (builtin or the SLUS aliases
 *                                                 func_0067ECC8 / func_0067EB10 / func_0067EBC0): destination (arg 0)
 *                                                 and source (arg 1) bases, constant size (arg 2)
 *   L <fn> <name> <size> <align>                  local aggregate / array variables (bytes, bits)
 *   E <fn> <callee> <gpr> <base> <id> <off>         a base address passed to a (non-builtin) call in MW argument GPR
 *                                                 <gpr> (a0 = 0; hidden aggregate result counted; floats skipped);
 *                                                 gpr 0 also names the object a call's aggregate result is stored in
 *   H <fn> <id> <callee> <size>                   heap allocation (operator new / new[], or a name listed in the file
 *                                                 $MEMDUMP_ALLOC: game allocators); its result is base h <id>.
 *                                                 size: c<N> constant, m<M>+<B> = n*M + B, ? = other
 *   N <fn> <callee> <gpr> <value>                 integer constant passed to a (non-builtin) call in MW argument GPR
 *   T <fn> <record> <field>                       a named field the function accesses (COMPONENT_REF; anonymous union /
 *                                                 struct members under their owner; section 14 record-layout audit)
 *   U <fn> <record>                               a whole record accessed (aggregate copy / clear)
 * Offsets / sizes in bytes. Pointers are followed through SSA copies, conversions, POINTER_PLUS by constants,
 * ADDR_EXPR of constant-offset references and PHIs whose arguments agree. */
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
#include "gimple-ssa.h"
#include "tree-phinodes.h"
#include "ssa-iterators.h"
#include "stringpool.h"
#include "stor-layout.h"
#include "cgraph.h"
#include <string>
#include <map>
#include <set>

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

struct Base { char k = 0; std::string id; long off = 0; };
static std::map<tree, Base> memo;
static std::set<tree> busy;
static std::map<tree, int> parm_ix;
static std::map<tree, std::string> local_id;
static std::map<std::string, int> alloc_kind;   /* $MEMDUMP_ALLOC: name [mul] (mul = calloc: size = a0 * a1) */
static std::map<gimple *, int> alloc_ids;
static const char *cur_fn;

static std::string var_id(tree v) {
    auto it = local_id.find(v);
    if (it != local_id.end()) return it->second;
    char buf[64];
    snprintf(buf, sizeof buf, "%s.%u", DECL_NAME(v) ? IDENTIFIER_POINTER(DECL_NAME(v)) : "tmp", DECL_UID(v));
    return local_id[v] = buf;
}

static bool cst(tree t, long *v) {
    if (!t || TREE_CODE(t) != INTEGER_CST) return false;
    *v = (long)wi::to_wide(t).to_shwi();   /* sizetype offsets: sign-extended */
    return true;
}

static Base addr_of(tree ref);

static void alloc_load() {
    static bool done;
    if (done) return;
    done = true;
    const char *p = getenv("MEMDUMP_ALLOC");
    FILE *f = p ? fopen(p, "r") : NULL;
    char ln[512], nm[400], k[16];
    while (f && fgets(ln, sizeof ln, f)) {
        if (ln[0] == '#') continue;
        int n = sscanf(ln, "%399s %15s", nm, k);
        if (n >= 1) alloc_kind[nm] = (n == 2 && !strcmp(k, "mul")) ? 2 : 1;
    }
    if (f) fclose(f);
}
static int alloc_call(gimple *st) {   /* 0 no, 1 size = arg 0, 2 size = arg 0 * arg 1 */
    if (!is_gimple_call(st) || gimple_call_internal_p(st) || gimple_call_num_args(st) < 1) return 0;
    tree fd = gimple_call_fndecl(st);
    if (!fd) return 0;
    alloc_load();
    auto it = alloc_kind.find(asmname(fd));
    if (it != alloc_kind.end()) return gimple_call_num_args(st) >= (unsigned)it->second ? it->second : 0;
    if (DECL_IS_OPERATOR_NEW_P(fd) && (gimple_call_num_args(st) == 1 || strstr(asmname(fd), "align_val_t"))) return 1;
    return 0;
}
static std::string lin_size(tree t, int depth) {   /* size operand -> c<N> | m<M>+<B> | ? */
    long v, w;
    char buf[64];
    if (cst(t, &v)) { snprintf(buf, sizeof buf, "c%ld", v); return buf; }
    if (!t || TREE_CODE(t) != SSA_NAME || SSA_NAME_IS_DEFAULT_DEF(t) || depth > 4) return "?";
    gimple *d = SSA_NAME_DEF_STMT(t);
    if (!is_gimple_assign(d)) return "?";
    enum tree_code c = gimple_assign_rhs_code(d);
    if (CONVERT_EXPR_CODE_P(c) || c == SSA_NAME) return lin_size(gimple_assign_rhs1(d), depth + 1);
    if (c == MULT_EXPR && cst(gimple_assign_rhs2(d), &v)) { snprintf(buf, sizeof buf, "m%ld+0", v); return buf; }
    if (c == LSHIFT_EXPR && cst(gimple_assign_rhs2(d), &v) && v >= 0 && v < 31) { snprintf(buf, sizeof buf, "m%ld+0", 1L << v); return buf; }
    if (c == PLUS_EXPR && cst(gimple_assign_rhs2(d), &w)) {
        std::string a = lin_size(gimple_assign_rhs1(d), depth + 1);
        long m, b;
        if (sscanf(a.c_str(), "m%ld+%ld", &m, &b) == 2) { snprintf(buf, sizeof buf, "m%ld+%ld", m, b + w); return buf; }
    }
    return "?";
}
static int alloc_id(gimple *st) {   /* numbers allocation calls per function; writes the H record once */
    auto it = alloc_ids.find(st);
    if (it != alloc_ids.end()) return it->second;
    int id = (int)alloc_ids.size();
    alloc_ids[st] = id;
    int k = alloc_call(st);
    std::string sz = lin_size(gimple_call_arg(st, 0), 0);
    if (k == 2) {
        long a, b;
        if (cst(gimple_call_arg(st, 0), &a) && cst(gimple_call_arg(st, 1), &b)) { char buf[48]; snprintf(buf, sizeof buf, "c%ld", a * b); sz = buf; }
        else sz = "?";
    }
    fprintf(out, "H\t%s\t%d\t%s\t%s\n", cur_fn, id, asmname(gimple_call_fndecl(st)), sz.c_str());
    return id;
}

static Base ptr_value(tree t) {   /* t: pointer-valued operand -> base + offset */
    Base none;
    if (!t) return none;
    STRIP_NOPS(t);
    long v;
    if (TREE_CODE(t) == INTEGER_CST) { if (cst(t, &v)) { Base b; b.k = 'a'; b.id = "0"; b.off = v; return b; } return none; }
    if (TREE_CODE(t) == ADDR_EXPR) return addr_of(TREE_OPERAND(t, 0));
    if (TREE_CODE(t) != SSA_NAME) return none;
    auto it = memo.find(t);
    if (it != memo.end()) return it->second;
    if (busy.count(t)) return none;
    busy.insert(t);
    Base r;
    if (SSA_NAME_IS_DEFAULT_DEF(t)) {
        tree var = SSA_NAME_VAR(t);
        if (var && TREE_CODE(var) == PARM_DECL && parm_ix.count(var)) { r.k = 'p'; r.id = std::to_string(parm_ix[var]); }
    } else {
        gimple *d = SSA_NAME_DEF_STMT(t);
        if (is_gimple_assign(d)) {
            enum tree_code c = gimple_assign_rhs_code(d);
            tree a1 = gimple_assign_rhs1(d);
            if (c == POINTER_PLUS_EXPR) {
                Base b = ptr_value(a1);
                if (b.k && cst(gimple_assign_rhs2(d), &v)) { r = b; r.off += v; }
            } else if (c == SSA_NAME || CONVERT_EXPR_CODE_P(c)) {
                tree ty = TREE_TYPE(gimple_assign_lhs(d));
                if (POINTER_TYPE_P(ty) || (INTEGRAL_TYPE_P(ty) && TYPE_PRECISION(ty) >= 32)) r = ptr_value(a1);
            } else if (c == ADDR_EXPR) r = addr_of(TREE_OPERAND(a1, 0));
            else if (c == PLUS_EXPR) {   /* integer address arithmetic: (u32)p + 16 */
                Base b = ptr_value(a1);
                if (b.k && cst(gimple_assign_rhs2(d), &v)) { r = b; r.off += v; }
            } else if (c == INTEGER_CST && cst(a1, &v)) { r.k = 'a'; r.id = "0"; r.off = v; }
        } else if (alloc_call(d)) { r.k = 'h'; r.id = std::to_string(alloc_id(d)); }
        else if (gimple_code(d) == GIMPLE_PHI) {
            gphi *phi = as_a<gphi *>(d);
            bool first = true, ok = true;
            for (unsigned i = 0; i < gimple_phi_num_args(phi) && ok; i++) {
                Base b = ptr_value(gimple_phi_arg_def(phi, i));
                if (!b.k) ok = false;
                else if (first) { r = b; first = false; }
                else if (b.k != r.k || b.id != r.id || b.off != r.off) ok = false;
            }
            if (!ok || first) r = Base();
        }
    }
    busy.erase(t);
    memo[t] = r;
    return r;
}

/* reference expression -> base of the referenced storage + constant byte offset (bitpos/8); size in bits */
static Base ref_base(tree ref, long *bitsize, long *bitpos) {
    Base none;
    poly_int64 bs, bp; tree off = NULL_TREE; machine_mode mode; int uns = 0, rev = 0, vol = 0;
    tree b = get_inner_reference(ref, &bs, &bp, &off, &mode, &uns, &rev, &vol);
    if (off || !bs.is_constant() || !bp.is_constant()) return none;
    *bitsize = bs.to_constant(); *bitpos = bp.to_constant();
    Base r;
    long v;
    if (TREE_CODE(b) == MEM_REF) {
        r = ptr_value(TREE_OPERAND(b, 0));
        if (!r.k || !cst(TREE_OPERAND(b, 1), &v)) return none;
        r.off += v;
    } else if (TREE_CODE(b) == TARGET_MEM_REF) {
        if (TMR_INDEX(b) || TMR_INDEX2(b)) return none;
        r = ptr_value(TMR_BASE(b));
        if (!r.k) return none;
        if (TMR_OFFSET(b)) { if (!cst(TMR_OFFSET(b), &v)) return none; r.off += v; }
    } else if (TREE_CODE(b) == PARM_DECL && parm_ix.count(b)) { r.k = 'P'; r.id = std::to_string(parm_ix[b]); }
    else if (TREE_CODE(b) == RESULT_DECL) { r.k = 'r'; r.id = "0"; }
    else if (TREE_CODE(b) == VAR_DECL) {
        if (TREE_STATIC(b) || DECL_EXTERNAL(b)) { r.k = 'g'; r.id = asmname(b); }
        else { r.k = 'l'; r.id = var_id(b); }
    } else return none;
    r.off += *bitpos / BITS_PER_UNIT;
    return r;
}

static Base addr_of(tree ref) {
    long bs, bp;
    return ref_base(ref, &bs, &bp);
}

static bool is_mem(tree t) {
    if (!t) return false;
    switch (TREE_CODE(t)) {
    case MEM_REF: case TARGET_MEM_REF: case COMPONENT_REF: case ARRAY_REF: case ARRAY_RANGE_REF: case BIT_FIELD_REF:
    case REALPART_EXPR: case IMAGPART_EXPR: case VIEW_CONVERT_EXPR:
        return true;
    case VAR_DECL: case PARM_DECL: case RESULT_DECL:
        return !is_gimple_reg(t);
    default: return false;
    }
}

static bool inlined(gimple *st) {
    for (tree b = gimple_block(st); b && TREE_CODE(b) == BLOCK; b = BLOCK_SUPERCONTEXT(b))
        if (inlined_function_outer_scope_p(b)) return true;
    return false;
}

/* record-layout audit (section 14): which record fields / whole records a function touches */
static std::set<std::string> fld_seen;
static std::string rec_name(tree t) {
    std::string n;
    for (int d = 0; t && d < 8; d++) {
        if (TREE_CODE(t) == RECORD_TYPE || TREE_CODE(t) == UNION_TYPE) {
            tree tn = TYPE_NAME(t);
            if (tn && TREE_CODE(tn) == TYPE_DECL) tn = DECL_NAME(tn);
            if (!tn || TREE_CODE(tn) != IDENTIFIER_NODE || IDENTIFIER_ANON_P(tn)) return n.empty() ? "<anon>" : "<anon>::" + n;
            n = n.empty() ? std::string(IDENTIFIER_POINTER(tn)) : std::string(IDENTIFIER_POINTER(tn)) + "::" + n;
            t = TYPE_CONTEXT(t);
        } else if (t && TREE_CODE(t) == NAMESPACE_DECL && DECL_NAME(t) && !IDENTIFIER_ANON_P(DECL_NAME(t))
                   && strcmp(IDENTIFIER_POINTER(DECL_NAME(t)), "::") && DECL_CONTEXT(t)) {
            n = std::string(IDENTIFIER_POINTER(DECL_NAME(t))) + "::" + n;
            t = DECL_CONTEXT(t);
        } else break;
    }
    return n;
}
static void fields(const char *fn, tree ref) {
    for (tree r = ref; r && (TREE_CODE(r) == COMPONENT_REF || TREE_CODE(r) == ARRAY_REF || TREE_CODE(r) == BIT_FIELD_REF
                             || TREE_CODE(r) == REALPART_EXPR || TREE_CODE(r) == IMAGPART_EXPR || TREE_CODE(r) == VIEW_CONVERT_EXPR);
         r = TREE_OPERAND(r, 0)) {
        if (TREE_CODE(r) != COMPONENT_REF) continue;
        tree f = TREE_OPERAND(r, 1);
        if (TREE_CODE(f) != FIELD_DECL || !DECL_NAME(f)) continue;
        tree o = TREE_OPERAND(r, 0); std::string ctx = rec_name(DECL_CONTEXT(f));
        while (ctx.compare(0, 6, "<anon>") == 0 && TREE_CODE(o) == COMPONENT_REF) {   /* anonymous union / struct: the owner's member */
            ctx = rec_name(DECL_CONTEXT(TREE_OPERAND(o, 1))); o = TREE_OPERAND(o, 0);
        }
        std::string k = std::string("T\t") + fn + "\t" + ctx + "\t" + IDENTIFIER_POINTER(DECL_NAME(f));
        if (fld_seen.insert(k).second) fprintf(out, "%s\n", k.c_str());
    }
    tree ty = TREE_TYPE(ref);
    if (ty && (TREE_CODE(ty) == RECORD_TYPE || TREE_CODE(ty) == UNION_TYPE)) {   /* whole-record access (copy / clear) */
        std::string k = std::string("U\t") + fn + "\t" + rec_name(ty);
        if (fld_seen.insert(k).second) fprintf(out, "%s\n", k.c_str());
    }
}

static void access(const char *fn, tree ref, char rw, gimple *st) {
    fields(fn, ref);
    long bs = 0, bp = 0;
    Base b = ref_base(ref, &bs, &bp);
    if (!b.k || bs <= 0) return;
    std::string fl;
    if (inlined(st)) fl += 'i';
    if (bs % BITS_PER_UNIT || bp % BITS_PER_UNIT) fl += 'B';
    tree ty = TREE_TYPE(ref);
    if (ty && AGGREGATE_TYPE_P(ty)) fl += 'c';
    long lo = b.off, hi = (bp + bs + BITS_PER_UNIT - 1) / BITS_PER_UNIT - bp / BITS_PER_UNIT;
    fprintf(out, "A\t%s\t%c\t%s\t%ld\t%ld\t%c\t%s\n", fn, b.k, b.id.c_str(), lo, hi, rw, fl.empty() ? "-" : fl.c_str());
}

static int memfn(tree callee) {   /* 1 memset, 2 memcpy / memmove (dst, src, n) */
    if (!callee) return 0;
    if (fndecl_built_in_p(callee, BUILT_IN_NORMAL)) {
        switch (DECL_FUNCTION_CODE(callee)) {
        case BUILT_IN_MEMSET: return 1;
        case BUILT_IN_MEMCPY: case BUILT_IN_MEMMOVE: return 2;
        default: return 0;
        }
    }
    const char *n = asmname(callee);
    if (!strcmp(n, "memset") || !strcmp(n, "func_0067ECC8")) return 1;
    if (!strcmp(n, "memcpy") || !strcmp(n, "memmove") || !strcmp(n, "func_0067EB10") || !strcmp(n, "func_0067EBC0")) return 2;
    return 0;
}

static void dump_fn(function *f) {
    tree fn = f->decl;
    const char *me = asmname(fn);
    memo.clear(); busy.clear(); parm_ix.clear(); local_id.clear(); alloc_ids.clear(); fld_seen.clear(); cur_fn = me;
    std::string ps;
    if (aggregate_value_p(TREE_TYPE(TREE_TYPE(fn)), fn) || rcls(TREE_TYPE(TREE_TYPE(fn))) == 'S') ps += 'R';
    int ix = 0;
    for (tree a = DECL_ARGUMENTS(fn); a; a = DECL_CHAIN(a)) { ps += cls(TREE_TYPE(a)); parm_ix[a] = ix++; }
    fprintf(out, "D\t%s\t%c\t%s\n", me, rcls(TREE_TYPE(TREE_TYPE(fn))), ps.empty() ? "-" : ps.c_str());
    unsigned li; tree var;
    FOR_EACH_LOCAL_DECL(f, li, var) {
        if (TREE_CODE(var) != VAR_DECL || TREE_STATIC(var) || DECL_EXTERNAL(var)) continue;
        tree t = TREE_TYPE(var);
        if (!t || !(AGGREGATE_TYPE_P(t) || TREE_CODE(t) == COMPLEX_TYPE || VECTOR_TYPE_P(t))) continue;
        fprintf(out, "L\t%s\t%s\t%ld\t%u\n", me, var_id(var).c_str(), (long)int_size_in_bytes(t), (unsigned)DECL_ALIGN(var));
    }
    basic_block bb;
    FOR_EACH_BB_FN(bb, f) {
        for (gimple_stmt_iterator gsi = gsi_start_bb(bb); !gsi_end_p(gsi); gsi_next(&gsi)) {
            gimple *st = gsi_stmt(gsi);
            if (gimple_clobber_p(st)) continue;   /* end-of-scope marker, not an access */
            if (is_gimple_assign(st)) {
                tree l = gimple_assign_lhs(st);
                if (is_mem(l)) access(me, l, 'w', st);
                if (gimple_assign_single_p(st) && is_mem(gimple_assign_rhs1(st))) access(me, gimple_assign_rhs1(st), 'r', st);
                continue;
            }
            if (!is_gimple_call(st) || gimple_call_internal_p(st)) continue;
            if (alloc_call(st)) alloc_id(st);   /* H record even when the result is unused or not a known pointer */
            tree callee = gimple_call_fndecl(st);
            int mf = memfn(callee);
            if (callee && !mf && !fndecl_built_in_p(callee)) {   /* E: local / argument / global address passed to a call */
                int gpr = rcls(gimple_call_return_type(as_a<gcall *>(st))) == 'S' ? 1 : 0;   /* hidden result first */
                tree lhs = gimple_call_lhs(st);
                if (gpr && lhs && is_mem(lhs)) {   /* the object receiving an aggregate result: MW passes its address in a0 */
                    Base b = addr_of(lhs);
                    if (b.k == 'l' || b.k == 'p' || b.k == 'r' || b.k == 'g' || b.k == 'h')
                        fprintf(out, "E\t%s\t%s\t0\t%c\t%s\t%ld\n", me, asmname(callee), b.k, b.id.c_str(), b.off);
                }
                for (unsigned k = 0; k < gimple_call_num_args(st); k++) {
                    tree a = gimple_call_arg(st, k);
                    char c = cls(TREE_TYPE(a));
                    if (c == 'f') continue;
                    long cv;
                    if (cst(a, &cv) && !POINTER_TYPE_P(TREE_TYPE(a))) fprintf(out, "N\t%s\t%s\t%d\t%ld\n", me, asmname(callee), gpr, cv);
                    else if (POINTER_TYPE_P(TREE_TYPE(a)) || c == 'i') {
                        Base b = ptr_value(a);
                        if (b.k == 'l' || b.k == 'p' || b.k == 'r' || b.k == 'g' || b.k == 'h')
                            fprintf(out, "E\t%s\t%s\t%d\t%c\t%s\t%ld\n", me, asmname(callee), gpr, b.k, b.id.c_str(), b.off);
                    }
                    gpr++;
                }
            }
            if (!mf || gimple_call_num_args(st) < 3) continue;
            long n = 0; bool hasn = cst(gimple_call_arg(st, 2), &n);
            for (int k = 0; k < (mf == 2 ? 2 : 1); k++) {
                Base b = ptr_value(gimple_call_arg(st, k));
                if (!b.k) continue;
                char nb[32]; if (hasn) snprintf(nb, sizeof nb, "%ld", n); else strcpy(nb, "-");
                fprintf(out, "K\t%s\t%s\t%d\t%c\t%s\t%ld\t%s\n", me, asmname(callee), k, b.k, b.id.c_str(), b.off, nb);
            }
        }
    }
}

namespace {
const pass_data md_data = { GIMPLE_PASS, "memdump", OPTGROUP_NONE, TV_NONE, PROP_cfg | PROP_ssa, 0, 0, 0, 0 };
struct md_pass : gimple_opt_pass {
    md_pass(gcc::context *c) : gimple_opt_pass(md_data, c) {}
    unsigned int execute(function *f) final override { if (out) dump_fn(f); return 0; }
    opt_pass *clone() final override { return new md_pass(m_ctxt); }
};
}

int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    for (int i = 0; i < info->argc; i++)
        if (!strcmp(info->argv[i].key, "out") && info->argv[i].value) out = fopen(info->argv[i].value, "w");
    if (!out) return 1;
    static struct register_pass_info rp;
    rp.pass = new md_pass(g);
    rp.reference_pass_name = "optimized";
    rp.ref_pass_instance_number = 1;
    rp.pos_op = PASS_POS_INSERT_AFTER;
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &rp);
    return 0;
}
