#include "common.h"
extern "C" {
extern char D_007F4C28[];
extern char D_007F4C38[];
extern char D_007F4C48[];
extern char D_007F4C58[];
extern char D_007F4C68[];
extern char D_007F4C78[];
extern char D_007F4C80[];
extern char D_007F4C90[];
extern char D_007F4980[];
extern char D_0087F7B0[];
extern f32 D_00871F50;
extern f32 D_00871F54;
extern f32 D_00871ED8;
extern f32 D_00871EDC;
extern f32 D_00871EE0;
extern f32 D_00871EE4;
extern f32 D_00871F58;
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_00217920(void*, char*);
int func_003E43A0(void*, int);
int func_00364F90();
int func_003657D0(int, int, int);
u16 func_0010CF00(u16);
char* func_0010D4F0(char*, u32);
void func_00681230(char*, char*, ...);
void func_00218D20(void*, char*, char*, char*);
void func_00218A70(void*, char*, char*, int);
void func_00348710(int, int, int, int, f32, f32);
int func_0047D8A0();
int func_0047DAA0(int);
void func_00348E40(int, int, int, f32);
void func_00348BB0(int, int, int, f32);
void func_00343AC0(int, f32);
}
struct Bs { Bs(void* s, char* n) { func_002194A0(this, s, n, D_007F4980, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };

static inline int FindIdx(int v) {
    int tbl[27] = { 0xa, 0xc, 0x80, 0x6f, 0x82, 0x12, 0x11, 0xd, 0xf, 0x81, 0x10, 0xe, 0xb, 0x0, 0x3, 0x2,
                    0x1, 0x64, 0x67, 0x70, 0x72, 0x77, 0x78, 0x73, 0x74, 0x75, 0x76 };
    for (u32 i = 0; i < 27; i++) {
        if (tbl[i] == v) return i;
    }
    return -1;
}

struct S12c3E2B80 {
    char p0[0x2DC]; int f2DC;
    char p2E0[0x31C - 0x2E0]; int f31C;
    char p320[0x34C - 0x320]; int f34C;
    char p350[0x4FC - 0x350]; char ui[0x908 - 0x4FC];
    u32 f908; int f90C; char p910[0x918 - 0x910]; int f918; char p91C[4]; int f920; int f924;
};

extern "C" void func_003E2B80(S12c3E2B80* self) {
    CSDLIB_RCPtr_CSDLIB_CScene a(self->ui, D_007F4C28);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    CSDLIB_RCPtr_CSDLIB_CScene b(self->ui, D_007F4C38);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    CSDLIB_RCPtr_CSDLIB_CScene c(self->ui, D_007F4C48);
    CSDLIB_RCPtrAbs_Construct2(&c, 0);
    CSDLIB_RCPtr_CSDLIB_CScene d(self->ui, D_007F4C58);
    CSDLIB_RCPtrAbs_Construct2(&d, 0);
    CSDLIB_RCPtr_CSDLIB_CScene e(self->ui, D_007F4C68);
    CSDLIB_RCPtrAbs_Construct2(&e, 0);
    self->f924 = 0x14;
    self->f920 = 1;
    func_00217920(self->ui, D_007F4C28);
    func_00217920(self->ui, D_007F4C38);
    func_00217920(self->ui, D_007F4C48);
    func_00217920(self->ui, D_007F4C58);
    func_00217920(self->ui, D_007F4C68);
    char* m;
    u32 id;
    int r;
    r = func_003E43A0(self, self->f918);
    id = func_0010CF00(func_003657D0(func_00364F90(), self->f90C, r));
    m = func_0010D4F0(D_0087F7B0, id);
    self->f908 = id;
    char buf[0x20];
    func_00681230(buf, D_007F4C78, *(s16*)(m + 6));
    func_00218D20(self->ui, D_007F4C38, D_007F4C80, buf);
    int idx = FindIdx(*(int*)(m + 8));
    func_00218A70(self->ui, D_007F4C38, D_007F4C90, idx);
    func_00348710(self->f31C, 0, id, 1, 256.0f, 448.0f * D_00871F50);
    if (!(s8)func_0047DAA0(func_0047D8A0())) {
        func_00348E40(self->f31C, 0, id, D_00871ED8);
        func_00348BB0(self->f31C, 0, id, D_00871EDC);
    } else {
        func_00348E40(self->f31C, 0, id, D_00871EE0);
        func_00348BB0(self->f31C, 0, id, D_00871EE4);
    }
    func_00348710(self->f34C, 0, id, 1, 256.0f, 448.0f * D_00871F54);
    if (!(s8)func_0047DAA0(func_0047D8A0())) {
        func_00348E40(self->f34C, 0, id, D_00871ED8);
        func_00348BB0(self->f34C, 0, id, D_00871EDC);
    } else {
        func_00348E40(self->f34C, 0, id, D_00871EE0);
        func_00348BB0(self->f34C, 0, id, D_00871EE4);
    }
    func_00343AC0(self->f2DC, D_00871F58);
}
