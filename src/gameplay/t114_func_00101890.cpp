#include "common.h"
struct V2 { f32 x, y; };
struct V3 { f32 x, y, z; };
struct V4 { f32 x, y, z, w; };
struct E {
    char pad0[0x40];
    f32 f40;
    char pad44[0xC];
    f32 f50;
    char pad54[0xC];
    s32 w60;
    char pad64[0xC];
    V4 v70;
    V4 v80;
    V4 v90;
    V4 vA0;
    char padb0[0x10];
};
struct W { char pad[8]; f32 f8; };
struct P {
    char pad0[8];
    s32 w8;
    char padc[0x14];
    char m20[0x44];
    f32* w64;
    char pad68[0xC];
    W* w74;
    char pad78[0xC];
    s32 w84;
    s32 w88;
    char pad8c[4];
    V4 v90;
    char pada0[0x20];
    V4 vC0;
    char padd0[0x128 - 0xD0];
    s32 n128;
    E* arr;
};
extern "C" {
extern char D_0087F750[];
void func_000FF060();
void func_000FEC80(V4*);
void func_000FEE90(E*);
void func_000FEDA0(void*);
void func_000FEE50(void*);
void func_000FEFF0();
void func_000FEED0(f32, f32, f32);
void func_000FEF30(s32);
void func_00101590(void*, V4*, s32, s32, s32*);
void func_00101120(void*, void*, void*, V4*, V4*, s32, s32);
void func_000FF050();
}
extern "C" void func_00101890(void* a, P* p, void* b, void* c2) {
    for (s32 i = 0; i < p->n128; i++) {
        s32 out;
        V4 sc;
        V4 c;
        V4 d;
        func_000FF060();
        func_000FEC80(&sc);
        func_000FEE90(&p->arr[i]);
        func_000FEDA0(p->m20);
        func_000FEE50(D_0087F750);
        func_000FEFF0();
        func_000FEED0(sc.x, sc.y, 1.0f);
        func_000FEF30((s32)p->w74->f8 + p->arr[i].w60);
        f32 s = p->arr[i].f50 + *p->w64 * p->arr[i].f40;
        func_000FEED0(s, s, 1.0f);
        c.x = p->arr[i].v80.x + p->v90.x * p->arr[i].v70.x;
        c.y = p->arr[i].v80.y + p->v90.y * p->arr[i].v70.y;
        c.z = p->arr[i].v80.z + p->v90.z * p->arr[i].v70.z;
        c.w = p->arr[i].v80.w + p->v90.w * p->arr[i].v70.w;
        func_00101590(a, &c, p->w84, p->w88, &out);
        d.x = p->arr[i].vA0.x + p->vC0.x * p->arr[i].v90.x;
        d.y = p->arr[i].vA0.y + p->vC0.y * p->arr[i].v90.y;
        d.z = p->arr[i].vA0.z + p->vC0.z * p->arr[i].v90.z;
        func_00101120(a, b, c2, &c, &d, p->w8, out);
        func_000FF050();
    }
}
