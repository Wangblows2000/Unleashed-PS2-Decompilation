#!/usr/bin/env python3
"""Write the layout-fidelity patches (docs/ABI_AUDIT.md section 12) against the CURRENT lead files:
  layout_forcebin.patch  src/game/force_bin.txt += build-abi/layout_forcebin.txt rows not already listed
  abi_b8_forcebin.patch  then += build-abi/heap_forcebin.txt rows (heap allocation sizes, section 13); applies after
                         layout_forcebin.patch
  layout_check.patch     tools/gccplugin/mwret.cc: GIMPLE pass after "optimized" that reports (stderr, `mwret-layout:`)
                         every constant-size mem* call / constant-offset access reaching past a GCC local aggregate
                         (the 0x504B80 class: MW gives each aggregate local a 16-byte slot, GCC packs it);
                         plus locals smaller than what the ORIGINAL callee writes through that argument
                         (src/game/layout_extent.txt, new: from build-abi/layout_extent.txt, $MWRET_LAYOUT_EXT);
                         tools/gamelink.py: sets MWRET_LAYOUT_EXT, prints those lines after a decomp compile and keeps
                         them in <obj>.layout.
usage: python3 tools/audit/layout_patch.py   (after tools/audit/layout_audit.py)"""
import os, sys, difflib
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
ABI = os.path.join(PORT, 'build-abi'); OUT = os.path.join(HERE, 'patches')


def rep(s, a, b):
    if s.count(a) != 1: raise SystemExit(f'layout_patch: anchor found {s.count(a)}x: {a[:80]!r}')
    return s.replace(a, b)


CHECK = r'''/* Layout check (docs/ABI_AUDIT.md section 12). Decomp sources redeclare layouts per file; MW gives every aggregate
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
'''


def mwret(s):
    s = rep(s, '#include "real.h"\n', '#include "real.h"\n#include "tree-pass.h"\n#include "context.h"\n#include "basic-block.h"\n'
            '#include "tree-ssa-alias.h"\n#include "internal-fn.h"\n#include "gimple-expr.h"\n#include "gimple.h"\n'
            '#include "gimple-iterator.h"\n#include "gimple-ssa.h"\n#include "stringpool.h"\n#include <string>\n#include <map>\n#include <vector>\n')
    s = rep(s, 'int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {', CHECK
            + 'int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {')
    s = rep(s, '''    register_callback(info->base_name, PLUGIN_FINISH_DECL, mw_align_decl, NULL);
    return 0;''', '''    register_callback(info->base_name, PLUGIN_FINISH_DECL, mw_align_decl, NULL);
    static struct register_pass_info lc_rp;   /* layout check (diagnostic only) */
    lc_rp.pass = new lc_pass(g); lc_rp.reference_pass_name = "optimized"; lc_rp.ref_pass_instance_number = 1;
    lc_rp.pos_op = PASS_POS_INSERT_AFTER;
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &lc_rp);
    return 0;''')
    return s


def gamelink(s):
    s = rep(s, '''COMMON_WRAP = os.path.join(PORT, 'src', 'game', 'include', 'common.h')
''', '''COMMON_WRAP = os.path.join(PORT, 'src', 'game', 'include', 'common.h')
os.environ.setdefault('MWRET_LAYOUT_EXT', os.path.join(PORT, 'src', 'game', 'layout_extent.txt'))   # mwret layout check (ABI audit 12)
''')
    a = '''            open(fail, 'w').write(key + '\\n' + err); return None, err
'''
    if a not in s:   # pre-.fail-cache gamelink
        a = '''            return None, (el[0].split('error:', 1)[1].strip() if el else (r.stderr.strip().splitlines() or ['error'])[-1])
'''
    s = rep(s, a, a + '''        lw = [l for l in r.stderr.splitlines() if l.startswith('mwret-layout:')]   # write past a GCC local (docs/ABI_AUDIT.md 12)
        if lw: print('\\n'.join(lw), flush=True)
        if lw or os.path.exists(obj + '.layout'): open(obj + '.layout', 'w').write(''.join(l + '\\n' for l in lw))
''')
    return s


def diff(rel, old, new):
    return ''.join(difflib.unified_diff(old.splitlines(True), new.splitlines(True), 'a/ports/dreamcast/' + rel, 'b/ports/dreamcast/' + rel))


def main():
    os.makedirs(OUT, exist_ok=True)
    d = ''
    for rel, fn in (('tools/gccplugin/mwret.cc', mwret), ('tools/gamelink.py', gamelink)):
        old = open(os.path.join(PORT, rel)).read()
        d += diff(rel, old, fn(old))
    ext = os.path.join(ABI, 'layout_extent.txt')   # new file src/game/layout_extent.txt (callee write extents)
    if os.path.exists(ext):
        new = open(ext).read().splitlines(True)
        d += ''.join(difflib.unified_diff([], new, '/dev/null', 'b/ports/dreamcast/src/game/layout_extent.txt'))
    open(os.path.join(OUT, 'layout_check.patch'), 'w').write(d)
    fbp = os.path.join(PORT, 'src', 'game', 'force_bin.txt'); old = open(fbp).read().splitlines(True)
    have = {l.split()[0].upper() for l in old if l.strip() and not l.startswith('#')}
    src = os.path.join(ABI, 'layout_forcebin.txt')
    add = [l for l in open(src) if l.startswith('#') or (l.split() and l.split()[0] not in have)] if os.path.exists(src) else []
    n = sum(1 for l in add if not l.startswith('#'))
    if n: open(os.path.join(OUT, 'layout_forcebin.patch'), 'w').write(diff('src/game/force_bin.txt', ''.join(old), ''.join(old + add)))
    # abi_b8_forcebin.patch: heap rows (build-abi/heap_forcebin.txt), against force_bin.txt with layout_forcebin applied (b7)
    base = old + (add if n else [])   # layout_forcebin already integrated: the current file is the b7 state
    have = {l.split()[0].upper() for l in base if l.strip() and not l.startswith('#')}
    hsrc = os.path.join(ABI, 'heap_forcebin.txt')
    hadd = [l for l in open(hsrc) if l.startswith('#') or (l.split() and l.split()[0] not in have)] if os.path.exists(hsrc) else []
    nh = sum(1 for l in hadd if not l.startswith('#'))
    pb8 = os.path.join(OUT, 'abi_b8_forcebin.patch')
    if nh: open(pb8, 'w').write(diff('src/game/force_bin.txt', ''.join(base), ''.join(base + hadd)))
    elif os.path.exists(pb8): os.remove(pb8)
    print(f'layout_check.patch: mwret.cc + gamelink.py + src/game/layout_extent.txt; layout_forcebin.patch: +{n} addresses; '
          f'abi_b8_forcebin.patch: +{nh} (heap, after layout_forcebin)')


if __name__ == '__main__':
    main()
