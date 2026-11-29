#include "common.h"
struct M40 { char b[0x40]; };
struct G30 { char pad[0x30]; f32 t; };
struct O {
    char pad0[0xC0]; M40 mtx;
    char pad1[0x1A4 - 0x100]; char p1A4[0x20];
    char p1C4[0x40];
    u8 mode;
};
extern "C" G30* D_00872F48;
extern "C" void func_001FA490(M40* d, M40* s);
extern "C" void func_001F9F90(M40* m, f32 a);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9DD0(M40* m, void* p, s32 f, s32 z);
extern "C" void func_000D9CF0(M40* m, void* p, s32 f, s32 z);
extern "C" void func_004DE390(O* o) {
    M40 m;
    switch (o->mode) {
    case 0:
        return;
    case 1:
        func_001FA490(&m, &o->mtx);
        func_001F9F90(&m, 2.094395160675049f * D_00872F48->t);
        func_000D9530(o->p1C4);
        func_000D9DD0(&m, o->p1A4, 0x101, 0);
        break;
    case 2:
        func_001FA490(&m, &o->mtx);
        func_001F9F90(&m, 2.094395160675049f * D_00872F48->t);
        func_000D9530(o->p1C4);
        func_000D9CF0(&m, o->p1A4, 0x101, 0);
        break;
    default:
        return;
    }
}
