#include "common.h"
extern "C" u8 D_00861EB0[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_0084BD20[];
extern "C" void func_00169AF0(void* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" void* CVector_Destruct96(char* t, short fl) {
    if (t) {
        *(void**)t = D_00861EB0;
        if (t + 0xD0) *(void**)(t + 0xDC) = D_0084A2C0;
        if (t + 0xC0) *(void**)(t + 0xCC) = D_0084A2C0;
        if (t + 0xB0) *(void**)(t + 0xBC) = D_0084A2C0;
        if (t + 0x90) *(void**)(t + 0x9C) = D_0084A2C0;
        if (t + 0x70) *(void**)(t + 0x7C) = D_0084A2C0;
        if (t) {
            *(void**)t = D_0084BD20;
            func_00169AF0(t, 0);
        }
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
/* CVector_Destruct96 was func_00694F50 (address 0x00694F50); evidence: analysis/naming/names.csv */
