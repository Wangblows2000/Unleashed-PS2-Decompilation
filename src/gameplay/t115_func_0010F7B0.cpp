#include "common.h"
extern "C" void func_000FD090(void* p);
extern "C" void func_000FE1A0(void* d, void* s);
extern "C" void func_000FD0C0(void* p, int f);
struct S {
    char pad[0x1C]; s32 n; char pad20[0x10];
    S() { func_000FD090(this); }
    S(void* p) { func_000FE1A0(this, p); }
    ~S() { func_000FD0C0(this, -1); }
};
extern "C" void* func_000FDA10(S* s, int i);
extern "C" void func_000FE160(S* d, void* s);
extern "C" void* func_00110A80(void* self, s32 id);
extern "C" void* func_000F0150(char* d, s32 id);
extern "C" void* func_000F00F0(char* d, int i);
extern "C" void* func_00112EE0(void* a, void* p0, void* p1, void* p2, S* l, int m, s32 k);
extern "C" char* D_00872CE8;
extern "C" s32 D_0087F7C4[];
struct Obj { char pad[0x998]; s32 m998; s32 m99C; s32 m9A0; s32 m9A4; char* m9A8; };
extern "C" int func_0010F7B0(Obj* s) {
    if (!s->m998) return 0;
    void* a = func_00110A80(s, s->m99C);
    void* b = func_000F0150(D_00872CE8, s->m99C);
    if (!a || !b) {
        s->m998 = 0;
        return 1;
    }
    S l1(b);
    S l2(func_000FDA10(&l1, 0));
    S l3;
    if (D_0087F7C4[0] == 0) {
        S t(D_00872CE8 + 0xCC);
        func_000FE160(&l3, func_000FDA10(&t, 1));
    } else {
        S t(func_000F00F0(D_00872CE8, 0));
        func_000FE160(&l3, func_000FDA10(&t, 2));
    }
    if (s->m9A8 && *(s32*)(s->m9A8 + 0x190)) return 0;
    s32 idx = s->m9A0;
    if (!(idx < l2.n)) {
        s->m998 = 0;
        return 1;
    }
    void* p0 = func_000FDA10(&l2, idx);
    void* p1 = func_000FDA10(&l2, idx + 1);
    void* p2 = func_000FDA10(&l2, idx + 2);
    s->m9A8 = (char*)func_00112EE0(a, p0, p1, p2, &l3, -1, s->m9A4);
    s->m9A0 = s->m9A0 + 3;
    return 0;
}
