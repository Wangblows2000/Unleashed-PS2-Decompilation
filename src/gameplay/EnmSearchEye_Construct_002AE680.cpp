#include "common.h"
struct V { char b[16]; } __attribute__((aligned(16)));
struct Q { f32 x, y, z, w; };
extern "C" u8 D_008528E8[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F9760(void* d, void* s);
extern "C" void* func_001FE690(V* v);
extern "C" void* func_001FE9D0(V* v, s32 n, s32 t);
extern "C" s32 func_001FEE70(void* a, void* b);
extern "C" void CVector_Construct2();
extern "C" void CVector_Destruct();
extern "C" void __construct_array(void* p, void* c, void* d, s32 sz, s32 n);
struct S {
    void* vt;
    s32 n4, n8, nC, n10;
    char pad14[0x60 - 0x14];
    char v60[0xC];
    void* vt6C;
    Q q70;
    s32 n80;
    s32 n84;
    char pad88[0x90 - 0x88];
    char arr[0x80];
    s32 n110;
};
extern "C" S* EnmSearchEye_Construct(S* s, s32 a, void* v, Q* q) {
    V t1;
    V t2;
    s->vt = D_008528E8;
    s->n4 = 0;
    s->n8 = 0;
    s->nC = 0;
    s->n10 = 0;
    s->vt6C = D_0084A2C0;
    func_001F9760(s->v60, v);
    s->q70 = *q;
    s->n80 = func_001FEE70(func_001FE690(&t1), func_001FE9D0(&t2, 0x10, 0x26));
    s->n84 = a;
    __construct_array(s->arr, (void*)CVector_Construct2, (void*)CVector_Destruct, 0x10, 8);
    s->n110 = 0;
    return s;
}
/* EnmSearchEye_Construct was func_002AE680 (address 0x002AE680); evidence: analysis/naming/names.csv */
