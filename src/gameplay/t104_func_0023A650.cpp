#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct Vec;
extern "C" void func_000D71D0(Vec* v, f32* pos, u32 n, const f32* x);
extern "C" f32* func_0022BA60(Vec* v, u32 i);
struct Vec {
    u32 cap; u32 size; f32* data;
    Vec() : cap(0), size(0), data(0) {}
    ~Vec() { if (data) func_000D6BF0(data); }
    void push_back(const f32& x) { func_000D71D0(this, data + size, 1, &x); }
};
struct SV { f32* verts; u32 num; u32 stride; };
struct CD_00212320 { void* data; s32 size; u32 cap; CD_00212320() : data(0), size(0), cap(0x80000000) {} ~CD_00212320(); };
struct CD_0023A810 { void* data; s32 size; u32 cap; CD_0023A810() : data(0), size(0), cap(0x80000000) {} ~CD_0023A810(); };
struct Geom { CD_00212320 verts; CD_0023A810 tris; };
extern "C" void func_002122D0(void* p);
struct Planes { void* data; s32 size; u32 cap; Planes() : data(0), size(0), cap(0x80000000) {} ~Planes() { func_002122D0(this); } };
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void* m, u32 n, s32 cls);
extern "C" void func_006461B0(SV* sv, Geom* g, Planes* p, s32 n);
class CC_hkpConvexVerticesShape {
public:
    CC_hkpConvexVerticesShape(const SV& sv, const Planes& p, f32 r);
    void* operator new(unsigned int n) { void* b = func_00552A30(D_00872F58, n, 0x26); ((u16*)b)[2] = n; return b; }
    char pad[0x10];
    f32 f10;
    char pad14[0x60 - 0x14];
};
extern "C" void func_0023A650(CC_hkpConvexVerticesShape** out, f32* verts) {
    Vec v;
    for (u32 i = 0; i < 8; i++) {
        f32* p = verts + i * 4;
        v.push_back(p[0]);
        v.push_back(p[1]);
        v.push_back(p[2]);
    }
    SV sv;
    sv.num = v.size / 3;
    sv.stride = 12;
    sv.verts = func_0022BA60(&v, 0);
    Geom geom;
    Planes planes;
    func_006461B0(&sv, &geom, &planes, 1);
    sv.stride = 16;
    sv.num = geom.verts.size;
    sv.verts = (f32*)geom.verts.data;
    CC_hkpConvexVerticesShape* s = new CC_hkpConvexVerticesShape(sv, planes, 0.05f);
    *out = s;
    s->f10 = 0.01f;
}
