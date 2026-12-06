#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
extern "C" char* D_00814340[];
extern "C" char* D_00814350[];
extern "C" char* D_00814360[];
extern "C" char D_00814588[];
extern "C" char D_00814598[];
extern "C" char D_008145A8[];
struct E {
    char* n1;
    char* n2;
    char* n3;
    char m40[0x10];
    char m50[0x10];
    char m60[0x10];
    char m70[0x10];
    u8 m80;
    u8 m81;
    u8 m82;
    s32 m84;
    char m88[0x1C];
};
struct S { char pad0[0x34]; E e[8]; char pad3B4[0x68C - 0x3B4]; f32 m68C; };
extern "C" void func_00218A70(void*, char*, char*, s32);
extern "C" CVector WorldMap_GetFlagPosition(S*, s32, s32);
extern "C" CVector func_000DB420(void*, const CVector&);
extern "C" f32 func_001F93A0(void*);
inline void reg(void* o, char** a, char** b, s32 v) {
    func_00218A70(o, *a, D_00814588, v);
    func_00218A70(o, *a, D_00814598, v);
    func_00218A70(o, *b, D_008145A8, v);
}
extern "C" void WorldControlUi_InitAreaEntries(S* self) {
    s32 tab[8] = { 0, 3, 4, 1, 2, 5, 6, 7 };
    char* n1 = D_00814340[0];
    char* n2 = D_00814350[0];
    char* n3 = D_00814360[0];
    f32 mx = 0.0f;
    for (s32 i = 0; i < 8; i++) {
        self->e[i].n1 = n1;
        self->e[i].n2 = n2;
        self->e[i].n3 = n3;
        s32 v = tab[i];
        reg(self->e[i].m88, &self->e[i].n1, &self->e[i].n2, v);
        func_000DB420(self->e[i].m40, WorldMap_GetFlagPosition(self, i, 1));
        func_000DB420(self->e[i].m50, WorldMap_GetFlagPosition(self, i, 0));
        func_000DB420(self->e[i].m60, CVector());
        func_000DB420(self->e[i].m70, CVector());
        self->e[i].m80 = 0;
        self->e[i].m81 = 0;
        self->e[i].m82 = 0;
        self->e[i].m84 = 0;
        f32 r = func_001F93A0(self->e[i].m50);
        if (r > mx) mx = r;
    }
    self->m68C = mx;
}
/* WorldControlUi_InitAreaEntries was func_004E96A0 (address 0x004E96A0); evidence: analysis/naming/names.csv */
