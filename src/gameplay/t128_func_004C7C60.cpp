#include "common.h"
struct Mgr { char pad[0x40]; };
struct Ent { u32 v; int b; int c; };
struct Obj { char pad[0xC0]; char pos[0x19C - 0xC0]; int idx; char pad2[0x1B0 - 0x1A0]; int ids[3]; };
extern Mgr* D_00873234;
extern s8 D_00872CEC;
extern Mgr D_0087C600;
extern char D_00898600[];
extern "C" Ent D_00803960[];
extern "C" void func_002AF3C0(Mgr*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(Mgr*, void (*)(), char*);
extern "C" void func_001F8120();
extern "C" int func_002AF780(Mgr*, u32, char*, int, int);
extern "C" void func_002AFBD0(Mgr*, int);
static inline Mgr* get() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, D_00898600);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_004C7C60(Obj* s, int on) {
    func_001F8120();
    if (on) {
        if (s->ids[0] == -1) s->ids[0] = func_002AF780(get(), 0x129, (char*)s + 0xC0, 0, 0);
        if (s->ids[2] == -1) s->ids[2] = func_002AF780(get(), 0x12A, (char*)s + 0xC0, 0, 0);
        if (s->ids[1] == -1) {
            f32 t = D_00803960[s->idx].v;
            s->ids[1] = func_002AF780(get(), t, (char*)s + 0xC0, 0, 0);
        }
    } else {
        for (int i = 0; i < 3; i++) {
            if (s->ids[i] != -1) {
                func_002AFBD0(get(), s->ids[i]);
                s->ids[i] = -1;
            }
        }
    }
}
