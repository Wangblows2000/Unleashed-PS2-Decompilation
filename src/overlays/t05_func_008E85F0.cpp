#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
extern void* D_00872FCC;
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() {}
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_008621F8() {}
};
struct Q8E85F0 { f32 x, y, z, w; };
struct CC_hkpSphereShape {
    u8 raw[0x20];
    CC_hkpSphereShape(f32 r);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        ((u16*)p)[2] = n;
        return p;
    }
};
struct O8E85F0 {
    u8 pad0[0x99C];
    u8 unk99C[0xC];
    u8 unk9A8[0x48];
    CC_hkpSphereShape* shape;
};
extern "C" void func_00517E30(C_008621F8* out, void* src);
extern "C" void func_00516E40(Q8E85F0* out, void* src);
extern "C" void func_00277C60(O8E85F0* self, s32 kind, void* g, CC_hkpSphereShape* shape, C_008621F8* pos, C_008621F8* scale, Q8E85F0* rot, s32 flag);
extern "C" void func_008E85F0(O8E85F0* self) {
    self->shape = new CC_hkpSphereShape(0.8f);
    C_008621F8 pos;
    func_00517E30(&pos, self->unk99C);
    C_008621F8 scale(1.0f, 1.0f, 1.0f);
    Q8E85F0 rot;
    func_00516E40(&rot, self->unk9A8);
    func_00277C60(self, 6, D_00872FCC, self->shape, &pos, &scale, &rot, 0);
}
