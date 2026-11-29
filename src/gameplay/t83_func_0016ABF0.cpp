#include "common.h"
struct F16ABF0 { f32 v; f32 w; };
class UnkVirt_0016ABF0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(F16ABF0* t);
    virtual void v3(F16ABF0* t);
    virtual void v4(F16ABF0* t);
};
struct Mtx16ABF0 { f32 m[16]; };
struct S16ABF0 {
    char pad0[0x118];
    void* p118;
    char pad11C[0x170 - 0x11C];
    UnkVirt_0016ABF0* p170;
    char pad174[4];
    char p178[0x240 - 0x178];
    char p240[0x298 - 0x240];
    char p298[4];
};
extern "C" void func_0016B830(S16ABF0* s, F16ABF0* t);
extern "C" void func_00161D50(void* p, F16ABF0* t);
extern "C" void func_0016B740(S16ABF0* s, F16ABF0* t);
extern "C" void func_0016BF70(S16ABF0* s, F16ABF0* t);
extern "C" void func_0016BD40(S16ABF0* s, F16ABF0* t);
extern "C" void* func_001EF220(S16ABF0* s);
extern "C" void func_00388EA0(void* p, void* q);
extern "C" s32 func_0016C360(S16ABF0* s, const char* n);
extern "C" void func_0016C280(S16ABF0* s, const char* n, Mtx16ABF0* m);
extern "C" Mtx16ABF0 func_001EF2E0(S16ABF0* s);
extern "C" void func_001FA490(Mtx16ABF0* d, const Mtx16ABF0* s);
extern "C" char D_007ADA00[];
extern "C" void func_0016ABF0(S16ABF0* self, F16ABF0 t) {
    self->p170->v2(&t);
    func_0016B830(self, &t);
    func_00161D50(self->p178, &t);
    func_0016B740(self, &t);
    self->p170->v3(&t);
    func_00161D50(self->p298, &t);
    func_0016BF70(self, &t);
    func_00161D50(self->p240, &t);
    func_0016BD40(self, &t);
    self->p170->v4(&t);
    if (self->p118) func_00388EA0(self->p118, func_001EF220(self));
    Mtx16ABF0 m;
    if (func_0016C360(self, D_007ADA00)) func_0016C280(self, D_007ADA00, &m);
    else func_001FA490(&m, &func_001EF2E0(self));
}
