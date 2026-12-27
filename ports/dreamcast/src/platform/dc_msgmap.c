/* Message dispatch by type (ld --wrap, Makefile GAME_WRAPS), exact replacements. Host test: tests/asm_c/test_msgmap.sh.
 *
 * Every game object class with messages has one static map {+4 root, +0xC leftmost; nodes {left, right, ?, type, handler}} from a
 * message's type to its handler object. func_0010C1A0 (object, message, map) looks the message's type up by NAME and calls the
 * handler's slot 0xC; func_001BC3A0 / 00178AA0 / 00169BE0 (ProcessMessage of a class and its two bases) build the class's map
 * at first use, offer the message to the state machine at object + 0x178, then to the map, then to the base class. A search is
 * 4-9 string compares over as many nodes, types and names; the answer for (map, type) is the same until the map is cleared.
 *
 * The memo: (map, type) -> handler object (0: none) and the linked function of its slot 0xC. What keeps it exact:
 * - A map changes only by func_000FAF80 (clear: the last object of the class is gone, or a build begins) and by the inserts that
 *   follow a clear at once (checked over the whole main program: 212 clears, 67 insert functions each called right after one, types all of the main program,
 *   func_000FC2A0 frees nodes for nobody else). The wrap below drops the map's entries after each clear.
 * - Only types and maps of the main program are kept (below the overlays' lowest address): an overlay's memory changes its content.
 *   The overlays clear their own 77 maps with functions of their own (all maps at 0x948110 and above): never kept. Overlay code named in
 *   the main program's data is patched to 0x60xxxxxx: not kept either.
 * - A walk that was interrupted by a clear is not kept (mm_gen).
 * - A store is one step with interrupts masked; a lookup accepts an entry only when its first word, which holds a store count in
 *   the low 4 bits (maps are 16-aligned), reads the same before and after.
 * No handler's slot 0xC is a function with 64-bit arguments (395 handler vtables against wide_indirect.txt): mips_resolve is enough. */
#include <stdint.h>
#ifndef MM_LOCK
#include <kos/irq.h>
#define MM_LOCK()   irq_mask_t mm_old_ = irq_disable()
#define MM_UNLOCK() irq_restore(mm_old_)
#endif
#define W(a)  (*(const uint32_t *)(uintptr_t)(a))
#define WV(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define B(a)  (*(volatile uint8_t *)(uintptr_t)(a))
#define OVL_LO 0x008CEA00u   /* the lowest overlay address (dc_overlay.h) */
#define SETS 64u

typedef uint32_t (*mm_fn3)(uint32_t, uint32_t, uint32_t);
typedef uint32_t (*mm_fn2)(uint32_t, uint32_t);
typedef struct { volatile uint32_t map, type, h; void *volatile fn; } ent_t;   /* map | store count & 15; 0: empty */
static ent_t mm[2 * SETS] __attribute__((aligned(32)));   /* set s = entries 2s, 2s + 1: one cache line */
static volatile uint32_t mm_gen, mm_cnt;

extern void *mips_resolve(uint32_t addr);
extern int strcmp(const char *a, const char *b);
extern uint32_t func_00539B80(uint32_t p, uint32_t off);   /* typeid(*p); p = 0: throws bad_typeid */
extern void func_001BC4E0(uint32_t self, uint32_t map), func_00178BE0(uint32_t self, uint32_t map), func_00169D10(uint32_t self, uint32_t map);
extern uint32_t __real_func_000FAF80(uint32_t map);

static inline __attribute__((always_inline)) void *target(uint32_t a) {   /* a code pointer patched at build time is the function itself */
    return __builtin_expect((int32_t)(a << 1 | a) < 0, 1) ? (void *)(uintptr_t)a : mips_resolve(a);
}
static inline __attribute__((always_inline)) ent_t *set_of(uint32_t map, uint32_t type) {
    return &mm[2 * (((type ^ map << 7) * 0x9E3779B1u) >> 26)];
}

