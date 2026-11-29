#include "common.h"
struct Ent { char* name; void* p4; u16 h8; u16 hA; };
struct Item { char pad[8]; char* name; };
struct Fl { char pad[4]; u16 h4; };
struct Self {
    char pad[0x389]; u8 b389; char pad38A[0x3BC - 0x38A]; s32 f3BC;
    char pad3C0[0x3F4 - 0x3C0]; f32 f3F4; char pad3F8[0x410 - 0x3F8]; void* f410;
    char pad414[0x430 - 0x414]; Fl* f430; char pad434[4]; u16 f438; u16 f43A;
    char pad43C[0x530 - 0x43C]; char f530[0x54C - 0x530]; s32 f54C;
    char pad550[0x860 - 0x550]; char f860[4];
};
extern "C" {
extern Ent D_007C84A0[];
extern char* D_007C84C4[];
extern void* D_00872F48;
Item* func_000FDA10(void*, s32);
s32 func_00681DD8(char*, char*, s32);
void func_0024BF30(Self*, s32, s32);
void func_0025FAD0(f32, void*);
void func_002600E0(void*, f32);
void* func_001ED970(void*);
s32 func_003A0740(void*);
void func_002511F0(Self*);
}
extern "C" s32 func_00250570(f32 t, Self* self, char* name) {
    s32 len = 0;
    s32 n = self->f54C;
    for (char* c = name; *c != 0; c++, len++) {
        if (*c == 0x2E) break;
    }
    for (s32 i = 0; i < n; i++) {
        if (func_00681DD8(func_000FDA10(self->f530, i)->name, name, len) == 0) {
            Ent* e;
            Ent* found = 0;
            for (e = D_007C84A0; e->name; e++) {
                if (func_00681DD8(e->name, name, len) == 0) {
                    found = e;
                    break;
                }
            }
            func_0024BF30(self, self->f3BC + i, 1);
            func_0025FAD0(0.0f, self->f860);
            func_002600E0(self->f860, t);
            self->f3F4 = t;
            self->f410 = 0;
            if (found) {
                self->f438 = found->h8;
                self->f43A = found->hA;
                self->f410 = found->p4;
                if (found->h8 & 0x100) {
                    s32 r = func_003A0740(func_001ED970(D_00872F48));
                    switch (r) {
                    case 0:
                    case 1:
                        self->f410 = D_007C84C4[0];
                    }
                }
            } else {
                self->f438 = 0x80;
                self->f43A = 0;
                self->f410 = 0;
            }
            u16 fl = self->f430->h4;
            if (fl & 0x40) {
                self->b389 = 1;
                func_002511F0(self);
                self->b389 = 0;
            } else if (fl & 0x80) {
                self->b389 = 1;
                func_002511F0(self);
            }
            return 1;
        }
    }
    return 0;
}
