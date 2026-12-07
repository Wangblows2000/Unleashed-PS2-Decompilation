/* Dev tool (make DBGRING=1): ring of the last 96 virtual calls made by an instrumented translated unit (manual
 * debug builds only, see HANDOFF), printed when a null computed call is reported (mips_resolve hook). */
#ifdef DC_DBGRING
#include <stdint.h>
#include <stdio.h>
#include <kos/dbgio.h>
static struct { int tag, post; uint32_t s1, x; uint64_t s2; } ring[96];
static unsigned ri;
void dbgE48(int tag, uint32_t s1, uint32_t x, uint64_t s2, int post) {
    unsigned k = ri++ % 96; ring[k].tag = tag; ring[k].post = post; ring[k].s1 = s1; ring[k].x = x; ring[k].s2 = s2;
}
void dc_null_call_hook(uint32_t r9) {
    (void)r9;
    for (unsigned i = ri > 96 ? ri - 96 : 0; i < ri; i++) {
        char b[120]; unsigned k = i % 96;
        snprintf(b, sizeof b, "RING %u L%d %s s1 %08lx %s %08lx s2 %08lx:%08lx\n", i, ring[k].tag, ring[k].post ? "post" : "pre ",
                 (unsigned long)ring[k].s1, ring[k].post ? "v0" : "tg", (unsigned long)ring[k].x,
                 (unsigned long)(ring[k].s2 >> 32), (unsigned long)ring[k].s2);
        dbgio_write_str(b);
    }
}
#endif
