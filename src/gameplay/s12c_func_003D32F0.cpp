#include "common.h"
struct Mtx { f32 m[16]; };
class C_Cam { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual Mtx* v7(); };
extern "C" {
void func_005182E0(Mtx*, Mtx*);
void func_00518310(Mtx*, Mtx*);
void func_00520C30(Mtx*);
void func_000DAB50(void*);
void func_00525660(int);
void func_00525710(int, int, int, int);
void func_00527F50(int, int, int, int);
void func_00528130(int);
void func_00527EB0(int);
void func_000DA6D0(void*, int, int, int);
int func_000DA3B0(void*);
void func_005256E0(int, int);
void func_00526050(int, int, int, int);
void func_005188A0(Mtx*, Mtx*, f32, f32, f32);
void Matrix4_Multiply(Mtx*, Mtx*, Mtx*);
void func_00525F00(Mtx*);
void func_005265A0(int, void*, int);
void func_005267A0();
extern C_Cam* D_00872CAC;
extern f32 D_00891300[];
}
struct Vtx { f32 x, y, z; u32 c; char pad[8]; };
struct Elem {
    f32 pos[16][4];
    Vtx v[4];
    char pad160[0x20];
    f32 a[16];
    char pad1C0[8];
    u8 on;
    u8 mode;
    char pad1CA[6];
};
struct S12c3D32F0 { char pad[0x50]; Elem e[32]; char pad3A50[0x58]; char obj[1]; };

extern "C" void func_003D32F0(S12c3D32F0* self) {
    Mtx* cam = D_00872CAC->v7();
    Mtx m140;
    Mtx m100;
    Mtx mC0;
    Mtx m80;
    s32 k;
    s32 i;
    s32 pass;
    Elem* e;
    func_005182E0(&m100, cam);
    m100.m[14] = 1.0f;
    m100.m[13] = 0.0f;
    m100.m[12] = 0.0f;
    func_00518310(&mC0, &m100);
    func_00520C30(&m80);
    func_000DAB50(self->obj);
    func_00525660(0);
    func_00525710(0, 0, 0, 0);
    func_00527F50(1, 6, 0x20, 0);
    func_00528130(2);
    func_00527EB0(0);
    f32 h = 0.35f;
    for (pass = 0; pass < 2; pass++) {
        func_000DA6D0(self->obj, 0, 0, pass);
        func_005256E0(func_000DA3B0(self->obj), pass);
        if (pass != 0) h *= 0.45f;
        func_00526050(4, 1, 0, 0);
        e = self->e;
        f32 nh = -h;
        for (k = 0; k < 32; k++, e++) {
            if (!e->on || !e->mode) continue;
            e->v[0].x = nh; e->v[0].y = h; e->v[0].z = 0.0f;
            e->v[1].x = nh; e->v[1].y = nh; e->v[1].z = 0.0f;
            e->v[2].x = h; e->v[2].y = h; e->v[2].z = 0.0f;
            e->v[3].x = h; e->v[3].y = nh; e->v[3].z = 0.0f;
            for (i = 0; i < 16; i++) {
                u32 c;
                u32 m = e->on & 7;
                if (m == 2) {
                    e->v[0].c = e->v[1].c = e->v[2].c = e->v[3].c = 0x1166FF00;
                } else if (m == 1) {
                    e->v[0].c = e->v[1].c = e->v[2].c = e->v[3].c = 0x11661100;
                } else if (m == 3) {
                    e->v[0].c = e->v[1].c = e->v[2].c = e->v[3].c = 0xFF000000;
                }
                if (e->mode == 3) {
                    f32 v = e->a[i];
                    v = v + 0.1f * -v;
                    e->a[i] = v;
                    if (v < 0.0f) e->a[i] = 0.0f;
                    if (e->a[0] < 0.1f) {
                        e->mode = 0;
                        e->on = 0;
                        break;
                    }
                    c = (u32)(255.0f * e->a[i]);
                } else {
                    c = (u32)(255.0f * D_00891300[i]);
                }
                e->v[0].c |= (e->v[1].c |= (e->v[2].c |= (e->v[3].c |= c)));
                func_00520C30(&m140);
                func_005188A0(&m140, &m140, e->pos[i][0], e->pos[i][1], e->pos[i][2]);
                Matrix4_Multiply(&m80, cam, &m140);
                Matrix4_Multiply(&m80, &m80, &mC0);
                func_00525F00(&m80);
                func_005265A0(1, e->v, 4);
                if (!pass) break;
            }
        }
        func_005267A0();
    }
}
