#include "common.h"
extern "C" void* func_000D6BE0(u32);
struct E8 { char pad[8]; };
extern "C" void func_001F7620(void* p);
extern "C" void func_001F7630(void* p, int f);
extern "C" void* func_00539830(void* m, void* c, void* d, int sz, int n);
struct Ent { int size; int type; };
struct Self6D { char* buf; E8* arr; int count; char pad[0x4C]; char m58[4]; };
extern "C" int func_0023AAA0(void* s);
extern "C" void func_0023AB30(void* s);
extern "C" u32 func_0023AAB0(void* s);
extern "C" Ent* func_0023AAE0(void* s, u32 i);
extern "C" void func_001F7200(Self6D* self, Ent* e, E8* d, char* p, int* a, int* b);
extern "C" void func_0067EB10(char* d, Ent* s, int n);
extern "C" void func_001F7680(E8* d, char* p);
extern "C" void func_000F1AC0(void* p);
extern "C" void func_001F6D00(Self6D* self, void* src) {
    int total = 0;
    int count = 0;
    int idx = 0;
    int a;
    int b;
    if (func_0023AAA0(src) == 1) {
        func_0023AB30(src);
    }
    u32 n = func_0023AAB0(src);
    u32 i;
    for (i = 0; i < n; i++) {
        Ent* e = func_0023AAE0(src, i);
        if (e->type == 0x10000002) {
            func_001F7200(self, e, 0, 0, &a, &b);
            count += a;
            total += b;
        } else {
            count++;
            total += e->size;
        }
    }
    self->buf = (char*)func_000D6BE0(total);
    self->arr = (E8*)func_00539830(func_000D6BE0(count * 8 + 0x10), (void*)func_001F7620, (void*)func_001F7630, 8, count);
    char* p = self->buf;
    for (i = 0; i < n; i++) {
        Ent* e = func_0023AAE0(src, i);
        if (e->type == 0x10000002) {
            func_001F7200(self, e, self->arr + idx, p, &a, &b);
            idx += a;
            p += b;
        } else {
            func_0067EB10(p, e, e->size);
            func_001F7680(self->arr + idx, p);
            idx++;
            p += e->size;
        }
    }
    self->count = count;
    func_000F1AC0(self->m58);
}
