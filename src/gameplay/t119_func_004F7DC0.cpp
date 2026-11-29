#include "common.h"
struct Ent { char p[0x20]; s32 m518; s32 m51C; char q[0x28 - 0x28]; };
struct Obj {
    void* m0; s32 m4; s32 m8; s32 mC; s32 m10;
    char p14[0x4D0 - 0x14];
    char m4D0[0x20];
    s32 m4F0; s32 m4F4; s32 tmp() { return 0; }
    char e[13][0x28];
    char p6F0[0x714 - (0x4F8 + 13 * 0x28)];
    s32 m714; u16 m718; char p71A[0x740 - 0x71A]; s32 m740;
};
extern "C" {
s32 func_004F8D90(Obj* s, void* p);
s32 func_004F9AF0(void* m, void* p, s32 z);
s32 func_004FA2E0(void* m);
s32 func_004F8C70(Obj* s, void* p, s32 a, s32 b);
s32* func_004FA360(void* m);
s32 func_004F7270(s32 a);
void func_004F88E0(Obj* s);
}
static inline s32 Try(Obj* s, char* p, s32 a, s32 b) { return func_004F8C70(s, p, a, b); }
extern "C" void func_004F7DC0(Obj* s) {
    switch (s->m8) {
    case 0:
        s->m10 = 0;
        s->m8 = 1;
    case 1: {
        if (!func_004F8D90(s, (char*)s + 0x14)) return;
        u16 k = s->m718;
        if (k & 0x40) s->m8 = 6;
        else if (!(k & 1)) { s->m714 = -0x78; s->m8 = 7; }
        else if (k & 2) { s->m714 = -0x82; s->m8 = 7; }
        else if (!(k & 8)) { s->m714 = -0x50; s->m8 = 7; }
        else if (k & 0x20) { s->m714 = -0x3C; s->m8 = 7; }
        else if (!(k & 4)) { s->m714 = -0x8C; s->m8 = 7; }
        else s->m8 = 2;
        break;
    }
    case 2:
        s->m740 = 4;
        if (func_004F9AF0(s->m0, (char*)s + 0x14, 0)) s->m8 = func_004FA2E0(s->m0) ? 3 : 6;
        break;
    case 3: {
        s32 b3 = *(volatile s32*)&s->m4F0;
        if (func_004F8C70(s, s->m4D0, s->m4F4, b3)) s->m8 = func_004FA2E0(s->m0) ? 4 : 6;
        break;
    }
    case 4: {
        char* e = s->e[s->m10];
        if (*(s32*)(e + 0x24) != 0) {
            if (func_004F8C70(s, e, *(s32*)(e + 0x24), *(s32*)(e + 0x20))) s->m8 = func_004FA2E0(s->m0) ? 5 : 6;
        } else {
            s->m8 = 5;
        }
        break;
    }
    case 5:
        if (++s->m10 >= 13) { s->m8 = 6; break; }
        if (*(s32*)(s->e[s->m10] + 0x24)) s->m8 = 4;
        break;
    case 6: {
        s32 r = func_004F7270(*func_004FA360(s->m0));
        s->m714 = r;
        if (r == -0x78) s->m714 = -0xA0;
    }
    case 7:
        s->m740 = 0;
        func_004F88E0(s);
        break;
    }
}
