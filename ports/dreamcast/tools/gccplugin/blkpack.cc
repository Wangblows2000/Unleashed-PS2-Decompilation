/* GCC plugin: blocks of a function that play never runs go behind the ones it runs (docs/BUILD_PERF.md "Rare blocks").
 * The game's translated code is full of branches no frame takes; they sat between the hot blocks and filled half of
 * every instruction-cache line. The list (src/mem/blocks.txt, written by tools/prof/blocks.py from traces) names the
 * blocks that ran, per function: "<name in nm> <blocks> <crc of the flow graph> <hex bitmap, bit n = block n> [<bitmap>]".
 * The second bitmap: blocks that run in few of the function's calls; they go between the others and the ones that never ran.
 * A function whose graph no longer matches its line keeps GCC's order.
 * "<name in nm> 0 0 0" (blocks.py --open): order unchanged. The object gets the block addresses of every function on the list in a
 * section that is never loaded, .debug_blk: u32 function, u32 crc, uleb blocks, name\0, (uleb block + 1, uleb offset)..., 0.
 * -fplugin-arg-blkpack-calls (tools/prof/blklines.py, for blkcheck.py): and the registers of every call and return, .debug_cal: u32 instruction, u32 registers
 * (bit n = rn, bit 16 + n = frn): those a call passes values in, with bit 31 those the function's result is in.
 * Layout only: the pass runs after register allocation, instruction selection and the last scheduling pass, moves whole
 * blocks as GCC's own bb-reorder does (cfglayout), and leaves every instruction except the branches between blocks. */
