#include "common.h"
struct P { f32 a; int b; };
struct G { char pad[0x6F8]; void* o; };
extern "C" G* D_00872CE8;
extern "C" f32 D_008702D4;
extern "C" void func_00298E00(void*, int, P);
extern "C" void func_00298C50(void*, int, int);
extern "C" void func_00298C30(void*, P);
extern "C" void func_0026E6B0(char* self) {
    if (*(int*)(self + 0x1A0) != -1) {
        void* o = D_00872CE8->o;
        if (o) {
            P p;
            p.a = D_008702D4;
            p.b = 0;
            func_00298E00(o, *(int*)(self + 0x1A0), p);
            func_00298C50(o, *(int*)(self + 0x1A0), 0);
            func_00298C30(o, p);
            *(int*)(self + 0x1A0) = -1;
        }
    }
}
