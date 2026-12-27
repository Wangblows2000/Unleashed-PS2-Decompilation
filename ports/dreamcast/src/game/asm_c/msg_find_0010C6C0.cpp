/* func_0010C6C0 (out, map, key holder): the handler of a message in an object's map { ?, root, .. } by the name of its class; the node or, if
 * there is none, the end (map + 4). Nodes { left, right, parent, name holder, handler }, order of strcmp (0x681890).
 * About 10 look-ups an update with 7 to 8 names each, and the names begin alike (namespace, class). All names under a node lie between the
 * last smaller and the last not smaller name met on the way, so they share with the key what both of these share: a compare starts there.
 * Test: tests/asm_c/test_msgfind.sh (translation of the original against this). */
#include <stdint.h>
typedef uint32_t u32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
extern "C" void func_0010C6C0(u32 out, u32 map, u32 kp) {   /* argmask: 3 0 0 - */
    const unsigned char *const k = (const unsigned char *)(uintptr_t)W(W(kp));
    u32 y = map + 4, below = 0, above = 0;
    bool same = false;
    for (u32 x = W(map + 4); x;) {
        const unsigned char *const s = (const unsigned char *)(uintptr_t)W(W(x + 0xC));
        u32 i = below < above ? below : above;
        while (s[i] == k[i] && k[i]) i++;
        if (s[i] < k[i]) { below = i; x = W(x + 4); }
        else { above = i; same = s[i] == k[i]; y = x; x = W(x); }
    }
    W(out) = same ? y : map + 4;
}
