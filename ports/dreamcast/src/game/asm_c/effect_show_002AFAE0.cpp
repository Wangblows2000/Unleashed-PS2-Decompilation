/* func_002AFAE0 (manager m, id, on): sets or clears "shown" (bit 1 of + 0x21) of the effect with that id; ids in a tree
 * { size, head { left = root, right, first } }, node: id + 0xC, handle + 0x14 { u8 live, object + 4 }. Callees 0x2AFD00, 0x2AFE00
 * and 0x2B0830 inlined. Test: tests/asm_c/test_basis.sh. */
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define B(a) (*(uint8_t *)(uintptr_t)(a))
extern "C" u32 func_002AFAE0(u32 m, u32 id, u32 on) {
    const u32 head = m + 4; u32 n = W(head), at = head;
    while (n) if ((s32)W(n + 0xC) < (s32)id) n = W(n + 4); else { at = n; n = W(n); }
    if (at == head || (s32)id < (s32)W(at + 0xC)) return 0;
    const u32 h = W(at + 0x14);
    if (!h || !B(h)) return 0;
    const u32 o = W(h + 4);
    B(o + 0x21) = on ? B(o + 0x21) | 2 : B(o + 0x21) & 0xFD;
    return 0;
}
