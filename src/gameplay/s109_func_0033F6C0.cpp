#include "common.h"
extern "C" u8 D_00854910[], D_00853DC0[], D_00853DD0[];
extern "C" void func_003432D0(void*);
extern "C" void func_0033FF80(void*);
extern "C" void func_0034C480(void*, int);
extern "C" void func_0034C2C0(void*, int);
extern "C" void DisplayerBase_Destruct(void*, int);
extern "C" void CFontDataBase_Destruct3(void*, int);
extern "C" void func_002FC570(void*, int);
extern "C" void TObject_Destruct(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" char* CConverse_vfunc00(char* t, short flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_00854910;
        func_003432D0(t);
        func_0033FF80(t);
        if (t + 0xB4) {
            if (t + 0xB4) func_0034C480(t + 0xB4, 0);
        }
        if (t + 0xA8) {
            if (t + 0xA8) func_0034C2C0(t + 0xA8, 0);
        }
        DisplayerBase_Destruct(t + 0x68, -1);
        CFontDataBase_Destruct3(t + 0x38, -1);
        if (t + 0x20) {
            *(void**)(t + 0x20) = D_00853DC0;
            if (t + 0x2C) {
                if (t + 0x2C) func_002FC570(t + 0x2C, 0);
            }
            if (t + 0x20) *(void**)(t + 0x20) = D_00853DD0;
        }
        TObject_Destruct(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
/* CConverse_vfunc00 was func_0033F6C0 (address 0x0033F6C0); evidence: analysis/naming/names.csv */
