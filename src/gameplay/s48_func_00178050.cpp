#include "common.h"
struct O { f32 b; s32 a; };
struct P { char pad[0x114]; void* q; };
extern "C" P* func_00164070();
extern "C" void func_0016E2C0(void*, s32);
extern "C" f32 func_00183040(void*);
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" void func_00183050(void*, f32);
extern "C" void func_00183660(void*);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_001856E0(void*, s32);
extern "C" s32 func_00191D50(void*, s32);
extern "C" void func_00191D70(void*);
extern f32 D_00872E3C;
struct S { char pad[0x68]; f32 f68; u8 b6c, b6d, b6e, b6f, b70, pad2[3]; s32 w74, w78; };
extern "C" void func_00178050(S* self) {
    P* p = func_00164070();
    func_0016E2C0(p, 2);
    self->f68 = func_00183040(p);
    O o;
    f32 v;
    if (func_00167510(p->q, &o.a, &o.b, 0x12) != 0) {
        v = o.b * func_00167660(o.a);
    } else {
        v = D_00872E3C;
    }
    func_00183050(p, v);
    func_00183660(p);
    self->b6c = 1;
    self->b6d = 0;
    self->b6e = 0;
    self->w74 = 0;
    self->w78 = 0;
    self->b6f = 0;
    self->b70 = 0;
    func_001856D0(p, 0x44);
    func_001856E0(p, 0x45);
    if (func_00191D50(p, 0xA) != 0) func_00191D70(p);
}
