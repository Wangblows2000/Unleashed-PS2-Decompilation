#include "common.h"
struct S {
    char pad[0x50];
    int a50, a54;
    int v58[4];
    f32 m68[4][10];
    int m108[4][10];
    int m1a8[4][10];
    int m248[4][10];
    int v2e8[4];
};
extern "C" void func_00107CD0(S* s) {
    s->a50 = 0;
    s->a54 = 0;
    for (unsigned i = 0; i < 4; i++) {
        s->v58[i] = 0;
        s->v2e8[i] = 1;
        for (unsigned j = 0; j < 10; j++) {
            s->m68[i][j] = 1.0f;
            s->m108[i][j] = 0;
            s->m1a8[i][j] = 0;
            s->m248[i][j] = 0;
        }
    }
}
