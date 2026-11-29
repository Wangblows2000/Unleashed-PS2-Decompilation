#include "common.h"
struct Chain { u32 d[4]; };
struct Mgr { u32 d[4]; };
struct Info { char pad[8]; u32 w8; };
extern Mgr D_00874C40;
extern Chain D_008914A0;
extern Mgr* D_00872CC0;
extern s8 D_00872C34;
extern "C" {
extern char D_007F4E30[];
extern char D_007F4BF0[];
extern char D_007F4F00[];
extern char D_007F4F10[];
extern char D_007F4BA0[];
extern char D_007F4BB0[];
extern char D_007F4EC0[];
extern char D_007F4DF0[];
extern char D_007F4A60[];
extern char D_007F4A50[];
s32 func_003E7AD0(char*);
s32 func_00217440(void*, const char*, const char*);
void func_000E1670(Mgr*);
void func_000E16E0();
void func_00539F80(void* m, void (*d)(), Chain* b);
Info* func_000E19A0(Mgr*);
void func_00681230(char*, const char*, ...);
void func_00445C80(char*);
void func_003E7450(char*);
}
inline Mgr* inst() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_008914A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
inline bool none1(char* self) {
    const char* tab[3] = { D_007F4F00, D_007F4F10, 0 };
    for (s32 i = 0; tab[i]; i++) {
        if (func_00217440(self + 0x474, D_007F4E30, tab[i])) return false;
    }
    return true;
}
inline bool has2(char* self) {
    const char* tab[3] = { D_007F4BA0, D_007F4BB0, 0 };
    for (s32 i = 0; tab[i]; i++) {
        if (func_00217440(self + 0x4B8, tab[i], D_007F4BF0)) return true;
    }
    return false;
}
extern "C" void func_003E6C70(char* self) {
    if (func_003E7AD0(self)) return;
    if (none1(self)) return;
    if (has2(self)) return;
    if ((func_000E19A0(inst())->w8 & 1) && *(s32*)(self + 0x8FC) >= 0) {
        char buf[0x20];
        switch (*(s32*)(self + 0x194)) {
        case 1:
            func_00681230(buf, D_007F4EC0, *(s32*)(self + 0x8FC) + 1);
            break;
        case 2:
            func_00681230(buf, D_007F4DF0, *(s32*)(self + 0x8FC) + 1);
            break;
        }
        if (func_00217440(self + 0x474, buf, D_007F4A60) || func_00217440(self + 0x474, buf, D_007F4A50)) {
            func_00445C80(self);
            func_003E7450(self);
        }
    }
}
