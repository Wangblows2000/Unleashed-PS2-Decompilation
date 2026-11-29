#include "common.h"
extern "C" char D_007BDD18[];
extern "C" s32 func_0016DF70(void* a, s32 m);
extern "C" void* func_000D6BD0(u32 n);
class CO_000DCC90_000D2760 { public: char pad[12]; CO_000DCC90_000D2760(char* s); ~CO_000DCC90_000D2760(); };
class C_0084ACF0 {
public:
    C_0084ACF0() {}
    virtual ~C_0084ACF0();
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
class C_0084BCC0 : public C_0084ACF0 {
public:
    bool flag;
    C_0084BCC0(bool f) : flag(f) {}
};
struct Pair { char key[12]; C_0084ACF0* second; };
struct Ptr {
    C_0084ACF0* p;
    void reset(C_0084ACF0* n) {
        C_0084ACF0* old = p;
        p = n;
        delete old;
    }
};
extern "C" Pair* func_001761D0(void* m, const CO_000DCC90_000D2760& k);
inline bool not2(void* a) {
    if (func_0016DF70(a, 2)) return false;
    return true;
}
extern "C" s32 func_001D8A90(void* a, char* b) {
    if (func_0016DF70(a, 4) || func_0016DF70(a, 2)) {
        bool f = true;
        if (func_0016DF70(a, 2)) f = false;
        CO_000DCC90_000D2760 key(D_007BDD18);
        Ptr* slot = (Ptr*)&func_001761D0(b + 0x28, key)->second;
        slot->reset(new C_0084BCC0(f));
        return 1;
    }
    return 0;
}
