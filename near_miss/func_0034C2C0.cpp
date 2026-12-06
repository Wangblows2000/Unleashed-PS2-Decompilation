// near miss: 3/65, -O0 inline params kept in s-regs and sltu $at not reproduced
#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct E { char pad[0x14]; };
static inline void p5_destroy(E* p) {}
static inline void p5_destroy_range(E* first, E* last) {
    while (first < last) {
        --last;
        p5_destroy(last);
    }
}
static inline void p5_free(E* q) { func_000D6BF0(q); }
struct Buf_0034C2C0 {
    E* p;
    E* begin() { return p; }
    void dealloc() { p5_free(p); }
    ~Buf_0034C2C0() { if (p) dealloc(); }
};
struct CD_0034C2C0 {
    char pad[4]; int n; Buf_0034C2C0 d;
    ~CD_0034C2C0();
};
CD_0034C2C0::~CD_0034C2C0() {
    E* first = d.begin();
    p5_destroy_range(first, first + n);
    n = 0;
}
