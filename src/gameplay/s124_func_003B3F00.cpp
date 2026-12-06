#include "common.h"
extern "C" {
void TMainTask_Construct(void* p);
void TMainTask_Destruct();
void func_00539F80(void* p, void* a, void* b);
int func_000E5540(void* p, int n);
void TObject_Construct(void* p, int v);
void CMessageActor_Construct(void* p);
void* func_000D6BD0(unsigned int);
void* CVector_Construct66(void* p, void* self, void* a);
void func_003B4120(void* p);
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct();
void func_00109ED0(void* p, void* q);
}
extern u8 D_00877120[]; extern u8 D_00890F90[];
extern u8 D_0087C7C0[]; extern u8 D_00890FA0[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern void* D_00872D88;
extern s8 D_00872D50;
extern u8 D_008562B0[]; extern u8 D_008562E0[];
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct Obj { char pad[0x12E0]; };
extern "C" char* CsdDisp_Construct(char* self, void* a) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00890F90);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 0xC));
    CMessageActor_Construct(self + 0x20);
    *(void**)(self + 0x1C) = D_008562B0;
    *(void**)(self + 0x48) = D_008562E0;
    *(u8*)(self + 0x4C) = 0;
    void* p = new Obj;
    if (p) p = CVector_Construct66(p, self, a);
    *(void**)(self + 0x50) = p;
    func_003B4120(p);
    char* s0 = self;
    if (self) s0 = self + 0x20;
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, (void*)CMessageManager_Destruct, D_00890FA0);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    func_00109ED0(D_00872D88, s0);
    return self;
}
/* CsdDisp_Construct was func_003B3F00 (address 0x003B3F00); evidence: analysis/naming/names.csv */
