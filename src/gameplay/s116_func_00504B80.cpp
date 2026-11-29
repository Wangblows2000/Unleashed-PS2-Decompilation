#include "common.h"
extern "C" {
void func_0067ECC8(void*, int, int);
int func_006969C0(void*);
void func_00696BA0();
int func_00504F10(void*, int);
void func_00504C90(void*);
void func_000D0230(void*);
void func_000D02D0();
void func_00539F80(void*, void (*)(), void*);
void func_000D0320(void*, int, int);
void func_002C6A70(int);
extern char D_00874500[];
extern char D_0089B430[];
extern char* D_00872C08;
extern char D_00872C04;
struct L116 { int a, b, c, d, e; };
int func_00504B80(void* s) {
    L116 l;
    func_0067ECC8(&l, 0, 0x18);
    l.a = 0x32000;
    l.b = 0;
    l.c = 0;
    l.d = 1;
    l.e = 0;
    if (func_006969C0(&l) < 0) return 0;
    func_00696BA0();
    if (!func_00504F10(s, 0)) return 0;
    func_00504C90(s);
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_0089B430);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    func_000D0320(D_00872C08, 0xA, 0);
    func_002C6A70(0);
    return 1;
}
}
