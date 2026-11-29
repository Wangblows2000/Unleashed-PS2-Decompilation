#include "common.h"
extern "C" {
void func_00502D40(void*);
void* func_000D6550(int, int, int, int);
struct En116 { u8 a; u8 b; u8 p[2]; f32 f; };
struct S116J { char pad[0x270]; u32 n; u32 n2; int pad3; En116* arr; char flag; char pad2[5]; char z286; };
void func_00502C80(S116J* s, En116* src, u32 n) {
    if (s->z286) {
        func_00502D40(s);
        if (n) {
            s->n = n;
            s->n2 = n;
            s->flag = 1;
            s->arr = (En116*)func_000D6550(s->n << 3, 0, 0, 0);
            for (u32 i = 0; i < s->n; i++) {
                En116* d = &s->arr[i];
                En116* e = &src[i];
                d->a = e->a;
                d->b = e->b;
                d->f = e->f;
            }
        }
    }
}
}
