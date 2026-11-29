#include "common.h"
struct V3 { f32 x, y, z; };
struct E { V3 a; V3 b; };
struct Cam { s32 n98; s32 n9C; f32 fA0, fA4, fA8; V3 vAC; s32 nB8; V3 vBC; };
struct M { char b[0x40]; M(const M& o); };
struct Obj { f32 f; };
extern "C" Obj* D_00872CC8;
extern "C" char D_00872CCC;
extern "C" Obj D_00872CD0;
extern "C" char D_00881430[];
extern "C" const V3 D_007A68C0;
extern "C" void func_000E3AF0(Obj*);
extern "C" void func_000E3860();
extern "C" void func_00539F80(void*, void*, char*);
struct S { E e[6]; s32 n90; Cam* p94; Cam c98; Cam cC8; char pF8[8]; char o100[0x40]; };
extern "C" void func_00520C30(void* p);
extern "C" void func_005220B0(void* m, Cam* c);
extern "C" M func_00521160(s32 a, f32 b, f32 c, f32 d);
extern "C" void func_00521B10(M* m, s32 a);
extern "C" void func_005290F0(f32 a, f32 b);
inline Obj* Inst() {
    if (D_00872CC8 == 0) {
        if (D_00872CCC == 0) {
            func_000E3AF0(&D_00872CD0);
            func_00539F80(&D_00872CD0, (void*)func_000E3860, D_00881430);
            D_00872CCC = 1;
        }
        D_00872CC8 = &D_00872CD0;
    }
    return D_00872CC8;
}
extern "C" void func_0029D540(S* s) {
    func_00520C30(s->o100);
    s->c98.vAC.x = s->c98.vAC.y = s->c98.vAC.z = 0.0f;
    s->c98.vBC.x = 0.0f;
    s->c98.vBC.y = 0.0f;
    s->c98.vBC.z = 0.0f;
    s->c98.nB8 = 4;
    s->c98.n9C = 0x1FFF;
    s->c98.fA0 = Inst()->f;
    s->c98.fA4 = 1.0f;
    s->c98.fA8 = 10000;
    s->cC8 = s->c98;
    s->p94 = &s->c98;
    s->n90 = 0xC3F;
    func_005220B0(s->o100, &s->c98);
    M m = func_00521160(s->c98.n9C, s->c98.fA0, s->c98.fA4, s->c98.fA8);
    func_00521B10(&m, 0);
    func_005290F0(s->c98.fA4, s->c98.fA8);
    for (s32 i = 0; i < 6; i++) {
        s->e[i].b = D_007A68C0;
        s->e[i].a.x = s->e[i].a.y = s->e[i].a.z = 0.0f;
    }
}
