#include "common.h"
extern "C" const s32 D_00816298[];
extern "C" const s32 D_008162B8[];
extern "C" char D_008166D8[];
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Obj { char pad[0x96]; u8 b96; char pad2[0x9D - 0x97]; u8 b9D; u8 b9E; char pad3[0x6B0 - 0x9F]; char m6B0[4]; };
extern "C" void func_0050E670(Obj* p);
extern "C" void func_003E84E0(Obj* p);
extern "C" s32 func_0050FCC0(Obj* p);
extern "C" s32 func_005104D0(Obj* p);
extern "C" s32 func_00513B90(Obj* p, u8* q, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void func_00445C80(Obj* p);
extern "C" s32 func_00514570(void* p, const char* s);
extern "C" void func_005142D0(Obj* p, u8 n);
extern "C" void func_0050F970(Obj* p);
extern "C" void func_004F9340(void* m, s32 n, s32 a);
extern "C" void func_004FA2F0(void* m, s32 n, s32 a);
extern "C" void func_00513B40(Obj* p, s32 n);
extern "C" void func_00513250(Obj* p, u32* names, s32 n, u8 i);
extern "C" void CMemoryCard_Construct(void*);
extern "C" void CMemoryCard_Destruct(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_008739FC;
extern s8 D_00872C40;
extern u8 D_008759C0[];
extern u8 D_0089C060[];
static inline void* Mgr() {
    if (!D_008739FC) {
        if (!D_00872C40) {
            CMemoryCard_Construct(D_008759C0);
            __register_global_object(D_008759C0, (void*)CMemoryCard_Destruct, D_0089C060);
            D_00872C40 = 1;
        }
        D_008739FC = D_008759C0;
    }
    return D_008739FC;
}
extern "C" void func_0050B960(Obj* self) {
    u32 names[2];
    {
        u8* p = (u8*)names;
        u32 n = 8;
        if (p) {
            do {
                *p++ = 0;
            } while (--n);
        }
    }
    names[0] = D_00816298[0];
    names[1] = D_008162B8[0];
    switch (self->b96) {
    case 0:
        self->b9D = 0;
        self->b9E = 0;
        func_0050E670(self);
        func_003E84E0(self);
        self->b96++;
        break;
    case 1:
        if (!(u8)func_0050FCC0(self)) self->b96++;
        break;
    case 2:
        if (func_00513B90(self, &self->b9E, 0x40, 0x80, 0, 1, 0) == 1) {
            func_00445C80(self);
            CSDLIB_RCPtr_CSDLIB_CScene c(self->m6B0, (const char*)names[(s8)self->b9E], D_008166D8);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
            self->b96++;
        }
        break;
    case 3:
        if (func_00514570(self->m6B0, (const char*)names[(s8)self->b9E])) {
            func_005142D0(self, self->b9E);
            func_0050F970(self);
            self->b96++;
        }
        break;
    case 4:
        if (!(u8)func_005104D0(self)) self->b96++;
        break;
    case 5:
        func_004F9340(Mgr(), (s8)self->b9E, 0);
        func_004FA2F0(Mgr(), (s8)self->b9E, 0);
        func_00513B40(self, 2);
        break;
    }
    func_00513250(self, names, 2, self->b9E);
}
