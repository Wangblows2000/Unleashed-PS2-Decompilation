#include "common.h"
struct Info { u8 p[0x28]; s32 n; };
struct NameTab { u8 p[0xC]; const char*** names; s32 cnt; };
struct E8 { s32 a; s32 b; };
struct X { u8 p[8]; E8* e; };
struct O { u8 p0[4]; Info* info; u8 p8[0x24 - 8]; const char* pre; NameTab* tab; u8 p2C[0x7C - 0x2C]; X* x7C; s32* map; };
extern "C" {
extern char D_007CA2A8[];
void* func_000D6550(u32 n, s32 a, s32 b, s32 c);
void func_00681230(char* d, const char* f, ...);
s32 func_00681890(const char* a, const char* b);
}
extern "C" void func_00260140(O* o) {
    Info* inf = o->info;
    o->map = (s32*)func_000D6550(inf->n << 2, 0, 0, 0);
    for (s32 i = 0; i < inf->n; i++) {
        char buf[128];
        o->map[i] = -1;
        if (o->pre) func_00681230(buf, D_007CA2A8, o->pre, o->x7C->e[i].b);
        for (s32 j = 0; j < o->tab->cnt; j++) {
            if (func_00681890(buf, *o->tab->names[j]) == 0) {
                o->map[i] = j;
                break;
            }
        }
    }
}
