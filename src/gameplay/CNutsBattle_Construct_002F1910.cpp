#include "common.h"
extern "C" void func_002A34D0(void* p);
extern "C" void func_001F94C0(void* p);
extern "C" void func_002F3910(void* p);
extern "C" void func_002F3940(void* p);
extern "C" u8 D_00853C70[];
extern "C" u8 D_0084A2C0[];
struct T { int w[0x200]; };
extern "C" void* CNutsBattle_Construct(T* t) {
    func_002A34D0(t);
    char* s = (char*)t + 0x1B0;
    *(void**)((char*)t + 8) = D_00853C70;
    *(void**)((char*)t + 0x1DC) = D_0084A2C0;
    func_001F94C0(s + 0x20);
    *(void**)(s + 0x5C) = D_0084A2C0;
    func_001F94C0(s + 0x50);
    func_002F3910((char*)t + 0x5D0);
    func_002F3910((char*)t + 0x5E4);
    char* q = (char*)t + 0x5F8;
    do {
        func_002F3940(q);
        q += 0x10;
    } while (q < (char*)t + 0x628);
    t->w[3] = 0; t->w[4] = 0; t->w[5] = 0; t->w[6] = 0; t->w[7] = 0; t->w[8] = 0; t->w[9] = 0; t->w[10] = 0;
    t->w[11] = 0; t->w[12] = 0; t->w[13] = 0; t->w[14] = 0; t->w[15] = 0;
    t->w[18] = 0; t->w[19] = 0; t->w[16] = 0; t->w[17] = 0;
    int i = 0;
    do {
        int j = i << 2;
        i++;
        *(int*)((char*)t + j + 0x50) = 0;
        *(int*)((char*)t + j + 0xFC) = 0;
    } while (i < 0x2B);
    return t;
}
/* CNutsBattle_Construct was func_002F1910 (address 0x002F1910); evidence: analysis/naming/names.csv */