uint32_t __wrap_func_000FAF80(uint32_t map) {   /* clear a map */
    const uint32_t r = __real_func_000FAF80(map);
    MM_LOCK();
    mm_gen++;
    for (ent_t *e = mm; e < mm + 2 * SETS; e++) if ((e->map & ~15u) == map) e->map = 0;
    MM_UNLOCK();
    return r;
}

static const char *name(uint32_t type) { return (const char *)(uintptr_t)W(type); }

static __attribute__((noinline)) uint32_t miss(uint32_t self, uint32_t msg, uint32_t map, uint32_t type) {
    const uint32_t gen = mm_gen, end = map + 4;
    uint32_t n = W(end), at = end, h = 0; void *fn = 0;
    while (n) {   /* the first node whose name is not below the type's */
        if (strcmp(name(W(n + 0xC)), name(type)) < 0) n = W(n + 4);
        else { at = n; n = W(n); }
    }
    if (at != end && strcmp(name(type), name(W(at + 0xC))) >= 0) {
        h = W(at + 0x10);
        const uint32_t vt = W(h), t = W(vt + 0xC);
        fn = target(t);
        if (vt - OVL_LO < 0x40000000u - OVL_LO || t - OVL_LO < 0x40000000u - OVL_LO || t >> 24 == 0x60) goto out;   /* an overlay's handler */
    }
    if (map < OVL_LO && type < OVL_LO && !(map & 15)) {
        ent_t *e = set_of(map, type);
        MM_LOCK();
        if (gen == mm_gen) {
            if (e[0].map) {   /* the set's older entry goes */
                e[1].type = e[0].type; e[1].h = e[0].h; e[1].fn = e[0].fn; e[1].map = (e[0].map & ~15u) | (++mm_cnt & 15);
            }
            e[0].type = type; e[0].h = h; e[0].fn = fn; e[0].map = map | (++mm_cnt & 15);
        }
        MM_UNLOCK();
    }
out:
    return fn ? ((mm_fn3)fn)(h, self, msg) : 0;
}

uint32_t __wrap_func_0010C1A0(uint32_t self, uint32_t msg, uint32_t map) {
    if (B(self) || !map) return 0;
    uint32_t type;
    if (__builtin_expect(msg != 0, 1)) { type = W(W(msg + 0xC)); if (!type) type = 0x0076C580u; }
    else type = func_00539B80(msg, 0xC);
    const ent_t *e = set_of(map, type);
    for (int i = 0; i < 2; i++, e++) {
        const uint32_t m = e->map;
        if ((m & ~15u) != map || e->type != type) continue;
        const uint32_t h = e->h; void *const fn = e->fn;
        if (e->map != m) break;
        return fn ? ((mm_fn3)fn)(h, self, msg) : 0;
    }
    return miss(self, msg, map, type);
}

/* ProcessMessage of one class: {map built, its count of objects} at guard and guard + 4, the object's own "counted" byte at flag */
#define PROCESS(self, msg, guard, map, build, flag) do { \
    if (__builtin_expect(!B(guard), 0)) { __wrap_func_000FAF80(map); build(self, map); B(guard) = 1; } \
    if (__builtin_expect(!B((self) + (flag)), 0)) { B((self) + (flag)) = 1; WV((guard) + 4) = WV((guard) + 4) + 1; } \
    if (((mm_fn2)target(W(W((self) + 0x178) + 8)))((self) + 0x178, msg)) return 1; \
    if (__wrap_func_0010C1A0((self) + 0x20, msg, map)) return 1; } while (0)

uint32_t __wrap_func_00169BE0(uint32_t self, uint32_t msg) {
    PROCESS(self, msg, 0x00872E0Cu, 0x0087FD50u, func_00169D10, 0x110);
    return 0;
}
uint32_t __wrap_func_00178AA0(uint32_t self, uint32_t msg) {
    PROCESS(self, msg, 0x00872E40u, 0x0087FDB0u, func_00178BE0, 0x370);
    return __wrap_func_00169BE0(self, msg);
}
uint32_t __wrap_func_001BC3A0(uint32_t self, uint32_t msg) {
    PROCESS(self, msg, 0x00872EFCu, 0x00880270u, func_001BC4E0, 0x390);
    return __wrap_func_00178AA0(self, msg);
}
