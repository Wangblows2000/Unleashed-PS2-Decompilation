#include "common.h"
struct V4 { f32 x, y, z, w; };
struct E3 { V4 v[3]; };
extern "C" E3 D_00764400[];
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void*, int, int);
class CC_hkpBoxShape { public: char pad[0x30]; CC_hkpBoxShape(V4*, f32); };
inline void* operator new(unsigned int, void* a, int sz, int tag) {
    char* p = (char*)func_00552A30(a, sz, tag);
    *(u16*)(p + 4) = (u16)sz;
    return p;
}
struct T { char p0[0x20]; void* c[17]; void* b[17]; void* a[17]; };
extern "C" void func_00424E60(T* self) {
    for (int i = 0; i < 17; i++) {
        E3* e = &D_00764400[i];
        { V4 v; v.x = e->v[0].x; v.y = e->v[0].y; v.z = e->v[0].z; v.w = 0;
          self->c[i] = new (D_00872F58, 0x30, 0x26) CC_hkpBoxShape(&v, 0.0f); }
        { V4 v; v.x = e->v[1].x; v.y = e->v[1].y; v.z = e->v[1].z; v.w = 0;
          self->b[i] = new (D_00872F58, 0x30, 0x26) CC_hkpBoxShape(&v, 0.0f); }
        { V4 v; v.x = e->v[2].x; v.y = e->v[2].y; v.z = e->v[2].z; v.w = 0;
          self->a[i] = new (D_00872F58, 0x30, 0x26) CC_hkpBoxShape(&v, 0.0f); }
    }
}
