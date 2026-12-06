#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_004623D0 { public: CC_004623D0(void* o); char pad[0x64]; };
struct Bx { char pad[0x20]; };
struct By { char pad[0x2C]; };
struct O : Bx, By {
    u8 b4C;
    CC_004623D0* q50;
    s32 w54;
    u8 b58, b59;
};
extern "C" {
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p);
void CMessageManager_Construct(void* p);
void CMessageManager_Destruct(void* p);
void func_00539F80(void* o, void* d, void* l);
void* func_000E5540(void* p, s32 n);
void TObject_Construct(void* p, void* x);
void CMessageActor_Construct(void* p);
void func_000FD090(void* p);
void func_000E5580(void* p, s32 n);
void func_00109ED0(void* p, By* b);
void func_001ED980(void* p, void* s);
extern void* D_00872CD8;
extern s8 D_00872C48;
extern char D_00877120[];
extern char D_00897D90[];
extern void* D_00872D88;
extern s8 D_00872D50;
extern char D_0087C7C0[];
extern char D_00897DA0[];
extern u8 D_00859DD0[];
extern u8 D_00859E00[];
extern void* D_00872F48;
extern O* D_0087376C;
O* CsdNowLoading_Construct(O* self) {
    if (D_00872CD8 == 0) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00897D90);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 1));
    CMessageActor_Construct((char*)self + 0x20);
    *(void**)((char*)self + 0x1C) = D_00859DD0;
    *(void**)((char*)self + 0x48) = D_00859E00;
    self->b4C = 0;
    self->q50 = new CC_004623D0(self);
    self->w54 = 0;
    self->b58 = 0;
    self->b59 = 0;
    func_000FD090((char*)self + 0x5C);
    func_000FD090((char*)self + 0x88);
    func_000E5580(self, 4);
    By* b = self;
    if (D_00872D88 == 0) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, (void*)CMessageManager_Destruct, D_00897DA0);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    func_00109ED0(D_00872D88, b);
    func_001ED980(D_00872F48, self);
    D_0087376C = self;
    return self;
}
}
/* CsdNowLoading_Construct was func_00462160 (address 0x00462160); evidence: analysis/naming/names.csv */
