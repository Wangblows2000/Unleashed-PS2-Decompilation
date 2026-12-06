#include "common.h"
extern "C" u8 D_00873498;
extern "C" u8 D_00871CA8;
extern "C" u8 D_00871CAC;
extern "C" char D_007F1088[];
class UnkVirt_003B39B0 { public: char pad[0x10]; virtual void v0(); virtual void v1(); virtual void v2(); virtual int v3(); };
struct Flags_003B39B0 { u8 rest : 6; u8 f6 : 1; u8 f7 : 1; };
static inline void Set(Flags_003B39B0* f, u8 v) { f->f6 = v; f->f7 = v; }
struct Obj_003B39B0 {
    char pad0[0x192];
    u8 u192;
    char pad193[0x194 - 0x193];
    s32 u194;
    char pad198[0x8D8 - 0x198];
    Flags_003B39B0 fl;
    char pad8D9[0xA24 - 0x8D9];
    s32 cnt;
    UnkVirt_003B39B0* p;
    char padA2C[0xBF0 - 0xA2C];
    s32 state;
};
extern "C" void* func_00364F90();
extern "C" int func_003654E0(void*);
extern "C" int func_003653E0(void*);
extern "C" void func_00365470(void*, int);
extern "C" void func_003DF3A0(Obj_003B39B0*);
extern "C" void Mainframe_PlayAnimation(Obj_003B39B0*, void*);
extern "C" void func_003E4880(Obj_003B39B0*, void*);
extern "C" void func_0046C2B0(Obj_003B39B0*);
extern "C" void func_003B3320(Obj_003B39B0*);
extern "C" void func_0050B050(Obj_003B39B0*);
extern "C" void func_00217220(void*);
extern "C" void func_003E5100(Obj_003B39B0*, int);
extern "C" void func_00468EE0(Obj_003B39B0*);
extern "C" void func_003B39B0(Obj_003B39B0* self) {
    int st = func_003654E0(func_00364F90());
    int mode = func_003653E0(func_00364F90());
    if (mode == 1) {
        if (st == 1) {
            if (!self->fl.f7) self->fl.f7 = 1;
        }
        if (self->fl.f7) {
            if (self->p) {
                if (self->p->v3()) {
                    self->fl.f6 = 1;
                    if (--self->cnt <= 0) {
                        func_003DF3A0(self);
                        self->cnt = 0;
                    }
                }
            } else {
                self->fl.f6 = 1;
                if (--self->cnt <= 0) {
                    func_003DF3A0(self);
                    self->cnt = 0;
                }
            }
        } else {
            self->cnt = 2;
        }
    } else {
        Set(&self->fl, 0);
    }
    if (mode == 2) {
        switch (st) {
        case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35:
            if (self->state == 2) {
                Mainframe_PlayAnimation(self, D_007F1088);
                func_003E4880(self, D_007F1088);
            }
            if (self->state == 0) func_0046C2B0(self);
            if (self->state == 4) func_0046C2B0(self);
            self->state = 3;
            break;
        }
    }
    if (mode == 3 || D_00873498) func_003B3320(self);
    if (mode == 3) func_0050B050(self);
    if (mode == 3) {
        switch (st) {
        case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35:
            if (D_00871CA8) self->state = 0;
            else self->state = 4;
            break;
        }
        if (D_00871CAC && !self->u192) {
            func_00217220((char*)self + 0x3EC);
            func_00217220((char*)self + 0x430);
        }
    }
    if (mode == 1) {
        if (self->u194 == 0) {
            if (st == 0xA) func_003E5100(self, 1);
            if (st == 0xB) func_003E5100(self, 0);
        }
        switch (st) {
        case 0xA: case 0xB:
            self->state = 2;
        }
    }
    if (mode == 7) self->state = 2;
    if (func_003654E0(func_00364F90()) == 2) {
        if (mode == 1) {
            if (self->state == 3) func_00468EE0(self);
            self->state = 2;
            func_00365470(func_00364F90(), 0x5D);
        }
        if (mode == 2) {
            if (self->state == 2) {
                Mainframe_PlayAnimation(self, D_007F1088);
                func_003E4880(self, D_007F1088);
            }
            if (self->state == 0) func_0046C2B0(self);
            if (self->state == 4) func_0046C2B0(self);
            self->state = 3;
            func_00365470(func_00364F90(), 0x5D);
        }
        if (mode == 3) {
            if (D_00871CA8) self->state = 0;
            else self->state = 4;
            func_00365470(func_00364F90(), 0x5D);
        }
    }
}
