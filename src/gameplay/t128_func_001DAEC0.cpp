#include "common.h"
extern f32 D_00872F28;
extern u32 D_00872F3C;
extern "C" int func_00184920();
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" u32 func_001E98B0(int);
extern "C" f32 func_001E5860(char*);
static inline f32 F(int h, int id) {
    int a;
    f32 b;
    if (func_00167510(h, &a, &b, id)) return b * func_00167660(a);
    return D_00872F28;
}
static inline u32 I0(int h, int id) {
    int a;
    f32 b;
    if (func_00167510(h, &a, &b, id)) return b * (f32)func_001E98B0(a);
    return D_00872F3C;
}
static inline u32 I(int h, int id) { return I0(h, id); }
extern "C" f32 func_001DAEC0(char* o, int, int flag) {
    f32 r;
    if (!flag && !func_00184920()) {
        f32 arr[4];
        char* c = (char*)arr;
        u32 n = 16;
        if (c) {
            while (n) {
                *c = 0;
                n--;
                c++;
            }
        }
        arr[0] = F(*(int*)(o + 0x114), 0xB7);
        arr[1] = F(*(int*)(o + 0x114), 0xB8);
        arr[2] = F(*(int*)(o + 0x114), 0xB9);
        arr[3] = F(*(int*)(o + 0x114), 0xBA);
        u32 k = I(*(int*)(o + 0x114), 0x135);
        f32 v = arr[*(int*)(o + 0xE08) - k];
        if (v > 0.0f) r = v - 0.2f;
        else r = F(*(int*)(o + 0x114), 0xB4);
    } else {
        r = F(*(int*)(o + 0x114), 0xB4);
    }
    if (flag) r *= F(*(int*)(o + 0x114), 0xBC);
    f32 m = F(*(int*)(o + 0x114), 0xB5);
    r = (r < m) ? r : m;
    return r * (1.0f - func_001E5860(o));
}
