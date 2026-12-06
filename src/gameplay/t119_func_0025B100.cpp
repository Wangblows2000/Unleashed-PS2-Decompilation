#include "common.h"
struct Vv { char b[16]; };
extern "C" {
void* func_000D6BD0(unsigned int);
void* func_000FDA10(void* n, s32 i);
char* func_000EA5D0(void* n);
s32 func_000EA5C0(void* n);
void func_00440CD0(void* s);
s32 func_0025B370(void* s, char* p);
void func_000DA520(void* a, void* b, void* c);
s32 func_000EAF00(void* n);
void func_0039C850(void* a, s32 n, void* s, s32 z);
void func_0025B360(void* a, s32 b);
char* Heap_Alloc(s32 n, s32 a, s32 b, s32 c);
void func_0039C910(void* a, s32 i, char* p, s32 q);
s32 func_00239D70(void* n);
void func_006819D8(char* d, s32 s);
void CVector_Construct3(Vv*, f32, f32, f32);
void func_001EF1E0(void* s, Vv* v);
void CVector_Destruct(Vv*, int);
void* func_000E59B0();
void* func_000D3110(void*, int);
extern char D_0075DFC0[];
}
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_DisplayerBase { public: char pad[0x2C]; CC_DisplayerBase(void*, void*, void*); };
class UnkVirt_0025B100 { public: virtual void v0(); virtual void v1(); virtual void v2(char* p); };
extern "C" void func_0025B100(char* self, void* node) {
    char* n3 = func_000EA5D0(func_000FDA10(func_000FDA10(func_000FDA10(node, 0), 0), 0));
    void* s1 = func_000FDA10(func_000FDA10(node, 1), 0);
    void* s0 = func_000FDA10(func_000FDA10(node, 2), 0);
    func_00440CD0(self);
    *(s32*)(self + 0x298) = func_0025B370(self, func_000EA5D0(func_000FDA10(func_000FDA10(func_000FDA10(node, 0), 0), 1)) + 0x20);
    ((UnkVirt_0025B100*)(self + 0x110))->v2(n3);
    func_000DA520(self + 0x270, self + 0x110, s0);
    *(s32*)(self + 0x288) = func_000EAF00(s1);
    func_0039C850(self + 0x110, *(s32*)(self + 0x288), self, 0);
    func_0025B360(self + 0x110, *(s32*)(self + 0x298));
    *(char**)(self + 0x294) = Heap_Alloc(*(s32*)(self + 0x288) << 5, 0, 0, 0);
    for (int i = 0; i < *(s32*)(self + 0x288); i++) {
        char* a = func_000EA5D0(func_000FDA10(s1, i));
        func_0039C910(self + 0x110, i, a, func_000EA5C0(func_000FDA10(s1, i)));
        func_006819D8(*(char**)(self + 0x294) + (i << 5), func_00239D70(func_000FDA10(s1, i)));
    }
    Vv v;
    CVector_Construct3(&v, 0.0f, 0.0f, 0.0f);
    func_001EF1E0(self, &v);
    CVector_Destruct(&v, -1);
    if (*(void**)(self + 0x28C) == 0) {
        *(void**)(self + 0x28C) = new CC_DisplayerBase(self, func_000D3110(func_000E59B0(), 2), D_0075DFC0);
    }
}
