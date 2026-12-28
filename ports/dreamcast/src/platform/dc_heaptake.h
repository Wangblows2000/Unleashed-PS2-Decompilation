/* Heap_Alloc 0xD6550 with 0xD5460 / 0xD53D0 (a heap's front door), 0xD5570 and 0xD5630 (its small blocks) in one: about 73 calls an update, each
 * through five small functions; a small block comes off its heap's list without another call. Heap: 0x30 bytes at 0x877280, small blocks at + 0x18:
 * { .., .., list + 8, number + 0xC, in use + 0x10, most in use + 0x14 }, a block's next at + 0x34.
 * Test: tests/mem/heaptake_host.sh. */
#pragma once
#include <stdint.h>
extern uint32_t func_000D59A0(uint32_t heap, uint32_t size), func_000D5BE0(uint32_t heap, uint32_t size);
#define HT_W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define HT_B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define HT_TOP  0x00872C98u   /* u8 heap stack at 0x872C90, its top index */
static uint32_t heap_of(uint32_t id, uint32_t size, int first) {
    const uint32_t h = 0x00877280u + id * 0x30u;
    if ((int32_t)size < 0x35) {
        const uint32_t used = HT_W(h + 0x28);
        if ((int32_t)HT_W(h + 0x24) > 0 && (int32_t)(HT_W(h + 0x24) - used) > 0) {
            const uint32_t b = HT_W(h + 0x20);
            HT_W(h + 0x20) = HT_W(b + 0x34);
            HT_W(h + 0x28) = used + 1;
            if ((int32_t)HT_W(h + 0x2C) < (int32_t)(used + 1)) HT_W(h + 0x2C) = used + 1;
            return b;
        }
    }
    return first ? func_000D59A0(h, size) : func_000D5BE0(h, size);
}
static uint32_t heap_take(uint32_t size) {
    const uint32_t top = HT_B(HT_TOP), id = HT_B(0x00872C90u + top);
    if (id == 11) {
        if ((HT_W(0x00872C9Cu) & 1) && size < 0x401) {   /* heap 10 first; on top of the stack meanwhile */
            HT_B(HT_TOP) = (uint8_t)(top + 1);
            HT_B(0x00872C90u + (uint8_t)(top + 1)) = 10;
            const uint32_t r = heap_of(10, size, 1);
            HT_B(0x00872C90u + (uint8_t)(top + 1)) = 0;
            HT_B(HT_TOP) = (uint8_t)top;
            if (r) return r;
        }
    } else if (id == 5) size = (size + 0xFF) & ~0xFFu;
    return heap_of(id, size, 0);
}
