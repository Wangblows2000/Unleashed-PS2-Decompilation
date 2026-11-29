#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
struct S { u8 p0[0x184]; s32 u184; f32 f188; u8 p1[4]; f32 f190; s32 u194; };
extern "C" {
extern char D_007FDFD0[];
extern char D_007FDFE0[];
extern char D_007FDFB0[];
extern char D_007FDF40[];
extern char D_007FDE70[];
void func_0047AB80(S*, s32, s32);
void func_0047AAE0(S*, const Str&);
void func_0047AB90(S*, s32, const Str&);
Str func_0047ABF0(S*, s32);
s32 func_00100740(const Str&, const char*);
bool func_0047AB40(S*, const Str&);
void func_0047AFB0(S*, s32);
s32 func_0047B030(S*);
void func_0047B000(S*);
void func_004799B0(S*, s32);
}
extern "C" void func_004795E0(S* s) {
    bool b;
    switch (s->u184) {
    case 0:
        func_0047AB80(s, 0, 1);
        if (s->u194 == 1) func_0047AAE0(s, Str(D_007FDFD0));
        else func_0047AAE0(s, Str(D_007FDFE0));
        if (s->u194 == 1) func_0047AB90(s, 1, Str(D_007FDFB0));
        else func_0047AB90(s, 2, Str(D_007FDFB0));
        func_0047AB90(s, 0, Str(D_007FDFB0));
        s->f188 = 0.0f;
        s->u184++;
        break;
    case 1:
        s->f188 += s->f190;
        if (10.0f < s->f188) {
            b = func_00100740(func_0047ABF0(s, 0), D_007FDE70) != 0;
            if (b) func_0047AB90(s, 0, Str(D_007FDF40));
        }
        if (s->u194 == 1) b = func_0047AB40(s, Str(D_007FDFD0));
        else b = func_0047AB40(s, Str(D_007FDFE0));
        if (b) {
            func_0047AFB0(s, 4);
            s->u184++;
        }
        break;
    case 2:
        if (func_0047B030(s)) {
            func_0047B000(s);
            if (s->u194 == 1) func_0047AB80(s, 1, 0);
            else func_0047AB80(s, 2, 0);
            b = func_00100740(func_0047ABF0(s, 0), D_007FDE70) != 0;
            if (b) func_0047AB90(s, 0, Str(D_007FDF40));
            func_004799B0(s, 3);
        }
        break;
    }
}
