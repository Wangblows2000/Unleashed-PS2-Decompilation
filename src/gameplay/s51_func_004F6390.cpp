#include "common.h"
extern "C" void func_00286410(void*);
extern "C" void func_002865A0(void*, int);
extern "C" char D_0084A140[];
extern "C" char D_0084A130[];
extern "C" char D_00851E50[];
extern "C" char D_0085D4F0[];
extern "C" void* func_004F6390(void** s) {
    void** m = s + 1;
    *s = D_0084A140;
    func_00286410(m);
    *m = D_0084A130;
    func_002865A0(m, 0);
    *s = D_00851E50;
    s[3] = 0;
    s[4] = 0;
    *s = D_0085D4F0;
    s[5] = 0;
    s[6] = 0;
    return s;
}
