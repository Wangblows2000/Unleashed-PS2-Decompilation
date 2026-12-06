#include "common.h"
extern "C" u8 D_0085C9E0[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_000DA210(void*);
extern "C" void func_004D6920(void*, void*, void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" void CVector_Destruct64(void*, int);
extern "C" void func_0020EE00(void*, int);
extern "C" void NNTexList_Destruct(void*, int);
extern "C" void NNOptMotionObject_Destruct(void*, int);
extern "C" void NNMotionObject_Destruct(void*, int);
extern "C" void DisplayerBase_Destruct(void*, int);
extern "C" void TObject_Destruct(void*, int);
extern "C" void* clConsoleModel_Destruct(char* t, s16 f) {
    if (t) {
        *(void**)(t + 0x1C) = D_0085C9E0;
        func_000DA210(t + 0x340);
        char* a1 = t + 0x55C;
        if (a1) {
            if (a1) {
                if (a1) {
                    char p3c[4];
                    void* p38;
                    void* p34;
                    p34 = t + 0x560;
                    p38 = *(void**)(t + 0x564);
                    func_004D6920(p3c, a1, &p38, &p34);
                }
            }
        }
        func_000D2760(t + 0x550, -1);
        char* q;
        q = t + 0x500; if (q) *(void**)(t + 0x50C) = D_0084A2C0;
        q = t + 0x4E0; if (q) *(void**)(t + 0x4EC) = D_0084A2C0;
        q = t + 0x4D0; if (q) *(void**)(t + 0x4DC) = D_0084A2C0;
        q = t + 0x458;
        if (q) {
            if (q) {
                if (q) {
                    void* a0 = *(void**)(t + 0x460);
                    if (a0) func_000D6BF0(a0);
                }
            }
        }
        CVector_Destruct64(t + 0x370, -1);
        func_0020EE00(t + 0x358, -1);
        NNTexList_Destruct(t + 0x340, -1);
        NNOptMotionObject_Destruct(t + 0x1F0, -1);
        NNMotionObject_Destruct(t + 0xB0, -1);
        DisplayerBase_Destruct(t + 0x78, -1);
        DisplayerBase_Destruct(t + 0x4C, -1);
        DisplayerBase_Destruct(t + 0x20, -1);
        TObject_Destruct(t, 0);
        if (f > 0) func_000D6BF0(t);
    }
    return t;
}
/* clConsoleModel_Destruct was func_004D5230 (address 0x004D5230); evidence: analysis/naming/names.csv */
