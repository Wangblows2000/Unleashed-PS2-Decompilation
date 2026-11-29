#include "common.h"
struct S3CAFC0 { char pad[0xB8C]; u32 wB8C; char padB90[8]; f32 fB98; };
extern "C" f32 D_00871DB0;
extern "C" f32 D_00871DB4;
extern "C" f32 D_00871DB8;
extern "C" f32 func_003CB270(S3CAFC0*);
extern "C" f32 func_003CB3B0(S3CAFC0*);
extern "C" f32 func_003CB2E0(S3CAFC0*);
extern "C" void func_003CB390(S3CAFC0*, f32*);
extern "C" f32 func_003CB370(S3CAFC0*);
extern "C" f32 func_003CB380(S3CAFC0*);
extern "C" void func_003CAD30(S3CAFC0*, void*, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void func_003CAFC0(S3CAFC0* s, void* p) {
    f32 a, b;
    f32 x = func_003CB270(s) + func_003CB3B0(s);
    f32 y = func_003CB2E0(s);
    a = D_00871DB0;
    b = D_00871DB4;
    func_003CB390(s, &a);
    func_003CB390(s, &b);
    f32 t = b + a * (f32)s->wB8C;
    f32 w = t * s->fB98;
    f32 h = func_003CB370(s);
    func_003CAD30(s, p, -1, x, y, w, h, 0.0f, D_00871DB8, 1.0f, func_003CB380(s));
}
