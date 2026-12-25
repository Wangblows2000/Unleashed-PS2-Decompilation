/* 0x1FEF90 (layer, own, other) -- native (ld --wrap, Makefile GAME_WRAPS): the number of the collision layer that is `layer`
 * with the two bit sets of 128 bits added: std::map from the pair of sets to the number. About 12 lookups an update, each one
 * 8 compares of 0x1FF820 behind eight small calls. Found: the number (node +0x30). A new pair, or a layer out of range: the
 * original (it makes the layer). Order of the map: at the lowest bit that differs, the one that has it comes first.
 * Host test: tests/asm_c/test_cast.sh. */
#include <stdint.h>

#define W(a) (*(const uint32_t *)(uintptr_t)(a))
#define LAYER_MAP 0x00872F8Cu
#define LAYERS 0x00872F90u   /* -> {?, n, records of two sets} */
uint32_t __real_func_001FEF90(uint32_t layer, uint32_t own, uint32_t other);
uint32_t __wrap_func_001FEF90(uint32_t layer, uint32_t own, uint32_t other) {
    const uint32_t t = W(LAYERS);
    if (layer < W(t + 4)) {
        const uint32_t *r = (const uint32_t *)(uintptr_t)(W(t + 8) + (layer << 5));
        const uint32_t *a = (const uint32_t *)(uintptr_t)own, *b = (const uint32_t *)(uintptr_t)other;
        uint32_t key[8];
        for (int i = 0; i < 4; i++) { key[i] = r[i] | a[i]; key[4 + i] = r[4 + i] | b[i]; }
        uint32_t n = W(W(LAYER_MAP) + 4);
        while (n) {
            const uint32_t *k = (const uint32_t *)(uintptr_t)(n + 0x10);
            int i = 0;
            while (k[i] == key[i]) if (++i == 8) return W(n + 0x30);
            const uint32_t d = k[i] ^ key[i];
            n = W(n + (k[i] & d & -d ? 4 : 0));
        }
    }
    return __real_func_001FEF90(layer, own, other);
}
