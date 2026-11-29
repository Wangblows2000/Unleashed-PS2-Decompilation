#include "common.h"
struct P { char p0[0x20]; f32 f20, f24, f28, f2c; };
struct Q { int a; int pad[3]; struct { int p0; int s4; int s8; int sC; }* e; };
extern "C" P* func_002EDED0();
extern "C" int func_001ED750(char*, int, int);
extern "C" void func_002F3740(void*, int);
extern "C" int func_002F37E0(void*);
extern char* D_00872F48;
extern "C" int func_0037F7F0(char* a, Q* q) {
    f32 x, y;
    if (*(int*)(a + 0x9F8) == 0) {
        x = (f32)(int)func_002EDED0()->f24;
        y = (f32)(int)func_002EDED0()->f20;
    } else {
        x = (f32)(int)func_002EDED0()->f2c;
        y = (f32)(int)func_002EDED0()->f28;
    }
    x = (q->a == func_001ED750(D_00872F48, 0, 0)) ? x : y;
    func_002F3740(q->e, 0);
    q->e->s4 = 1;
    q->e->s8 = (int)x;
    q->e->sC = func_002F37E0(a + 0xBB0);
    return 1;
}
