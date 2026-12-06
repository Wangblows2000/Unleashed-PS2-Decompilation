#include "common.h"
extern "C" {
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_008988D0[];
extern char* D_00872CE8;
extern s32 D_008727E0;
extern char* D_008739A0;
extern char* D_0087F7BC[];
extern u8 D_0085D140[];
extern u8 D_0084A2C0[];
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_000E5540(void* p, int n);
void TObject_Construct(void* p, void* a);
void DisplayerBase_Construct2(void* p);
void NNModel_Construct(void* p);
void NNTexList_Construct(void* p);
void func_001F94C0(void* p);
void* func_000F0130(void* a, void* b);
void func_000FE1A0(void* l, void* r);
char* func_000FDA10(void* l, int i);
void func_000FE160(void* l, void* r);
void func_003D7B70(void* p, int v, int f);
void func_000DA540(void* a, void* b, void* l);
void func_000FD0C0(void* l, int f);
}
struct L { char b[0x30]; };
extern "C" char* ClassRadarMap_Construct(char* p) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008988D0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(p, func_000E5540(D_00872CD8, 14));
    *(void**)(p + 0x1C) = D_0085D140;
    DisplayerBase_Construct2(p + 0x20);
    NNModel_Construct(p + 0x2A4);
    NNModel_Construct(p + 0x2C4);
    NNModel_Construct(p + 0x2E4);
    NNModel_Construct(p + 0x304);
    NNTexList_Construct(p + 0x324);
    NNTexList_Construct(p + 0x33C);
    *(void**)(p + 0x36C) = D_0084A2C0;
    func_001F94C0(p + 0x360);
    *(void**)(p + 0x37C) = D_0084A2C0;
    func_001F94C0(p + 0x370);
    *(s32*)p = D_008727E0;
    void* r = func_000F0130(D_00872CE8, D_0087F7BC[0]);
    if (r == 0) return p;
    L l;
    func_000FE1A0(&l, r);
    func_000FE160(&l, func_000FDA10(&l, 7));
    func_003D7B70(p + 0x2A4, *(int*)(func_000FDA10(&l, 0) + 0x14), 1);
    func_000FE160(&l, func_000FDA10(D_00872CE8 + 0xCC, 0x15));
    func_003D7B70(p + 0x2C4, *(int*)(func_000FDA10(&l, 0) + 0x14), 1);
    func_000DA540(p + 0x324, p + 0x2C4, &l);
    func_003D7B70(p + 0x2E4, *(int*)(func_000FDA10(&l, 1) + 0x14), 1);
    func_000DA540(p + 0x33C, p + 0x2E4, &l);
    func_003D7B70(p + 0x304, *(int*)(func_000FDA10(&l, 2) + 0x14), 1);
    *(s32*)(p + 0x50) = 0;
    *(s32*)(p + 0x4C) = 0;
    *(s32*)(p + 0x54) = 0;
    D_008739A0 = p;
    func_000FD0C0(&l, -1);
    return p;
}
/* ClassRadarMap_Construct was func_004E4570 (address 0x004E4570); evidence: analysis/naming/names.csv */
