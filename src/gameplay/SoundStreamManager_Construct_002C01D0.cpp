#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_AIXPlayer { public: char pad[0x34]; CC_AIXPlayer(); };
class CC_ADXPlayer { public: char pad[0x38]; CC_ADXPlayer(s32 k); };
extern "C" void func_002C1300(void* p);
class SoundStreamManager {
public:
    s8 b0;
    u8 b1;
    u8 b2;
    s32 n4;
    char pad8[0x18C - 0x8];
    s32 n18C;
    s32 n190;
    s32 n194;
    s32 n198;
    s32 n19C;
    CC_AIXPlayer* p1A0;
    CC_ADXPlayer* p1A4;
    CC_ADXPlayer* p1A8;
    s32 n1AC;
    s32 a1B0[2];
    s32 n1B8;
    virtual void v0();
    SoundStreamManager();
};
SoundStreamManager::SoundStreamManager() {
    b0 = -1;
    b1 = 0;
    b2 = 0;
    n4 = -1;
    func_002C1300(this);
    n18C = 1;
    n190 = 0;
    n194 = -1;
    n198 = -1;
    n19C = 0;
    p1A0 = new CC_AIXPlayer();
    p1A4 = new CC_ADXPlayer(1);
    p1A8 = new CC_ADXPlayer(2);
    for (int i = 0; i < 2; i++) a1B0[i] = 0;
    n1AC = 0;
    n1B8 = 0;
}
