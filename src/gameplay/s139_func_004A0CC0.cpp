#include "common.h"
struct P { f32 x, y; };
struct Q { f32 x, y; int c; };
extern "C" void func_00528130(int);
extern "C" void func_00527EB0(int);
extern "C" void func_00525660(int);
extern "C" void func_00525760(int, int);
extern "C" void func_00525A30(int, Q*, int, f32);
extern "C" void func_00525EC0();
extern "C" void func_004A0CC0(f32 a) {
    if (a > 0.0f) {
        P uv[4] = { {0.0f,0.0f},{1.0f,0.0f},{0.0f,1.0f},{1.0f,1.0f} };
        Q v[4];
        int c = (int)(255.0f * a);
        for (int i = 0; i < 4; i++) {
            v[i].x = 640.0f * uv[i].x;
            v[i].y = 480.0f * uv[i].y;
            v[i].c = c;
        }
        func_00528130(1);
        func_00527EB0(0);
        func_00525660(1);
        func_00525760(1, 1);
        func_00525A30(1, v, 4, -1.0f);
        func_00525EC0();
        func_00528130(2);
        func_00527EB0(1);
    }
}
