#include "common.h"
class V36 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
struct S36 { void* vp; u32 f4; char pad[0x14-8]; char* f14; char pad2[0x1C-0x18]; V36* f1C; };
extern "C" u8 D_0084B0C0[];
extern "C" u8 D_0084B1B0[];
extern "C" u8 D_0084B0A0[];
extern "C" void func_00149EA0(char*, void*);
extern "C" void func_005396D0(void*, void*, s32, s32);
extern "C" void func_001162C0(void*, s32);
extern "C" void SQRefCounted_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" S36* SQCollectable_Destruct5(S36* self, s16 flag) {
    if (self) {
        self->vp = D_0084B0C0;
        if (!(self->f4 & 0x80000000)) func_00149EA0(self->f14 + 0x3C, self);
        if (self->f1C) ((V36*)self)->v3();
        func_005396D0((char*)self + 0x2C, (void*)func_001162C0, 8, 1);
        if (self) {
            self->vp = D_0084B1B0;
            if (self) {
                self->vp = D_0084B0A0;
                SQRefCounted_Destruct(self, 0);
            }
        }
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* SQCollectable_Destruct5 was func_001231B0 (address 0x001231B0); evidence: analysis/naming/names.csv */
