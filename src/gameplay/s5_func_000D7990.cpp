#include "common.h"
struct V3 { f32 x, y, z; };
struct M { f32 m[16]; };
extern "C" void func_000D7990(V3* o, V3 v, M* m) {
  o->x = m->m[12] + (v.x * m->m[0] + v.y * m->m[4] + v.z * m->m[8]);
  o->y = m->m[13] + (v.x * m->m[1] + v.y * m->m[5] + v.z * m->m[9]);
  o->z = m->m[14] + (v.x * m->m[2] + v.y * m->m[6] + v.z * m->m[10]);
}
