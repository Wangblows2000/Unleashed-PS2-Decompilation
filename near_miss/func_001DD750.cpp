// near miss: 43/57 words, collected from session-12 Phase 4 worker drafts
#include "common.h"
extern "C" char D_007BDD18[];
extern "C" s32 func_0016DF70(void*, s32);
extern "C" void* func_000D6BD0(u32 n);
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    char* unk8;
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
};
class C_0084ACF0 {
public:
    virtual ~C_0084ACF0();
};
class C_0084BCC0 : public C_0084ACF0 {
public:
    u8 f4;
    C_0084BCC0(u8 v) : f4(v) {}
    virtual ~C_0084BCC0();
};
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" char* func_001761D0(void*, CO_000DCC90_000D2760*);
struct E1DD750 {
    char pad[0x28];
    char m28[4];
};
extern "C" bool func_001DD750(void* o, E1DD750* e) {
    if (func_0016DF70(o, 4) || func_0016DF70(o, 2)) {
        bool flag = true;
        if (func_0016DF70(o, 2)) {
            flag = false;
        }
        CO_000DCC90_000D2760 s(D_007BDD18);
        C_0084ACF0** slot = (C_0084ACF0**)(func_001761D0(e->m28, &s) + 0xC);
        C_0084ACF0* p = new C_0084BCC0(flag);
        C_0084ACF0* old = *slot;
        *slot = p;
        delete old;
        return true;
    }
    return false;
}
