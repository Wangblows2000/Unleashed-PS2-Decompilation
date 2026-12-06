#include "common.h"
class Cnt { public: s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SP { void* px; Cnt* pn; };
struct Str { char b[12]; };
struct Tag { Tag() {} };
enum Mode { M0, M1 };
struct Prm { u8 a; f32 fa; u8 b; f32 fb; u8 c; f32 fc; };
struct O {
    char pad0[0x1C]; void* vt1C;
    char pad20[0x48 - 0x20]; void* vt48;
    char pad4C[0x114 - 0x4C]; void* f114;
    char pad118[0x120 - 0x118]; s32 f120;
    char pad124[0x140 - 0x124];
    u8 b140; char p141[3];
    u8 b144; char p145[3]; f32 f148;
    u8 b14C; char p14D[3]; f32 f150;
    u8 b154; char p155[3]; f32 f158;
    s32 f15C; void* f160; Cnt* f164;
};
extern "C" {
void TMainTask_Construct(void* p);
void func_00539F80(void* p, void* a, void* b);
void TMainTask_Destruct();
void* func_000E5540(void* p, s32 n);
void CObjPathBase_Construct(O* self, void* r, s32 a, s32 b, Str* c, void* d, Mode e, f32 f);
void func_000F98C0(Str* d, Str* s);
u32 func_000DCDC0(Str* s, char* a, u32 pos);
Str* BasicString_ReplaceRange(Str* s, u32 pos, u32 n, char* first, char* last, Tag t);
void func_00232C20(Str* s, char* a);
s32 func_002375B0(void* p, Str* s);
void func_00237630(SP* r, void* p, s32 v);
void func_000D2760(Str* s, s32 f);
extern u8 D_00877120[]; extern u8 D_00880DB0[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern void* D_00872FE4;
extern void* D_00872FE0;
extern char D_007C6A10[]; extern char D_007C6A18[];
extern u8 D_00850A90[]; extern u8 D_00850AC0[];
}
static inline void release(Cnt* c) {
    if (--c->use == 0) {
        c->dispose();
        if (--c->weak == 0) c->destroy();
    }
}
extern "C" O* CObjGrindPath_Construct(O* self, s32 a, s32 b, Str* c, Prm* p, s32 flag) {
    void* g = flag ? D_00872FE4 : D_00872FE0;
    Mode nf = flag ? M0 : M1;
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00880DB0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    CObjPathBase_Construct(self, func_000E5540(D_00872CD8, 0xB), a, b, c, g, nf, 1.0f);
    self->vt1C = D_00850A90;
    self->vt48 = D_00850AC0;
    self->b140 = 0;
    self->b144 = p->a;
    self->f148 = p->fa;
    self->b14C = p->b;
    self->f150 = p->fb;
    self->b154 = p->c;
    self->f158 = p->fc;
    self->f15C = 0;
    self->f160 = 0;
    self->f164 = 0;
    if (self->f120) {
        Str s;
        func_000F98C0(&s, c);
        BasicString_ReplaceRange(&s, func_000DCDC0(&s, D_007C6A10, 0), -1, 0, 0, Tag());
        func_00232C20(&s, D_007C6A18);
        s32 v = func_002375B0(self->f114, &s);
        self->f15C = v;
        SP t;
        func_00237630(&t, self->f114, v);
        self->f160 = t.px;
        Cnt* n = t.pn;
        if (n != self->f164) {
            if (n) n->use++;
            Cnt* o = self->f164;
            if (o) release(o);
            self->f164 = n;
        }
        if (t.pn) release(t.pn);
        func_000D2760(&s, -1);
    }
    return self;
}
/* CObjGrindPath_Construct was func_00232140 (address 0x00232140); evidence: analysis/naming/names.csv */
