#include "common.h"
extern "C" void func_002AF3C0(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AFBD0(void*, int);
extern "C" void func_002AF400();
extern char D_0087C600[];
extern char D_00890D30[];
extern char D_00872CEC;
extern void* D_00873234;
struct T { char p[0x28]; unsigned char b28; char q[3]; int f2c; int f30; };
extern "C" void func_00387C50(T* o) {
    if (o->b28) {
        if (o->f2c != -1) {
            if (D_00873234 == 0) {
                if (D_00872CEC == 0) {
                    func_002AF3C0(D_0087C600);
                    func_00539F80(D_0087C600, (void*)func_002AF400, D_00890D30);
                    D_00872CEC = 1;
                }
                D_00873234 = D_0087C600;
            }
            func_002AFBD0(D_00873234, o->f2c);
        }
        o->f2c = -1;
        o->f30 = 0;
        o->b28 = 0;
    }
}
