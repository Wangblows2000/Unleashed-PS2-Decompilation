#!/bin/sh
# __wrap_mutex_unlock (src/platform/dc_ps2k_thread.c) against KOS's mutex_unlock (kernel/thread/mutex.c), host: every holder, count, type,
# priority boost and context leaves the same mutex, the same thread and the same wake calls. BREAK=1: control, must report differences.
cd "$(dirname "$0")/../.." || exit 1
K=${KOS_BASE:-/opt/toolchains/kos}/kernel/thread/mutex.c; T=$(mktemp -d) || exit 1; trap 'rm -rf "$T"' EXIT
sed -n '/^int mutex_unlock(mutex_t \*m) {/,/^}/p' "$K" | sed 's/^int mutex_unlock/static int kos_unlock/; s/genwait_wake_one(m)/wake(m, 0)/' > "$T/kos.h"
sed -n '/^int __wrap_mutex_unlock(mutex_t \*m) {/,/^}/p' src/platform/dc_ps2k_thread.c | sed 's/^int __wrap_mutex_unlock/static int our_unlock/; s/__wrap_genwait_wake_one(m)/wake(m, 1)/; s/__real_mutex_unlock/kos_unlock/' > "$T/our.h"
[ -s "$T/kos.h" ] && [ -s "$T/our.h" ] || { echo "FAIL: function not found"; exit 1; }
[ -z "$BREAK" ] || sed -i 's/m->count == 1/m->count >= 1/' "$T/our.h"
cat > "$T/t.c" <<'C'
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
typedef struct { int prio, real_prio; } kthread_t;
typedef struct { int type; kthread_t *holder; int count; } mutex_t;
#define MUTEX_TYPE_RECURSIVE 3
#define IRQ_THREAD ((kthread_t *)-1)
#define __predict_false(x) (x)
#define __predict_true(x) (x)
static jmp_buf jb; static int inint, wakes, seen_count; static kthread_t *seen_holder, *thd_current;
#define assert(x) do { if (!(x)) longjmp(jb, 1); } while (0)
static int irq_inside_int(void) { return inint; }
static void wake(mutex_t *m, int own) { (void)own; wakes++; seen_count = m->count; seen_holder = m->holder; }
static int n_mutex_wait, pending, polls;
static void dc_ps2k_mutex_unlocked(mutex_t *m) { (void)m; polls++; }
#include "kos.h"
#include "our.h"
static kthread_t th[2];
int main(void) {
    int n = 0, bad = 0;
    for (int cur = 0; cur < 2; cur++) for (int in = 0; in < 2; in++) for (int h = 0; h < 4; h++) for (int c = 0; c < 4; c++) for (int ty = 0; ty < 5; ty++) for (int b = 0; b < 2; b++) {
        struct { mutex_t m; kthread_t t[2]; int rc, died, w, sc; kthread_t *sh; } r[2]; memset(r, 0, sizeof r);
        for (int v = 0; v < 2; v++) {
            mutex_t m = { ty, h == 0 ? NULL : h == 3 ? IRQ_THREAD : &th[h - 1], c };
            th[0] = (kthread_t){ b ? 3 : 10, 10 }; th[1] = (kthread_t){ 7, 20 };
            thd_current = cur ? &th[0] : NULL; inint = in; wakes = 0; seen_count = -9; seen_holder = NULL;
            if (!setjmp(jb)) r[v].rc = v ? our_unlock(&m) : kos_unlock(&m); else r[v].died = 1;
            r[v].m = m; memcpy(r[v].t, th, sizeof th); r[v].w = wakes; r[v].sc = seen_count; r[v].sh = seen_holder;
        }
        n++;
        if (r[0].died && ty > MUTEX_TYPE_RECURSIVE) continue;       /* a type KOS asserts on: not a mutex */
        if (memcmp(&r[0], &r[1], sizeof r[0])) { if (!bad++) printf("cur %d int %d holder %d count %d type %d boost %d\n", cur, in, h, c, ty, b); }
    }
    printf("%s: %d cases, %d differ\n", bad ? "FAIL" : "PASS", n, bad); return bad != 0;
}
C
gcc -O1 -Wall -Wno-unused -o "$T/t" "$T/t.c" -I"$T" && "$T/t"
