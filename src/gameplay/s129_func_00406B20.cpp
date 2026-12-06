#include "common.h"
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void CTextureSwap_Construct(void*);
extern "C" void CTextureSwap_Destruct();
extern "C" void* func_0051ED40(void*);
extern "C" void* Heap_Alloc(void*, int, int, int);
extern "C" void func_0051ED60(void*, void*, void*);
extern "C" char* func_000FD9C0(void*, s32);
extern "C" void func_00504520(void*, void*, int, void*, int, int, int);
extern "C" s32 func_00509280(void*, void*, int);
extern "C" void func_000D6700(void*);
extern "C" char D_00877240[]; extern "C" char D_00891FD0[];
extern "C" void* D_00873C08; extern "C" s8 D_00872C60;
extern "C" s32 D_00815CA0[4];
extern "C" void func_00406B20(char* self, char* a) {
    *(char**)self = a;
    *(void**)(self + 0xC) = *(void**)(a + 0x1C);
    void* v = func_0051ED40(*(void**)(self + 0xC));
    *(void**)(self + 8) = Heap_Alloc(v, 0, 0, 0);
    func_0051ED60(self + 4, *(void**)(self + 0xC), *(void**)(self + 8));
    s32 i = 0;
    goto test;
body:
    {
        void* s2 = *(void**)(func_000FD9C0(*(void**)self, i) + 0x18);
        char* o = func_000FD9C0(*(void**)self, i);
        func_00504520(*(void**)(o + 0x14), *(char**)(*(char**)(self + 4) + 4) + i * 80, 0, s2, 1, 1, 0);
        i++;
    }
test:
    if (i < *(s32*)(self + 0xC)) goto body;
    if (!D_00873C08) {
        if (!D_00872C60) { CTextureSwap_Construct(D_00877240); func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_00891FD0); D_00872C60 = 1; }
        D_00873C08 = D_00877240;
    }
    s32 r = func_00509280(D_00873C08, *(void**)(self + 4), 1);
    s32 g = D_00815CA0[0];
    *(s32*)(self + 0x20) = r;
    if (r != g) {
        if (*(void**)(self + 8)) { func_000D6700(*(void**)(self + 8)); *(void**)(self + 8) = 0; }
        *(void**)(self + 4) = 0;
    }
}
