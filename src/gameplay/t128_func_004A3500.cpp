#include "common.h"
struct V5 { f32 x, y; u32 c; f32 u, v; };
struct E { int state; char pad[0x38]; char data[4]; };
struct Obj { char pad[0x264]; E e[1][3]; };
struct Mgr { char pad[0x40]; };
extern Mgr* D_00873C08;
extern s8 D_00872C60;
extern Mgr D_00877240;
extern char D_008982E0[];
extern "C" void CTextureSwap_Construct(Mgr*);
extern "C" void CTextureSwap_Destruct();
extern "C" void func_00539F80(Mgr*, void (*)(), char*);
extern "C" int func_004A39F0(Obj*, int, int);
extern "C" f32 func_004363B0(f32, int);
extern "C" f32 func_00436400(f32, int);
extern "C" void func_00528130(int);
extern "C" void func_00527EB0(int);
extern "C" void func_00527F50(int, int, int, int);
extern "C" void func_00509500(Mgr*, char*, void*);
extern "C" void func_00525660(int);
extern "C" void func_005256E0(int, void*);
extern "C" void func_00525710(int, int, int, int);
extern "C" void func_00525760(int, int);
extern "C" void func_00525A30(f32, int, V5*, int);
extern "C" void func_00525EC0();
static inline Mgr* get() {
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(&D_00877240);
            func_00539F80(&D_00877240, CTextureSwap_Destruct, D_008982E0);
            D_00872C60 = 1;
        }
        D_00873C08 = &D_00877240;
    }
    return D_00873C08;
}
extern "C" void func_004A3500(Obj* o, int a, int b, void* tex, f32 x, f32 y, f32 w, f32 h) {
    if (o->e[a][b].state != 2) return;
    if (!func_004A39F0(o, a, b)) return;
    if (b < 0) return;
    if (y + h < 0.0f) return;
    if (480.0f < y) return;
    V5 tmpl[4] = {
        { 0.0f, 0.0f, 0xFFFFFFFF, 0.0f, 0.0f },
        { 1.0f, 0.0f, 0xFFFFFFFF, 1.0f, 0.0f },
        { 0.0f, 1.0f, 0xFFFFFFFF, 0.0f, 1.0f },
        { 1.0f, 1.0f, 0xFFFFFFFF, 1.0f, 1.0f },
    };
    V5 v[4];
    for (int i = 0; i < 4; i++) {
        v[i] = tmpl[i];
        v[i].x = x + w * v[i].x;
        v[i].y = y + h * v[i].y;
        v[i].x = func_004363B0(v[i].x, -1);
        v[i].y = func_00436400(v[i].y, -1);
    }
    func_00528130(1);
    func_00527EB0(0);
    func_00527F50(1, 6, 0, 0);
    func_00509500(get(), o->e[a][b].data, tex);
    func_00525660(1);
    func_005256E0(func_004A39F0(o, a, b), tex);
    func_00525710(0, 0, 1, 1);
    func_00525760(2, 1);
    func_00525A30(-1.0f, 1, v, 4);
    func_00525EC0();
    func_00528130(2);
    func_00527EB0(1);
}
