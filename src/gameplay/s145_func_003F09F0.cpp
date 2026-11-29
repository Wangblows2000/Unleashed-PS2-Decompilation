#include "common.h"
extern "C" int func_00420340();
extern "C" int func_00420540(int);
extern "C" int func_00420550(int);
extern "C" int func_0041FB40(int, int);
extern "C" int func_0041FFB0(int, int);
extern "C" int func_00420080(int, int);
extern "C" int func_00420150(int, int);
extern "C" int func_00420220(int, int);
extern "C" int func_0010CEE0(int);
extern "C" int func_00364F90();
extern "C" int func_0036CAC0(int, int);
struct E { u16 a, b; };
extern "C" int func_003F09F0(E* arr, u32 n, int k1, int k2) {
    u32 i = 0;
    int s1;
    u32 s;
    goto t1;
b1:
    if (k1 == arr[i].a) { if (k2 == arr[i].b) goto found; }
    i++;
t1:
    if (i < n) goto b1;
    return 0;
found:
    s = 0;
    goto t2;
b2:
    {
        int v = 0;
        s1 = arr[s].b;
        switch (arr[s].a) {
        case 2: v = func_0041FB40(func_00420550(func_00420340()), s1); break;
        case 5: v = func_0041FFB0(func_00420540(func_00420340()), s1); break;
        case 6: v = func_00420080(func_00420540(func_00420340()), s1); break;
        case 7: v = func_00420150(func_00420540(func_00420340()), s1); break;
        case 8: v = func_00420220(func_00420540(func_00420340()), s1); break;
        case 9: s1 = func_0010CEE0(s1); v = func_0036CAC0(func_00364F90(), (u16)s1); break;
        }
        if (!v) return 0;
        s++;
    }
t2:
    if (s < n) goto b2;
    return 1;
}
