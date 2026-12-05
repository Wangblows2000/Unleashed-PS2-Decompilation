#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
struct M { f32 m[16]; };
struct S { M* mat; };
extern "C" int func_00119AD0(int);
extern "C" int func_0030A6E0(int*, int, int);
extern "C" int func_0030A740(CO_000DCC90_000D2760*, int, int);
extern "C" int func_00100740(CO_000DCC90_000D2760*, const char*);
extern "C" void func_00116D90(int, f32);

extern char D_007D2EC0[];
extern char D_007D2EC8[];
extern char D_007D2ED0[];
extern char D_007D2ED8[];
extern char D_007D2EE0[];
extern char D_007D2EE8[];
extern char D_007D2EF0[];
extern char D_007D2EF8[];
extern char D_007D2F00[];
extern char D_007D2F08[];
extern char D_007D2F10[];
extern char D_007D2F18[];
extern char D_007D2F20[];
extern char D_007D2F28[];
extern char D_007D2F30[];
extern char D_007D2F38[];
#define CASE(i, n, off) \
    if (idx == i || func_00100740(&s, n) == 0) { \
        func_00116D90(arg, self->mat->m[off]); \
        return 1; \
    }

extern "C" int func_0030EE10(S* self, int arg) {
    func_00119AD0(arg);
    CO_000DCC90_000D2760 s(0);
    int idx = -1;
    if (func_0030A6E0(&idx, arg, 2) || func_0030A740(&s, arg, 2)) {
        CASE(0, D_007D2EC0, 0)
        CASE(1, D_007D2EC8, 4)
        CASE(2, D_007D2ED0, 8)
        CASE(3, D_007D2ED8, 12)
        CASE(4, D_007D2EE0, 1)
        CASE(5, D_007D2EE8, 5)
        CASE(6, D_007D2EF0, 9)
        CASE(7, D_007D2EF8, 13)
        CASE(8, D_007D2F00, 2)
        CASE(9, D_007D2F08, 6)
        CASE(10, D_007D2F10, 10)
        CASE(11, D_007D2F18, 14)
        CASE(12, D_007D2F20, 3)
        CASE(13, D_007D2F28, 7)
        CASE(14, D_007D2F30, 11)
        CASE(15, D_007D2F38, 15)
    }
    return -1;
}
