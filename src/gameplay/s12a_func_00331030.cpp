#include "common.h"
struct S12aG7B0 { char pad[0x14]; s32 m14; };
extern "C" S12aG7B0 D_0087F7B0;
extern "C" s32 D_00871A44;
extern "C" u8 D_00871A48;
extern "C" f32 D_00871A4C;
extern "C" void* D_00872F48;
extern "C" f32 D_008709B0;
extern "C" char D_007D4F48[];
class UnkVirt_00331030 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(f32); };
struct S12aObj34 : public UnkVirt_00331030 { char pad2[0x4C - 0x20]; u8 b0 : 1; u8 b1 : 1; };
struct S12aP4 { char pad[0x34]; S12aObj34* m34; u16 lc; };
struct S12aSelf { char pad[4]; S12aP4* p4; };
extern "C" void func_0010D640(void*);
extern "C" void func_0010D210(void*, s32);
extern "C" void func_0010D550(void*, s32);
extern "C" s32 func_0010D340(void*);
extern "C" s32 func_0010D300(void*);
extern "C" void func_001EE300(void*);
extern "C" void func_001EE310(void*, f32);
extern "C" void func_000FD460(S12aP4*, s32, s32, s32, s32);
extern "C" s32 func_000FD610(S12aP4*);
extern "C" s32 func_000FD720(S12aP4*);
extern "C" void* func_000D6BD0(u32);
extern "C" S12aObj34* TResult_Construct(void*);
extern "C" void* func_000FDA10(void*, s32);
extern "C" void ResultUi_LoadProject(S12aObj34*, void*);
extern "C" void ResultWindowUi_LoadScene(S12aObj34*, void*);
extern "C" void func_0033BAD0(S12aObj34*, void*);
extern "C" void func_0033A1B0(S12aObj34*);
extern "C" void func_005332D0(s32, s32, void*);
static inline bool s12a_ready(S12aSelf* s) {
    if (func_000FD610(s->p4) && func_000FD720(s->p4)) return true;
    return false;
}
extern "C" s32 func_00331030(S12aSelf* self) {
    u16* lc = &self->p4->lc;
    char flag = 1;
    switch (*lc) {
    case 0:
        func_0010D640(&D_0087F7B0);
        switch (D_00871A44) {
        case 0: func_0010D210(&D_0087F7B0, 0x1E); break;
        case 1: func_0010D210(&D_0087F7B0, 0x48); break;
        case 2: func_0010D550(&D_0087F7B0, 1); break;
        case 3: func_0010D550(&D_0087F7B0, 0xD); break;
        case 4: func_0010D210(&D_0087F7B0, 0x16); break;
        case 5: func_0010D210(&D_0087F7B0, 0x4C); break;
        default: func_0010D210(&D_0087F7B0, 0x58); break;
        }
        if (D_00871A48) {
            func_001EE300(D_00872F48);
            func_001EE310(D_00872F48, D_00871A4C);
        }
        if (D_0087F7B0.m14 == 0) {
            func_000FD460(self->p4, 0xB46, 0xB, 0, 0);
        } else if (func_0010D340(&D_0087F7B0)) {
            func_000FD460(self->p4, 0xB3A, 0xB, 0, 0);
        } else {
            func_000FD460(self->p4, 0xB3B, 0xB, 0, 0);
        }
        while (!s12a_ready(self)) {
            flag = 0;
            *lc = 0x26D;
    case 0x26D:
            if (flag == 0) return 1;
        }
        {
            void* m = func_000D6BD0(0x1F4);
            if (m) m = TResult_Construct(m);
            self->p4->m34 = (S12aObj34*)m;
        }
        if (!func_0010D340(&D_0087F7B0) && !func_0010D300(&D_0087F7B0)) {
            ResultUi_LoadProject(self->p4->m34, func_000FDA10(func_000FDA10(self->p4, 4), 0));
        }
        ResultWindowUi_LoadScene(self->p4->m34, func_000FDA10(func_000FDA10(self->p4, 4), 1));
        if (func_0010D340(&D_0087F7B0)) {
            func_0033BAD0(self->p4->m34, func_000FDA10(func_000FDA10(self->p4, 4), 3));
        } else {
            func_0033BAD0(self->p4->m34, func_000FDA10(func_000FDA10(self->p4, 4), 2));
        }
        self->p4->m34->v2(D_008709B0);
        self->p4->m34->b1 = 1;
        flag = 0;
        *lc = 0x281;
    case 0x281:
        if (flag == 0) return 1;
        func_0033A1B0(self->p4->m34);
        for (;;) {
            func_005332D0(6, 0x1E, D_007D4F48);
            flag = 0;
            *lc = 0x288;
    case 0x288:
            if (flag == 0) return 1;
        }
    }
    *lc = 0;
    return 3;
}
