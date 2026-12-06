#include "common.h"
struct Obj { char pad[0x10]; };
extern Obj D_00877240[];
extern void* D_00873C08;
extern s8 D_00872C60;
extern char D_008982E0[];
extern "C" const s32 D_00815CA0[];
struct Ent { char pad[0x50]; };
struct Lst { s32 n; Ent* p; };
struct It { char pad[0x14]; s32 w14; s32 w18; };
struct El {
    s32 w0;
    s32 w4;
    char m8[0x1C];
    s32 w24;
    char pad28[0xC];
    Lst* w34;
    void* p38;
    s32 w3C;
};
struct S4A { char pad[0x264]; El el[1][3]; };
extern "C" void* func_0051ED40(s32);
extern "C" void* Heap_Alloc(void*, s32, s32, s32);
extern "C" void func_0051ED60(Lst**, s32, void*);
extern "C" It* func_000FD9C0(void*, s32);
extern "C" void func_00504520(s32, Ent*, s32, s32, s32, s32, s32);
extern "C" void CTextureSwap_Construct(void* o);
extern "C" void CTextureSwap_Destruct();
extern "C" void func_00539F80(void* o, void* f, void* d);
extern "C" s32 func_00509280(void*, Lst*, s32);
extern "C" void func_000D6700(void*);
extern "C" void func_004A31E0(S4A* s, s32 i, s32 j) {
    El& e = s->el[i][j];
    if (e.w0 != 1) return;
    s32 k;
    s32 n = e.w24;
    void* q = Heap_Alloc(func_0051ED40(n), 0, 0, 0);
    e.p38 = q;
    func_0051ED60(&e.w34, n, q);
    for (k = 0; k < n; k++) {
        s32 x = func_000FD9C0(e.m8, k)->w18;
        func_00504520(func_000FD9C0(e.m8, k)->w14, &e.w34->p[k], 0, x, 1, 1, 0);
    }
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_008982E0);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    e.w3C = func_00509280(D_00873C08, e.w34, 1);
    if (e.w3C != D_00815CA0[0]) {
        if (e.p38) {
            func_000D6700(e.p38);
            e.p38 = 0;
        }
        e.w34 = 0;
    }
    e.w0 = 2;
}
