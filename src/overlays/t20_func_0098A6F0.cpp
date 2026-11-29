#include "common.h"
struct F { u8 f; u8 pad[0x6B]; };
struct E { s32 id; u8 pad[0x4C]; };
struct G { E e[32]; };
struct T {
    u8 p0[0xD98];
    F f[7];
    u8 p1[0x13E0 - 0xD98 - 7 * 0x6C];
    G g[2];
    u8 p2[0x5A32 - 0x13E0 - 2 * 0xA00];
    u8 b5A32;
};
extern "C" void* func_000D6BD0(unsigned int n);
class CC_0099C350 {
public:
    char pad[0x610];
    CC_0099C350(T* s, E* e);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_0098A6F0(T* s) {
    if (s->b5A32) return;
    s->b5A32 = 1;
    u32 n = 0;
    for (u32 i = 0; i < 7; i++) {
        if (s->f[i].f) n++;
    }
    T* b = (T*)((char*)s + n * sizeof(G));
    E* e;
    u32 j = 0;
    do {
        e = &b->g[0].e[j];
        if (e->id == -1) return;
        new CC_0099C350(s, e);
        j++;
    } while (j < 32);
}