#include "gcc-plugin.h"
#include "plugin-version.h"
#include "tree.h"
#include "rtl.h"
#include "target.h"
#include "function.h"
#include "tree-pass.h"
#include "context.h"
#include "basic-block.h"
#include "cfgrtl.h"
#include "stringpool.h"
#include "output.h"
#include "memmodel.h"
#include "insn-config.h"
#include "recog.h"
#include "emit-rtl.h"
#include "diagnostic-core.h"
#include <map>
#include <string>
#include <vector>
int plugin_is_GPL_compatible;
struct entry { int n; unsigned crc; std::string bits, few; };
static std::multimap<std::string, entry> list;   /* static functions of two files may share a name: the crc tells them apart */
static struct { bool on; int n; unsigned crc; std::string name; std::vector<int> at; std::map<int, int> was; } rec;   /* block addresses of this function; was: its blocks' numbers before they were moved */
static int serial;
static bool calls;
static struct { int serial; std::vector<unsigned> of; } cal;
static void bit(unsigned r, unsigned end, unsigned *m) {
    for (; r < end; r++) if (r < 16) *m |= 1u << r; else if (r >= FIRST_FP_REG && r < FIRST_FP_REG + 12) *m |= 1u << (16 + r - FIRST_FP_REG);
}
static void result(rtx r, void *m) { if (REG_P(r)) bit(REGNO(r), END_REGNO(r), (unsigned *)m); }
static void passes(FILE *f, rtx_insn *i) {   /* what the compiler itself holds for the arguments of this call, for the result of this function */
    unsigned m = 0;
    if (CALL_P(i)) {
        for (rtx l = CALL_INSN_FUNCTION_USAGE(i); l; l = XEXP(l, 1))
            if (GET_CODE(XEXP(l, 0)) == USE && REG_P(XEXP(XEXP(l, 0), 0))) bit(REGNO(XEXP(XEXP(l, 0), 0)), END_REGNO(XEXP(XEXP(l, 0), 0)), &m);
    } else if (JUMP_P(i) && returnjump_p(i)) { diddle_return_value(result, &m); m |= 1u << 31; }
    else return;
    fprintf(f, ".Lcal%d_%d:\n", cal.serial, (int)cal.of.size()); cal.of.push_back(m);
}
static bool ran(const std::string &h, int i) {
    size_t k = i >> 2;
    if (k >= h.size()) return false;
    char c = h[h.size() - 1 - k];
    return ((c <= '9' ? c - '0' : c - 'a' + 10) >> (i & 3)) & 1;
}
static unsigned add(unsigned c, unsigned v) {
    for (int i = 0; i < 4; i++, v >>= 8) c = (c ^ (v & 255)) * 16777619u;
    return c;
}
static unsigned graph_crc() {
    unsigned c = 2166136261u;
    basic_block b; edge e; edge_iterator ei;
    FOR_EACH_BB_FN(b, cfun) {
        c = add(c, b->index);
        FOR_EACH_EDGE(e, ei, b->succs) c = add(c, e->dest->index * 2 + 1);
    }
    return c;
}
static int bytes(basic_block b) {   /* a lower bound: 2 a real instruction */
    int n = 0; rtx_insn *i;
    FOR_BB_INSNS(b, i) if (NONDEBUG_INSN_P(i) && GET_CODE(PATTERN(i)) != USE && GET_CODE(PATTERN(i)) != CLOBBER) n += 2;
    return n;
}
static bool plain() {   /* no asm goto, no landing pads, one section */
    basic_block b; edge e; edge_iterator ei;
    if (crtl->has_bb_partition) return false;
    FOR_EACH_BB_FN(b, cfun) {
        if (JUMP_P(BB_END(b)) && asm_noperands(PATTERN(BB_END(b))) >= 0) return false;
        FOR_EACH_EDGE(e, ei, b->succs) if (e->flags & EDGE_ABNORMAL && e->flags & EDGE_EH) return false;
    }
    return true;
}
static void note(FILE *f, rtx_insn *i) {   /* final() shows every insn here; labels in the assembler text only */
    if (rec.on && calls) passes(f, i);
    if (!rec.on || !NOTE_P(i) || NOTE_KIND(i) != NOTE_INSN_BASIC_BLOCK) return;
    fprintf(f, ".Lblk%d_%d:\n", serial, (int)rec.at.size());
    int k = NOTE_BASIC_BLOCK(i)->index;
    if (!rec.was.empty()) { auto w = rec.was.find(k); k = w == rec.was.end() ? rec.n : w->second; }   /* rec.n: a jump the move needed */
    rec.at.push_back(k);
}
static void done(void *, void *) {   /* PLUGIN_ALL_PASSES_END: the function's text is written */
    if (!rec.on || rec.at.empty()) { rec.on = false; return; }
    FILE *f = asm_out_file; const char *n = rec.name.c_str();
    fprintf(f, "\t.pushsection .debug_blk,\"\",@progbits\n\t.ualong %s, 0x%x\n\t.uleb128 %d\n\t.asciz \"%s\"\n", n, rec.crc, rec.n, n);
    for (size_t i = 0; i < rec.at.size(); i++) fprintf(f, "\t.uleb128 %d, .Lblk%d_%d-.Lblk%d_0\n", rec.at[i] + 1, serial, (int)i, serial);
    fprintf(f, "\t.uleb128 0\n\t.popsection\n");
    if (!cal.of.empty()) {
        fprintf(f, "\t.pushsection .debug_cal,\"\",@progbits\n");
        for (size_t i = 0; i < cal.of.size(); i++) fprintf(f, "\t.ualong .Lcal%d_%d, 0x%x\n", cal.serial, (int)i, cal.of[i]);
        fprintf(f, "\t.popsection\n"); cal.serial++; cal.of.clear();
    }
    serial++; rec.on = false;
}
static unsigned pack() {
    const char *a = IDENTIFIER_POINTER(DECL_ASSEMBLER_NAME(current_function_decl));
    std::string name = *a == '*' ? a + 1 : std::string("_") + a;
    auto r = list.equal_range(name);
    rec.on = false;
    if (r.first == r.second) return 0;
    int n = n_basic_blocks_for_fn(cfun); unsigned crc = graph_crc(); const entry *x = NULL;
    for (auto i = r.first; i != r.second; ++i) {
        if (i->second.n == n && i->second.crc == crc) x = &i->second;
    }
    rec.on = true; rec.n = n; rec.crc = crc; rec.name = name; rec.at.clear(); rec.was.clear(); cal.of.clear();
    if (!x || !plain()) return 0;
    std::vector<basic_block> hot, few, cold, run;
    basic_block b, first = ENTRY_BLOCK_PTR_FOR_FN(cfun)->next_bb;
    cfg_layout_initialize(0);
    /* a run of rare blocks under 8 bytes stays: the way there and back costs as much as it frees */
    int len = 0;
    auto flush = [&](bool last) {
        if (len < 8 && !last) hot.insert(hot.end(), run.begin(), run.end());
        else for (basic_block c : run) (ran(x->bits, c->index) ? few : cold).push_back(c);
        run.clear(); len = 0;
    };
    FOR_EACH_BB_FN(b, cfun)
        if (b == first || (ran(x->bits, b->index) && !ran(x->few, b->index))) { flush(false); hot.push_back(b); }
        else { run.push_back(b); len += bytes(b); }
    flush(true);
    hot.insert(hot.end(), few.begin(), few.end());
    hot.insert(hot.end(), cold.begin(), cold.end());
    for (size_t i = 0; i < hot.size(); i++) hot[i]->aux = i + 1 < hot.size() ? hot[i + 1] : NULL;
    std::map<basic_block, int> num;
    for (basic_block c : hot) num[c] = c->index;
    cfg_layout_finalize();   /* numbers them anew */
    FOR_EACH_BB_FN(b, cfun) if (num.count(b)) rec.was[b->index] = num[b];
    return 0;
}
static const pass_data pd = {RTL_PASS, "blkpack", OPTGROUP_NONE, TV_NONE, 0, 0, 0, 0, 0};
struct blkpack : rtl_opt_pass {
    blkpack() : rtl_opt_pass(pd, g) {}
    unsigned execute(function *) final override { return pack(); }
};
/* Short constants without a literal pool word: `mov.w lit,rN` (2 bytes + a 2 byte word, a data-cache line of its own beside the code) becomes
 * mov #k,rN + one of add rN,rN / shll2 / shll8 / shll16 / extu.b / extu.w (4 bytes; none of them touches T). Before sched2, which
 * then places the two; same register, same value. */
