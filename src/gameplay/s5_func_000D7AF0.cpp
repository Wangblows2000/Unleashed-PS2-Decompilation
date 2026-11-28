#include "common.h"
struct M { f32 m[16]; };
extern "C" void func_000D7B90(M* out, M* in);
extern "C" void func_000D7AF0(M* m) {
  if (m) {
    M t;
    func_000D7B90(&t, m);
    m->m[0] = t.m[0]; m->m[1] = t.m[1]; m->m[2] = t.m[2];
    m->m[4] = t.m[4]; m->m[5] = t.m[5]; m->m[6] = t.m[6];
    m->m[8] = t.m[8]; m->m[9] = t.m[9]; m->m[10] = t.m[10];
    m->m[12] = t.m[12]; m->m[13] = t.m[13]; m->m[14] = t.m[14];
  }
}
