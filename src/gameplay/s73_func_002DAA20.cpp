#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, void* s);
extern "C" void func_001FA490(void* d, void* s);
extern "C" char D_0084A2C0[];
extern "C" char D_007C2DD0[];
struct L2DAA20 { f32 u[4]; char v[0x10]; char w[0x40]; };
struct O2DAA20 { f32 f[4]; char v10[0xC]; void* vt1C; char p20[0x4C]; void* vt6C; char p70[0xC]; void* vt7C; s32 w80, w84, w88, w8C, w90, w94; };
extern "C" O2DAA20* func_002DAA20(O2DAA20* t) {
    L2DAA20 l;
    *(void**)(l.v + 0xC) = D_0084A2C0;
    func_001F94C0(l.v);
    t->f[0] = l.u[0];
    t->f[1] = l.u[1];
    t->f[2] = l.u[2];
    t->f[3] = l.u[3];
    t->vt1C = D_0084A2C0;
    func_001F9760(t->v10, l.v);
    func_001FA490((char*)t + 0x20, l.w);
    *(void**)(l.v + 0xC) = D_0084A2C0;
    t->vt6C = D_0084A2C0;
    func_001F9760((char*)t + 0x60, D_007C2DD0);
    t->vt7C = D_0084A2C0;
    func_001F9760((char*)t + 0x70, D_007C2DD0);
    t->w80 = 0; t->w84 = 0; t->w88 = 0; t->w8C = 0;
    t->w90 = 1; t->w94 = 1;
    return t;
}
