#include "common.h"
extern "C" char D_007F1200[], D_007EFF90[], D_007EFFD0[], D_007F0760[], D_007EFEE8[], D_007EFF88[];
extern s32 D_00871CC8, D_00871CCC, D_00871CD0;
extern "C" int func_00681890(void* a, void* b);
extern "C" void func_00217920(void* a, void* b);
extern "C" void* func_002864C0(void* p);
extern "C" void func_00287F60(void* p, void* c);
extern "C" void func_002C5C30(int, int, int, int);
struct CD_00286430 { virtual ~CD_00286430(); unsigned unk4; };
struct CSDLIB_RCPtr_CSDLIB_CScene : CD_00286430 { ~CSDLIB_RCPtr_CSDLIB_CScene() {} };
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_00218A10(void* s, void* a);
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_002194A0(void* s, void* a, void* b, int n);
struct Obj { char pad[0x1C4]; char s[0x1108]; int f12CC, f12D0, f12D4; };
struct Self { char pad[0x50]; Obj* o; };
struct Msg { char pad[0x10]; void* name; };
extern "C" int func_003B6780(Self* self, Msg* m) {
    if (!func_00681890(m->name, D_007F1200)) {
        func_00217920(self->o->s, D_007F0760);
        func_002194A0(self->o->s, D_007F0760, D_007EFEE8, 3);
        self->o->f12CC = 0;
        self->o->f12D0 = 0;
        self->o->f12D4 = 0x10;
        { CSDLIB_RCPtr_CSDLIB_CScene o = func_00218A10(self->o->s, D_007F0760); func_00287F60(func_002864C0(&o), &D_00871CC8); }
    } else if (!func_00681890(m->name, D_007EFF90)) {
        self->o->f12CC = 1;
        self->o->f12D0 = 0;
        self->o->f12D4 = 8;
        { CSDLIB_RCPtr_CSDLIB_CScene o = func_00218A10(self->o->s, D_007F0760); func_00287F60(func_002864C0(&o), &D_00871CCC); }
    } else if (!func_00681890(m->name, D_007EFFD0)) {
        func_002194A0(self->o->s, D_007F0760, D_007EFF88, 1);
        { CSDLIB_RCPtr_CSDLIB_CScene o = func_00218A10(self->o->s, D_007F0760); func_00287F60(func_002864C0(&o), &D_00871CD0); }
        self->o->f12CC = 2;
        func_002C5C30(0x1C04A9, 0x10, 1, 0);
    }
    return 1;
}
