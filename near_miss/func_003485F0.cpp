// near miss: 60/71 words (-O0 flags), first inline spills result ref, orig spills index
#include "common.h"
struct E_003485F0 { char pad0[8]; s32 k; char padC[4]; u32 flags; };
struct T_003485F0 {
    char pad0[0xAC];
    u32 n;
    E_003485F0* data;
    u32 size() { return n; }
    E_003485F0*& d() { return data; }
    E_003485F0& at(u32 i) { return d()[i]; }
    E_003485F0& atr(const u32& i) { E_003485F0& r = d()[i]; return r; }
    E_003485F0& w1(u32 i) { return at(i); }
};
extern "C" void func_003462C0(T_003485F0*, s32, s32, s32);
extern "C" void func_003471E0(T_003485F0*, s32);
extern "C" void func_003485F0(T_003485F0* t, s32 k) {
    func_003462C0(t, k, 1, -1);
    func_003471E0(t, k);
    for (u32 i = 0; i < t->size(); i++) {
        if (k == t->atr(i).k) {
            t->w1(i).flags = 0x80000001;
        }
    }
}
