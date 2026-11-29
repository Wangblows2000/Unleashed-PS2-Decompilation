#include "common.h"
struct X_00135A20 { char p0[0xC]; u32 uC; s32 u10; u32 u14; s32 u18; };
struct Y_00135A20 { char p0[0x24]; X_00135A20* p24; char p28[0x40 - 0x28]; u32 u40; s32 u44; };
struct E_00135A20 { s32 u0; char p4[4]; u32 type; Y_00135A20* pC; char p10[0x34 - 0x10]; };
struct O_00135A20 { char p0[0x60]; E_00135A20* p60; s32 n64; };
struct Out_00135A20 { const char* a; const char* b; s32 c; };
extern "C" char D_007AB750[];
extern "C" char D_007AB758[];
extern "C" void func_0067ECC8(void*, s32, u32);
extern "C" s32 func_0013FC20(X_00135A20*, s32);
extern "C" s32 func_00135A20(O_00135A20* o, s32 i, Out_00135A20* out) {
    s32 n = o->n64;
    if (i < n) {
        func_0067ECC8(out, 0, sizeof(Out_00135A20));
        E_00135A20* e = &o->p60[n - i - 1];
        switch (e->type) {
        case 0x08000100: {
            X_00135A20* x = e->pC->p24;
            if (x->u14 == 0x08000010) out->a = (const char*)(x->u18 + 0x1C);
            if (x->uC == 0x08000010) out->b = (const char*)(x->u10 + 0x1C);
            out->c = func_0013FC20(x, e->u0);
            break;
        }
        case 0x08000200: {
            out->b = D_007AB750;
            out->a = D_007AB758;
            Y_00135A20* y = e->pC;
            if (y->u40 == 0x08000010) out->a = (const char*)(y->u44 + 0x1C);
            out->c = -1;
            break;
        }
        }
        return 0;
    }
    return -1;
}
