#include "common.h"

class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() {}
    C_0084A2C0(const void* s);
    virtual ~C_0084A2C0() {}
};
extern "C" void func_00517E30(C_0084A2C0*, const void*);
inline C_0084A2C0::C_0084A2C0(const void* s) { func_00517E30(this, s); }

struct Q { f32 x, y, z, w; };
extern "C" Q func_00516E40(const void*);

struct Mtx { u8 b[0x40]; };
struct Obj {
    char pad0[0xC0];
    Mtx m;
    char pad1[0x17C - 0x100];
    u8 q17C[0xC];
    u8 q188[0x1C];
    f32 f1A4;
    char pad2[0x204 - 0x1A8];
    f32 f204;
    s32 i208;
};
extern "C" f32 func_001F7DE0(void);
extern "C" void func_001FA0A0(Mtx*);
extern "C" void func_001FA0B0(Mtx*, const C_0084A2C0*);
extern "C" void func_001F9E80(Mtx*, const Q*);
extern "C" void* func_001090D0(Obj*, s32);
extern "C" void func_002152F0(void*, Mtx*);
extern "C" void func_00215630(void*, s32);
extern "C" C_0084A2C0 func_001F9CF0(const Mtx*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_002150B0(void*, const C_0084A2C0*);

extern "C" void func_004D3710(Obj* self)
{
    self->i208 = 2;
    self->f204 = func_001F7DE0();
    func_001FA0A0(&self->m);
    func_001FA0B0(&self->m, &C_0084A2C0(self->q17C));
    func_001F9E80(&self->m, &func_00516E40(self->q188));
    func_002152F0(func_001090D0(self, 0), &self->m);
    func_00215630(func_001090D0(self, 0), 2);
    if (!(self->f1A4 < 0.0f)) {
        C_0084A2C0 v = func_0016F6D0(func_001F9CF0(&self->m), self->f1A4);
        func_002150B0(func_001090D0(self, 0), &v);
    }
}
