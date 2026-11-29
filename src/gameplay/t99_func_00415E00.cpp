#include "common.h"
struct V3 { f32 x, y, z; };
struct Vtx { f32 x, y, z; u32 c; };
extern "C" void* func_000D9520(void*);
extern "C" void func_00525EF0(void*);
extern "C" void func_00526050(s32, s32, s32, s32);
extern "C" void func_005265A0(s32, Vtx*, s32);
extern "C" void func_005267A0();
extern "C" void func_00415E00(void* self, V3* p, V3* q) {
    void* r = func_000D9520(self);
    Vtx a[4] = {{0.0f, 0.0f, 0.0f, 0xFF}, {0.0f, 0.0f, 0.0f, 0xFF}, {0.0f, 0.0f, 0.0f, 0xFF}, {0.0f, 0.0f, 0.0f, 0xFF}};
    a[0].x = p->x - 0.01f; a[0].y = p->y; a[0].z = p->z;
    a[1].x = p->x + 0.01f; a[1].y = p->y; a[1].z = p->z;
    a[2].x = q->x - 0.01f; a[2].y = q->y; a[2].z = q->z;
    a[3].x = q->x + 0.01f; a[3].y = q->y; a[3].z = q->z;
    Vtx b[4] = {{0.0f, 0.0f, 0.0f, 0xFF}, {0.0f, 0.0f, 0.0f, 0xFF}, {0.0f, 0.0f, 0.0f, 0xFF}, {0.0f, 0.0f, 0.0f, 0xFF}};
    b[0].x = p->x; b[0].y = p->y; b[0].z = p->z - 0.01f;
    b[1].x = p->x; b[1].y = p->y; b[1].z = p->z + 0.01f;
    b[2].x = q->x; b[2].y = q->y; b[2].z = q->z - 0.01f;
    b[3].x = q->x; b[3].y = q->y; b[3].z = q->z + 0.01f;
    func_00525EF0(r);
    func_00526050(2, 0, 0, 0);
    func_005265A0(1, a, 4);
    func_005265A0(1, b, 4);
    func_005267A0();
}
