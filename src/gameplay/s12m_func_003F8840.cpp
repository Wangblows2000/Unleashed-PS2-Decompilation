#include "common.h"
extern "C" void __construct_array(void* p, void* ctor, void* dtor, int size, int n);
extern "C" void CVector_Construct76(void* p);
extern "C" void CVector_Destruct81(void* p);
extern "C" void CVector_Construct2(void* p);
extern "C" void CVector_Destruct(void* p);
extern "C" void func_001F94C0(void* p);
extern "C" void func_000FD090(void* p);
extern "C" void func_000FD0C0(void* p, int f);
extern "C" void func_000FE1A0(void* d, void* s);
extern "C" void* func_000EFEF0(void* p);
extern "C" void* func_000FDA10(void* p, int i);
extern "C" void func_000FE160(void* d, void* s);
extern "C" int func_0051ED40(int n);
extern "C" void* Heap_Alloc(int n, int a, int b, int c);
extern "C" void func_0051ED60(void* d, int n, void* p);
extern "C" void func_00504520(void* a, char* b, int c, int d, int e, int f, int g);
extern "C" void CTextureSwap_Construct(void* p);
extern "C" void CTextureSwap_Destruct(void* p);
extern "C" void func_00539F80(void* obj, void (*dtor)(void*), void* chain);
extern "C" void* func_00509280(void* p, void* a, int b);
extern "C" u8 D_0084A2C0[];
extern "C" char D_00877240[];
extern "C" char D_008915E8[];
extern "C" char* D_00873C08;
extern "C" s8 D_00872C60;
extern "C" char* D_00872CE8;
extern "C" f32 D_00870268;

struct L3F8840 { char pad[0x14]; void* x14; char pad2[0x2C - 0x18]; };
struct V3F8840 { char pad[0xC]; void* vt; };
struct T3F8840 { char pad[4]; char* x4; };
struct S3F8840 {
    s32 x0;
    s32 x4;
    char pad0[0xC];
    s32 x14;
    s32 x18;
    char pad1[0xC];
    T3F8840* x28;
    void* x2C;
    void* x30;
    char pad2[0xC];
    char a40[0x1000];
    V3F8840 v1040;
    V3F8840 v1050;
    V3F8840 v1060;
    char a1070[0x20];
    char pad3[4];
    f32 x1094;
    f32 x1098;
    s32 x109C;
};

static inline char* Inst() {
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, CTextureSwap_Destruct, D_008915E8);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    return D_00873C08;
}

extern "C" S3F8840* func_003F8840(S3F8840* self, s32 m, void* src) {
    L3F8840 arr[8];
    __construct_array(self->a40, CVector_Construct76, CVector_Destruct81, 0x40, 0x40);
    self->v1040.vt = D_0084A2C0;
    func_001F94C0(&self->v1040);
    self->v1050.vt = D_0084A2C0;
    func_001F94C0(&self->v1050);
    self->v1060.vt = D_0084A2C0;
    func_001F94C0(&self->v1060);
    __construct_array(self->a1070, CVector_Construct2, CVector_Destruct, 0x10, 2);
    self->x0 = 0;
    self->x4 = 0;
    self->x18 = 0;
    self->x109C = m;
    func_000FD090(&arr[0]);
    func_000FD090(&arr[1]);
    func_000FD090(&arr[2]);
    func_000FD090(&arr[3]);
    func_000FD090(&arr[4]);
    func_000FD090(&arr[5]);
    func_000FD090(&arr[6]);
    func_000FD090(&arr[7]);
    if (self->x109C == 0 || !src) {
        L3F8840 t70;
        L3F8840 t40;
        self->x1094 = D_00870268;
        self->x1098 = 2.0f;
        self->x14 = 8;
        func_000FE1A0(&t70, D_00872CE8 + 0xCC);
        func_000FE1A0(&t40, func_000EFEF0(D_00872CE8));
        func_000FE160(&arr[0], func_000FDA10(func_000FDA10(&t40, 8), 0));
        func_000FE160(&arr[1], func_000FDA10(func_000FDA10(&t40, 8), 1));
        func_000FE160(&arr[2], func_000FDA10(func_000FDA10(&t40, 8), 2));
        func_000FE160(&arr[3], func_000FDA10(func_000FDA10(&t40, 8), 3));
        func_000FE160(&arr[4], func_000FDA10(func_000FDA10(&t40, 8), 4));
        func_000FE160(&arr[5], func_000FDA10(func_000FDA10(&t40, 8), 5));
        func_000FE160(&arr[6], func_000FDA10(func_000FDA10(&t40, 8), 6));
        func_000FE160(&arr[7], func_000FDA10(func_000FDA10(&t40, 8), 7));
        func_000FD0C0(&t40, -1);
        func_000FD0C0(&t70, -1);
    } else if (self->x109C == 1 && src) {
        self->x1094 = 30.0f;
        self->x1098 = 30.0f;
        self->x14 = 1;
        func_000FE160(&arr[0], func_000FDA10(func_000FDA10(src, 1), 4));
    } else if (self->x109C == 2 && src) {
        self->x1094 = 10.0f;
        self->x1098 = 10.0f;
        self->x14 = 1;
        func_000FE160(&arr[0], func_000FDA10(func_000FDA10(src, 1), 5));
    }
    self->x2C = Heap_Alloc(func_0051ED40(self->x14), 0, 0, 0);
    func_0051ED60(&self->x28, self->x14, self->x2C);
    for (s32 i = 0; i < self->x14; i++) {
        func_00504520(arr[i].x14, self->x28->x4 + i * 0x50, 0, 0, 1, 1, 2);
    }
    self->x30 = func_00509280(Inst(), self->x28, 0);
    func_000FD0C0(&arr[7], -1);
    func_000FD0C0(&arr[6], -1);
    func_000FD0C0(&arr[5], -1);
    func_000FD0C0(&arr[4], -1);
    func_000FD0C0(&arr[3], -1);
    func_000FD0C0(&arr[2], -1);
    func_000FD0C0(&arr[1], -1);
    func_000FD0C0(&arr[0], -1);
    return self;
}
