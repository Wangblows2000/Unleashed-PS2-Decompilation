#include "common.h"
struct V { f32 x, y, z; };
struct O { char pad[0x40]; V c; f32 r2; V ext; char pad2[0x60 - 0x5C]; char m[1]; };
extern "C" void func_00518040(V* out, void* m, const V* p);
extern "C" bool func_001160F0(O* o, const V* p) {
    f32 dx = o->c.x - p->x;
    f32 dy = o->c.y - p->y;
    f32 dz = o->c.z - p->z;
    if (dx * dx + dy * dy + dz * dz > o->r2) return false;
    V l;
    func_00518040(&l, o->m, p);
    if (l.x < -o->ext.x || o->ext.x < l.x) return false;
    if (l.y < -o->ext.y || o->ext.y < l.y) return false;
    if (l.z < -o->ext.z || o->ext.z < l.z) return false;
    return true;
}
