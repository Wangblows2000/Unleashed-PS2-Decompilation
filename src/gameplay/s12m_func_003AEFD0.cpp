#include "common.h"
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" int func_00324B20(int n);
extern "C" void func_00218D20(void* w, const char* a, const char* b, const char* c);
extern "C" int func_001ED7D0(void* g, int a, int b);
extern "C" char D_007F0700[];
extern "C" char D_007F06F0[];
extern "C" char D_007F0710[];
extern "C" char D_007F0DC0[];
extern "C" char D_007F0DD0[];
struct Timer3AEFD0 { char pad[4]; f32 t; };
struct Game3AEFD0 { char pad[0x11A0]; Timer3AEFD0 timer; };
extern "C" Game3AEFD0* D_00872F48;
struct Self3AEFD0 { char pad[0x86C]; void* w; char pad2[0xC04 - 0x870]; f32 t; };

static inline void Show(Self3AEFD0* self, f32 t, const char* label) {
    self->t = t;
    u32 sec = (u32)t;
    char buf[0x20];
    func_00681230(buf, D_007F0700, (u32)(t / 60.0f) % 60, sec % 60, (u32)(1000.0f * (t - (f32)sec)));
    if (!func_00324B20(2)) {
        func_00218D20(self->w, D_007F06F0, label, buf);
    }
}

extern "C" void func_003AEFD0(Self3AEFD0* self) {
    Timer3AEFD0* tm = &D_00872F48->timer;
    Show(self, tm->t, D_007F0710);
    if (func_001ED7D0(D_00872F48, 0, 0) == 0) {
        Show(self, tm->t, D_007F0DC0);
    } else {
        Show(self, tm->t, D_007F0DD0);
    }
}
