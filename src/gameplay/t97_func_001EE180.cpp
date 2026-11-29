#include "common.h"
struct Ent { u16 a, b; };
struct G {
    char pad[0x1F4];
    Ent ent[0x20];
    u16 cnt;
    s32 has(s32 a, s32 b) {
        for (s32 j = 0; j < cnt; j++) {
            if (ent[j].a == a && ent[j].b == b) return 1;
        }
        return 0;
    }
    void add(s32 a, s32 b) {
        if (cnt < 0x20) {
            if (!has(a, b)) {
                ent[cnt].a = a;
                ent[cnt].b = b;
                cnt++;
            }
        }
    }
};
struct E { u32 lvl; s32 type; s32 id; };
extern "C" {
u16 func_0041FB80(void* p);
s32 func_0010CEE0(s32 id);
void* func_00364F90(void);
s32 func_0036CAC0(void* p, u16 n);
void func_00369F60(void* p, u16 n);
extern G* D_00872F48;
void func_001EE180(void* self, void* p) {
    E tab[5] = { { 30, 4, 23 }, { 60, 4, 24 }, { 100, 4, 25 }, { 150, 4, 26 }, { 215, 4, 27 } };
    u16 lv = func_0041FB80(p);
    for (u32 i = 0; i < 5; i++) {
        E* e = &tab[i];
        if (lv < e->lvl) continue;
        if (e->type != 4) continue;
        s32 n = func_0010CEE0(e->id);
        if (func_0036CAC0(func_00364F90(), n)) continue;
        func_00369F60(func_00364F90(), n);
        D_00872F48->add(e->type, e->id);
    }
}
}
