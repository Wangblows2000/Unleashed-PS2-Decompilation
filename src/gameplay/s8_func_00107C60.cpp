#include "common.h"
struct S {
    char pad[0x50];
    int a50, a54;
    int v58[3];
    f32 m64[3][10];
    int mdc[3][10];
    int m154[3][10];
    int v1cc[3];
};
extern "C" void func_00107C60(S* s) {
    s->a50 = 0;
    s->a54 = 2;
    for (unsigned i = 0; i < 3; i++) {
        s->v58[i] = 0;
        s->v1cc[i] = 1;
        for (unsigned j = 0; j < 10; j++) {
            s->m64[i][j] = 1.0f;
            s->mdc[i][j] = 0;
            s->m154[i][j] = 0;
        }
    }
}
