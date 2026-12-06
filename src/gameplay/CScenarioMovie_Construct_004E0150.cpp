#include "common.h"
struct Self {
    u32 w0;
    char pad4[0x1C - 4];
    void* vt1C;
    char a20[0x4C - 0x20];
    s32 n4C;
    s32 n50;
    s32 n54;
    s32 n58;
    s32 n5C;
    s32 n60;
    s32 n64;
    char a68[0x94 - 0x68];
    void* p94;
    s32 n98;
    s32 n9C;
    char aA0[4];
    s32 nA4;
};
struct G { char pad[0x5C]; u8 b5C; };
extern "C" u8 D_0085CF20[];
extern "C" u32 D_008727C0;
extern "C" char D_00767978[];
extern "C" void* D_00872CD8;
extern "C" char D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00898850[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void* func_000E5540(void* p, s32 n);
extern "C" void TObject_Construct(Self* s, void* b);
extern "C" void DisplayerBase_Construct2(void* p);
extern "C" void func_000FD090(void* p);
extern "C" void func_002E4BF0(void* p);
extern "C" void func_000E5580(Self* s, s32 a);
extern "C" void* func_00364F90();
extern "C" s32 func_0036CB90(void* p, s32 a);
extern "C" G* func_0040E580();
extern "C" void func_000D2990(void* p, Self* s, s32 a, char* b, s32 c);
extern "C" void* func_003FBD70();
extern "C" void func_003FBD80(void* p);
extern "C" void MovieSubtitle_RequestTimeFile(void* p, u16 a);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* func_0030A4A0(void* p);
extern "C" Self* CScenarioMovie_Construct(Self* self, s32 a, s32 b, s32 c) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00898850);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 3));
    self->vt1C = D_0085CF20;
    DisplayerBase_Construct2(self->a20);
    self->n4C = a;
    self->n50 = 0;
    self->n54 = c;
    self->n58 = 0;
    self->n5C = 0;
    self->n60 = b;
    self->n64 = 0;
    func_000FD090(self->a68);
    self->n98 = 0;
    self->n9C = 0;
    func_002E4BF0(self->aA0);
    self->nA4 = 0;
    self->w0 = D_008727C0;
    func_000E5580(self, 0);
    if (func_0036CB90(func_00364F90(), self->n60)) {
        self->n5C = 1;
    }
    func_0040E580()->b5C = 0;
    func_000D2990(self->a20, self, 0xB, D_00767978, 100);
    func_003FBD80(func_003FBD70());
    MovieSubtitle_RequestTimeFile(func_003FBD70(), self->n60);
    void* p = func_000D6BD0(4);
    if (p) p = func_0030A4A0(p);
    self->p94 = p;
    return self;
}
/* CScenarioMovie_Construct was func_004E0150 (address 0x004E0150); evidence: analysis/naming/names.csv */
