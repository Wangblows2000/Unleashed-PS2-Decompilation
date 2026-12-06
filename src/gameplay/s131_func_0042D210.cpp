#include "common.h"
extern "C" int func_0042D9C0(void*, void*);
extern "C" void func_0042DB30(void*);
extern "C" void func_000FE160(void*, void*);
extern "C" void* func_000D6BD0(int);
extern "C" void* TChipTalk_Construct(void*);
extern "C" void func_003F46F0(void*, int, int);
extern "C" void func_000FD090(void*);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void func_003F4700(void*, void*);
struct S { void* p0; s16 h4; s8 b6; char p7; int n8; int nC; char p10[0x2C]; void* o3C; };
extern "C" void func_0042D210(S* self, void* a, void* b) {
    if (func_0042D9C0(self, b)) {
        if (self->n8 != 0x65) {
            self->p0 = 0;
            self->h4 = -1;
            self->b6 = 0;
            self->n8 = 0;
            self->nC = 0;
            self->o3C = 0;
            func_0042DB30(self);
            func_000FE160((char*)self + 0x10, a);
            self->o3C = b;
        }
        void* p = func_000D6BD0(0x110);
        if (p) p = TChipTalk_Construct(p);
        self->p0 = p;
        func_003F46F0(p, 1, 0x96);
        char loc[0x30];
        func_000FD090(loc);
        func_000FE160(loc, func_000FDA10(a, 0));
        if (*(int*)(loc + 0x1C) < 2) {
            func_000FD0C0(loc, -1);
        } else {
            func_003F4700(self->p0, loc);
            func_000FD0C0(loc, -1);
        }
    }
}
