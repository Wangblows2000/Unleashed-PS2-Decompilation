// near miss: 67/79, a0/a2 arg setup order around func_00310E60 call swapped
#include "common.h"
struct G { u8 p0[0xC]; void* uC; };
extern "C" G* D_0077F760[];
extern "C" u8 D_007CF0A0[];
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
typedef u8 St;
enum Iost { goodbit = 0, badbit = 1, eofbit = 2, failbit = 4 };
inline Iost operator|(Iost a, Iost b) { return Iost((St)a | (St)b); }
inline Iost operator&(Iost a, Iost b) { return Iost((int)a & (int)b); }
typedef u16 Fl;
struct Ios {
    char pad[0x20];
    void* sb;
    char pad24[0x14];
    Fl fl;
    St st;
    St ex;
    char pad3C[8];
    s8 fill;
    void clear(St s) {
        st = s;
        if (!sb) st |= 1;
        if ((St)(Iost(st) & Iost(ex))) {
            func_0067D008(D_0077F760[0]->uC, D_007CF0A0);
            func_0067B560();
        }
    }
    void setstate(Iost s) { clear(Iost(st) | s); }
};
struct Os { Ios* ios; };
struct It { void* sb; It(void* s) : sb(s) {} bool failed() const { return sb == 0; } };
struct Sentry;
extern "C" void func_002D4990(Sentry* s, Os& os);
extern "C" void func_002D4380(Os* os);
extern "C" double func_00688688(f32 v);
extern "C" It func_00310E60(It it, Ios& ios, char fill, double v);
struct Sentry {
    u8 ok;
    u8 b1;
    Os* os;
    Sentry(Os& o) { func_002D4990(this, o); }
    ~Sentry() {
        Ios* i = os->ios;
        if (!(St)(i->st & 5) && (Fl)(i->fl & 0x2000) && !b1) func_002D4380(os);
    }
};
extern "C" Os& func_00310D20(Os& os, f32 v) {
    Sentry s(os);
    if (s.ok) {
        Ios& i = *os.ios;
        if (func_00310E60(It(i.sb), i, i.fill, func_00688688(v)).failed()) os.ios->setstate(badbit | failbit);
    }
    return os;
}
