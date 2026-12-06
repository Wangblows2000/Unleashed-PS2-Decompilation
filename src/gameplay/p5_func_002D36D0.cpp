#include "common.h"
extern "C" {
void func_0067D008(int a, void* b);
void func_0067B560();
struct Q { char pad[0xC]; int f; };
extern Q* D_0077F760[];
extern char D_007CF0A0[];
extern char D_007CF080[];
}
struct Src {
    long l0;
    long l8;
    s8 b10;
    char pad11;
    s16 h12;
    s8 b14;
    s8 b15;
};
enum IoState { ios_zero = 0, ios_max = 0xFF };
inline IoState operator&(IoState a, IoState b) { return IoState((u8)((int)a & (int)b)); }
struct Ios {
    char pad0[0x20];
    void* p20;
    char pad24[4];
    long l28;
    long l30;
    s16 h38;
    u8 b3A;
    u8 b3B;
    char pad3C[8];
    s8 b44;
    u8 rd() { return b3A; }
    u8 ex() { return b3B; }
    void clear(u8 s) {
        b3A = s;
        if (!p20) b3A |= 1;
        if ((IoState)b3A & (IoState)b3B) { func_0067D008(D_0077F760[0]->f, D_007CF0A0); func_0067B560(); }
    }
    void exceptions(u8 x) {
        b3B = x;
        if (!p20) b3A |= 1;
        if ((IoState)b3A & (IoState)b3B) { func_0067D008(D_0077F760[0]->f, D_007CF080); func_0067B560(); }
    }
};
extern "C" void func_002D36D0(Src* s, Ios* d) {
    if (s->l0 != -1) d->l30 = s->l0;
    if (s->l8 != -1) d->l28 = s->l8;
    if (s->b10 != 0) d->b44 = s->b10;
    d->h38 = s->h12;
    d->clear(s->b14);
    d->exceptions(s->b15);
}
