#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct Frame {
    C_0084A2C0 a;
    C_0084A2C0 b;
    u32 r;
    f32 t;
    char padx[0x10];
};
struct R8 { u32 a, b; };
extern "C" u32 func_001F12D0(void* n);
extern "C" C_0084A2C0 func_001F11E0(void* v);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" R8 func_001F1AE0(void* s, Frame* f);
extern "C" f32 D_00880300[], D_00880304[], D_00880308[], D_00880320[], D_00880324[], D_00880328[];
struct N { char pad[0xC]; N* next; };
struct S { char pad[8]; void* f8; };
extern "C" void CPhysicsWorld_CRayHitCollector_vfunc00(S* self, N* node, char* vec) {
    Frame fr;
    while (node->next) node = node->next;
    fr.r = func_001F12D0(node);
    func_000DB420(fr.a, func_001F11E0(vec));
    f32 t = *(f32*)(vec + 0x10);
    fr.t = t;
    fr.b.x = D_00880300[0] + t * (D_00880320[0] - D_00880300[0]);
    fr.b.y = D_00880304[0] + t * (D_00880324[0] - D_00880304[0]);
    fr.b.z = D_00880308[0] + t * (D_00880328[0] - D_00880308[0]);
    func_001F1AE0(self->f8, &fr);
}
/* CPhysicsWorld_CRayHitCollector_vfunc00 was func_001F2DB0 (address 0x001F2DB0); evidence: analysis/naming/names.csv */
