#include "common.h"
struct G { char pad[0x184]; int f184; int f188; };
extern "C" u8 D_00859DD0[];
extern "C" u8 D_00859E00[];
extern "C" u8 D_00897D80[];
extern G* D_00872F48;
extern int D_00873774;
extern u8 D_00873770;
extern int D_0087376C;
extern "C" void func_00462440(void* p, int f);
extern "C" void func_000FAF80(void* p);
extern "C" void func_000FD0C0(void* p, int f);
extern "C" void CMessageActor_Destruct(void* p, int f);
extern "C" void TObject_Destruct(void* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" void* CsdNowLoading_Destruct(char* t, short flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_00859DD0;
        *(void**)(t + 0x48) = D_00859E00;
        func_00462440(*(void**)(t + 0x50), 1);
        if (*(u8*)(t + 0x4C)) {
            if (D_00873774 > 0) {
                if (--D_00873774 == 0) {
                    func_000FAF80(D_00897D80);
                    D_00873770 = 0;
                }
                *(u8*)(t + 0x4C) = 0;
            }
        }
        G* g = D_00872F48;
        g->f184 = 0;
        g->f188 = 0;
        D_0087376C = 0;
        func_000FD0C0(t + 0x88, -1);
        func_000FD0C0(t + 0x5C, -1);
        CMessageActor_Destruct(t + 0x20, 0);
        TObject_Destruct(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
/* CsdNowLoading_Destruct was func_004622E0 (address 0x004622E0); evidence: analysis/naming/names.csv */
