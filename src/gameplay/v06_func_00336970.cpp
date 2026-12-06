#include "common.h"
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, s32 n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
struct Bs { Bs(void* s, const char* a, const char* b, s32 n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b, s32 n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
struct Mgr { char b[0x20]; };
struct W { u32 d[4]; };
extern Mgr D_00874C40;
extern W D_00886960;
extern Mgr* D_00872CC0;
extern s8 D_00872C34;
extern "C" void func_000E1670(Mgr* m);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W* b);
inline Mgr* GetMgr() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_00886960);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
struct Info { char pad[8]; u32 flags; };
extern "C" Info* func_000E19A0(Mgr* m);
extern "C" char D_007D52D8[], D_007D5238[], D_007D5248[], D_007D5258[];
extern "C" char D_007D52E8[], D_007D4FB8[], D_007D52F0[];
struct S {
    char pad0[0x4C]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; char pad1[0x6C - 0x4D]; s32 cur;
    char pad2[0x1D8 - 0x70]; char ui[4];
};
extern "C" void func_003367D0(S* self);
extern "C" s32 func_002173B0(void* p, const char* n);
extern "C" void func_002C5C30(s32 a, s32 b, s32 c, s32 d);
inline bool allReady(S* self, const char** t) {
    for (s32 i = 0; t[i]; i++) {
        if (!func_002173B0(self->ui, t[i])) return false;
    }
    return true;
}
inline void showSel(S* self, s32 sel) {
    const char* t2[3] = { D_007D5248, D_007D5258, 0 };
    for (s32 i = 0; t2[i]; i++) {
        if (i == sel) {
            CSDLIB_RCPtr_CSDLIB_CScene l(self->ui, t2[i], D_007D52E8, 1);
            CSDLIB_RCPtrAbs_Construct2(&l, 0);
        } else {
            CSDLIB_RCPtr_CSDLIB_CScene l(self->ui, t2[i], D_007D4FB8, 1);
            CSDLIB_RCPtrAbs_Construct2(&l, 0);
        }
    }
}
extern "C" void func_00336970(S* self) {
    if (self->b0) return;
    func_003367D0(self);
    if (self->b2) return;
    const char* t1[3] = { D_007D52D8, D_007D5238, 0 };
    if (!allReady(self, t1)) return;
    s32 sel = self->cur;
    if (func_000E19A0(GetMgr())->flags & 0xC0) sel = (sel + 1) % 2;
    if (sel != self->cur) {
        self->cur = sel;
        showSel(self, sel);
        func_002C5C30(0xF03A9, 0x10, 1, 0);
    }
    s32 c = self->cur;
    if (c < 0) return;
    if (func_000E19A0(GetMgr())->flags & 1) {
        const char* t3[2] = { D_007D5248, D_007D5258 };
        CSDLIB_RCPtr_CSDLIB_CScene l(self->ui, t3[c], D_007D52F0, 1);
        CSDLIB_RCPtrAbs_Construct2(&l, 0);
        self->b2 = 1;
        func_002C5C30(0x1003A9, 0x10, 1, 0);
    }
}