static bool two_step(HOST_WIDE_INT v, HOST_WIDE_INT &k, int &op) {   /* op: shift count, or -1 extu.b, -2 extu.w */
    static const int sh[] = {1, 2, 8, 16};
    if (v >= -128 && v <= 127) return false;                         /* one mov */
    for (int n : sh) { k = v >> n; if (k >= -128 && k <= 127 && k * (HOST_WIDE_INT_1 << n) == v) { op = n; return true; } }
    if (v >= 128 && v <= 255) { k = v - 256; op = -1; return true; }
    if (v >= 0xFF80 && v <= 0xFFFF) { k = v - 65536; op = -2; return true; }
    return false;
}
static unsigned short_constants() {
    basic_block b; rtx_insn *i, *nx;
    FOR_EACH_BB_FN(b, cfun) FOR_BB_INSNS_SAFE(b, i, nx) {
        if (!NONJUMP_INSN_P(i) || RTX_FRAME_RELATED_P(i)) continue;
        rtx s = PATTERN(i);
        if (GET_CODE(s) != SET || !REG_P(SET_DEST(s)) || !CONST_INT_P(SET_SRC(s)) || REGNO(SET_DEST(s)) > 14) continue;
        machine_mode m = GET_MODE(SET_DEST(s)); HOST_WIDE_INT k; int op;
        if ((m != SImode && m != HImode) || !two_step(INTVAL(SET_SRC(s)), k, op)) continue;
        rtx r = gen_rtx_REG(SImode, REGNO(SET_DEST(s)));
        rtx x = op > 0 ? gen_rtx_ASHIFT(SImode, r, GEN_INT(op)) : gen_rtx_ZERO_EXTEND(SImode, gen_rtx_REG(op == -1 ? QImode : HImode, REGNO(r)));
        start_sequence();
        rtx_insn *a = emit_insn(gen_rtx_SET(r, GEN_INT(k))), *c = emit_insn(gen_rtx_SET(copy_rtx(r), x));
        bool ok = recog_memoized(a) >= 0 && recog_memoized(c) >= 0;
        rtx_insn *q = get_insns(); end_sequence();
        if (!ok) continue;
        emit_insn_before_setloc(q, i, INSN_LOCATION(i)); delete_insn(i);
    }
    return 0;
}
static const pass_data pds = {RTL_PASS, "shortconst", OPTGROUP_NONE, TV_NONE, 0, 0, 0, 0, TODO_df_finish};
struct shortconst : rtl_opt_pass {
    shortconst() : rtl_opt_pass(pds, g) {}
    unsigned execute(function *) final override { return short_constants(); }
};
int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    for (int i = 0; i < info->argc; i++) {
        if (!strcmp(info->argv[i].key, "calls")) calls = true;
        if (strcmp(info->argv[i].key, "list")) continue;
        FILE *f = fopen(info->argv[i].value, "r");
        if (!f) { fprintf(stderr, "blkpack: cannot read %s\n", info->argv[i].value); return 1; }
        char *l = NULL; size_t cap = 0;
        while (getline(&l, &cap, f) > 0) {
            char *n = strtok(l, " \n"), *k = strtok(NULL, " \n"), *c = strtok(NULL, " \n"), *h = strtok(NULL, " \n"), *w = strtok(NULL, " \n");
            if (n && *n != '#' && h) list.insert({n, entry{atoi(k), (unsigned)strtoul(c, NULL, 16), h, w ? w : ""}});
        }
        free(l); fclose(f);
    }
    register_pass_info rp; rp.pass = new blkpack; rp.reference_pass_name = "sched2"; rp.ref_pass_instance_number = 1; rp.pos_op = PASS_POS_INSERT_AFTER;
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &rp);
    register_pass_info rs; rs.pass = new shortconst; rs.reference_pass_name = "sched2"; rs.ref_pass_instance_number = 1; rs.pos_op = PASS_POS_INSERT_BEFORE;
    register_callback(info->base_name, PLUGIN_PASS_MANAGER_SETUP, NULL, &rs);
    if (!targetm.asm_out.unwind_emit) {   /* unused on SH; needed for the block addresses only */
        targetm.asm_out.unwind_emit = note;
        register_callback(info->base_name, PLUGIN_ALL_PASSES_END, done, NULL);
    }
    return 0;
}
