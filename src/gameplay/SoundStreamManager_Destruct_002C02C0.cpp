#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_002C06B0(void*);
class UnkVirt_002C02C0 { public: char pad[8]; virtual ~UnkVirt_002C02C0(); };
class SoundStreamManager;
extern "C" SoundStreamManager* D_00873260;
class SoundStreamManager {
public:
    s8 b0;
    char pad[0x1A0 - 1];
    UnkVirt_002C02C0* p1A0;
    UnkVirt_002C02C0* p1A4;
    UnkVirt_002C02C0* p1A8;
    char pad2[0x10];
    virtual ~SoundStreamManager();
    void operator delete(void* p) { func_000D6BF0(p); }
};
SoundStreamManager::~SoundStreamManager() {
    func_002C06B0(this);
    if (p1A8) { delete p1A8; p1A8 = 0; }
    if (p1A4) { delete p1A4; p1A4 = 0; }
    if (p1A0) { delete p1A0; p1A0 = 0; }
    b0 = -1;
    if (D_00873260 == this) D_00873260 = 0;
}
