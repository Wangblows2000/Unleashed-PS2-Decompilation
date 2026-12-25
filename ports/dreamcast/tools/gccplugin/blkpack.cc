/* GCC plugin: blocks of a function that play never runs go behind the ones it runs (docs/BUILD_PERF.md "Rare blocks").
 * The game's translated code is full of branches no frame takes; they sat between the hot blocks and filled half of
 * every instruction-cache line. The list (src/mem/blocks.txt, written by tools/prof/blocks.py from traces) names the
 * blocks that ran, per function: "<name in nm> <blocks> <crc of the flow graph> <hex bitmap, bit n = block n> [<bitmap>]".
 * The second bitmap: blocks that run in few of the function's calls; they go between the others and the ones that never ran.
 * A function whose graph no longer matches its line keeps GCC's order.
 * "<name in nm> 0 0 0" (blocks.py --open): order unchanged. The object gets the block addresses of every function on the list in a
 * section that is never loaded, .debug_blk: u32 function, u32 crc, uleb blocks, name\0, (uleb block + 1, uleb offset)..., 0.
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
    rec.on = true; rec.n = n; rec.crc = crc; rec.name = name; rec.at.clear(); rec.was.clear();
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
int plugin_init(struct plugin_name_args *info, struct plugin_gcc_version *ver) {
    if (!plugin_default_version_check(ver, &gcc_version)) return 1;
    for (int i = 0; i < info->argc; i++) {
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
    if (!targetm.asm_out.unwind_emit) {   /* unused on SH; needed for the block addresses only */
        targetm.asm_out.unwind_emit = note;
        register_callback(info->base_name, PLUGIN_ALL_PASSES_END, done, NULL);
    }
    return 0;
}
