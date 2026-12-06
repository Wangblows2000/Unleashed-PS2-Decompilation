#include "common.h"

typedef __int128 Q_00536A10;

struct V_00536A10 {
    Q_00536A10 a;
    Q_00536A10 b;
};

extern "C" V_00536A10 D_008A4330;
extern "C" void* D_00873F48;
extern "C" void func_00537D40(void*, s32, V_00536A10*, s32);

extern "C" void func_00536A10(V_00536A10* v) {
    Q_00536A10* d = (Q_00536A10*)&D_008A4330;
    Q_00536A10* s = (Q_00536A10*)v;
    d[0] = s[0];
    d[1] = s[1];
    func_00537D40(D_00873F48, 0x2DA, v, 2);
}
