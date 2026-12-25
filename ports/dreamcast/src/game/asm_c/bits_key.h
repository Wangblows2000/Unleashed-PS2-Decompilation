/* The shape filter table: a key is two 128-bit sets (32 bytes); a tree { cmp, head { left = root, right, first } } maps it to its place in
 * the vector { cap, count, data } of keys. Order of keys: at the lowest bit where they differ the one that has it is smaller. */
#pragma once
#include <stdint.h>
typedef uint32_t u32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define KEY_VEC W(0x00872F90u)    /* gp - 0x4FE0 */
#define KEY_TREE W(0x00872F8Cu)   /* gp - 0x4FE4 */
struct Key { u32 w[8]; };
extern "C" { u32 func_001FF9B0(u32 vec, u32 at, u32 n, u32 key), func_00200220(u32 out, u32 tree, u32 entry), func_001FF6F0(u32 vec, u32 i); }
static inline __attribute__((always_inline)) bool key_less(const u32 *a, const u32 *b) {
    for (int i = 0; i < 8; i++) { const u32 d = a[i] ^ b[i]; if (d) return (a[i] & (d & -d)) != 0; }
    return false;
}
static __attribute__((noinline)) u32 key_index(const Key *k) {
    const u32 tree = KEY_TREE, head = tree + 4;
    u32 n = W(tree + 4), at = head;
    while (n) if (key_less((const u32 *)(uintptr_t)(n + 0x10), k->w)) n = W(n + 4); else { at = n; n = W(n); }
    if (at != head && !key_less(k->w, (const u32 *)(uintptr_t)(at + 0x10))) return W(at + 0x30);
    const u32 vec = KEY_VEC, i = W(vec + 4);   /* a new one */
    func_001FF9B0(vec, W(vec + 8) + 32 * i, 1, (u32)(uintptr_t)k);
    struct { Key k; u32 i; } e = { *k, i };
    u32 out[4];
    func_00200220((u32)(uintptr_t)out, KEY_TREE, (u32)(uintptr_t)&e);
    return i;
}
