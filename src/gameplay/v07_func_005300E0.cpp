#include "common.h"
struct D { u32 x0, x4, x8; char p0[4]; u32 x10, x14, x18; char p1[0x40 - 0x1C]; u32 x40; u32 x44; char p2[0x70 - 0x48]; };
struct O { s32 type; D* d; };
struct A { u32 f0; u32 f4; char p[0x14]; s32 x1C; char p2[4]; s32 x24; };
extern "C" void func_0051A890(s32, s32, f32*);
extern "C" void func_0051A560(s32, s32, f32*);
extern "C" void func_0051A7E0(s32, s32, f32*);
extern "C" void func_0051A4F0(s32, s32, f32*);
extern "C" void func_0051B010(s32, s32, f32*);
extern "C" void func_0051C500(s32, s32, f32*);
extern "C" void func_005300E0(O* o, A* a)
{
    D* d = o->d;
    s32 b = a->x1C;
    s32 c = a->x24;
    d->x40 |= 0x40000000;
    f32 s;
    if (d->x44 & 0x10) s = 128.0f;
    else s = 255.0f;
    u32 m = a->f0 & 0xE00;
    if (m == 0xE00) {
        f32 v[3];
        switch (a->f4 & 0xE77) {
        case 2: func_0051A890(c, b, v); break;
        case 4: func_0051A560(c, b, v); break;
        case 1: break;
        case 0x10: break;
        }
        v[0] *= (v[0] < 0.0f) ? 0.0f : s;
        v[1] *= (v[1] < 0.0f) ? 0.0f : s;
        v[2] *= (v[2] < 0.0f) ? 0.0f : s;
        if (d->x40 & 8) {
            *(f32*)&d->x10 = v[0]; *(f32*)&d->x14 = v[1]; *(f32*)&d->x18 = v[2];
        } else {
            *(f32*)&d->x0 = v[0]; *(f32*)&d->x4 = v[1]; *(f32*)&d->x8 = v[2];
        }
        if (o->type == 0x800) {
            if (d[1].x40 & 8) {
                *(f32*)&d[1].x10 = v[0]; *(f32*)&d[1].x14 = v[1]; *(f32*)&d[1].x18 = v[2];
            } else {
                *(f32*)&d[1].x0 = v[0]; *(f32*)&d[1].x4 = v[1]; *(f32*)&d[1].x8 = v[2];
            }
        }
    } else {
        f32* p = 0;
        if (d->x40 & 8) {
            switch (m) {
            case 0x200: p = (f32*)&d->x10; break;
            case 0x400: p = (f32*)&d->x14; break;
            case 0x800: p = (f32*)&d->x18; break;
            }
        } else {
            switch (m) {
            case 0x200: p = (f32*)&d->x0; break;
            case 0x400: p = (f32*)&d->x4; break;
            case 0x800: p = (f32*)&d->x8; break;
            }
        }
        if (p) {
            switch (a->f4 & 0xE77) {
            case 1: break;
            case 2: func_0051A7E0(c, b, p); break;
            case 4: func_0051A4F0(c, b, p); break;
            case 0x10: func_0051B010(c, b, p); break;
            case 0x20: func_0051C500(c, b, p); break;
            }
            *p *= (*p < 0.0f) ? 0.0f : s;
            if (o->type == 0x800) p[0x1C] = *p;
        }
    }
}
