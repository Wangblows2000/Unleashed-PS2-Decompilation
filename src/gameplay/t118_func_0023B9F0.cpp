#include "common.h"
void* operator new(unsigned int n);
class CC_002405A0 { public: char pad[0x90]; CC_002405A0(); };
struct Cfg { s32 kind; s32 w; s32 h; s32 a; s32 b; s32 c; };
struct S {
    u8 b0; char p1[3]; CC_002405A0* p4; char p8[0x6C - 8];
    f32 f6C; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80; f32 f84; f32 f88;
};
extern "C" {
f32 func_0023B140(s32 n);
void func_0023BD20(S* s, char* name);
u8 func_00240650(CC_002405A0* p, char* name, s32 a, s32 b, s32 w, s32 h, s32 c, s32 d);
}
extern char D_007C7468[];
extern char* D_007C7460[];
extern "C" u8 func_0023B9F0(S* self, Cfg* cfg, s32 d) {
    s32 a, b, kind, w, h, c;
    if (cfg) {
        kind = cfg->kind;
        w = cfg->w;
        h = cfg->h;
        a = cfg->a;
        b = cfg->b;
        c = cfg->c;
    } else {
        kind = 0;
        w = 0x140;
        h = 0xF0;
        a = 10;
        b = 2;
        c = 1;
    }
    self->f6C = 1.0f / func_0023B140(w);
    self->f70 = 1.0f / func_0023B140(h);
    self->f74 = 1.0f / func_0023B140(w);
    self->f78 = (f32)(h - 1) / func_0023B140(h);
    self->f7C = (f32)(w - 1) / func_0023B140(w);
    self->f80 = 1.0f / func_0023B140(h);
    self->f84 = (f32)(w - 1) / func_0023B140(w);
    self->f88 = (f32)(h - 1) / func_0023B140(h);
    if (!self->b0) {
        if (!self->p4) self->p4 = new CC_002405A0;
        if (self->p4) {
            func_0023BD20(self, D_007C7468);
            self->b0 = func_00240650(self->p4, D_007C7460[kind], a, b, w, h, c, d);
        } else {
            self->b0 = 0;
        }
    }
    return self->b0;
}
