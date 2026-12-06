#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" char D_00877120[];
extern "C" char D_0087C7C0[];
extern "C" char D_00886B60[];
extern "C" char D_00886B50[];
extern "C" int D_00871B14;
extern "C" void* D_008733B4;
extern "C" u8 D_00854E30[];
extern "C" u8 D_00854E60[];
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p);
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* c);
extern "C" int func_000E5540(void* m, int k);
extern "C" void TObject_Construct(void* p, int v);
extern "C" void CMessageActor_Construct(void* p);
extern "C" void CIdPostOffice_Construct(void* p);
extern "C" void func_00109F00(void* m, int k, void* p);
extern "C" void func_00363880(void* p, void* q);
static inline char* tob(char* p) { char* r = p; if (p) r = p + 0x20; return r; }
static inline void* mgr1() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00886B60);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
static inline void* mgr2() {
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, CMessageManager_Destruct, D_00886B50);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
extern "C" char* func_003618C0() {
    char* p;
    if ((p = (char*)func_000D6BD0(100)) != 0) {
        TObject_Construct(p, func_000E5540(mgr1(), 9));
        CMessageActor_Construct(p + 0x20);
        *(void**)(p + 0x1C) = D_00854E30;
        *(void**)(p + 0x48) = D_00854E60;
        CIdPostOffice_Construct(p + 0x4C);
        *(int*)p = D_00871B14;
        char* b = tob(p);
        func_00109F00(mgr2(), 1, b);
        D_008733B4 = p;
        func_00363880(p + 0x4C, tob(p));
    }
    return p;
}
