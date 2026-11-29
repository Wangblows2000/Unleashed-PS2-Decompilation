#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D6700(void*);
extern "C" void func_00539630(void*, void*);
extern char D_00112A20[];
extern char D_00114C90[];
class CD_000E45D0 { public: char pad[0x1C]; virtual ~CD_000E45D0(); };
class UnkVirt_001128E0 { public: virtual ~UnkVirt_001128E0(); };
struct CD_000D2850 { char pad[0x2C]; ~CD_000D2850(); };
struct CD_000DA130 { char pad[0x18]; ~CD_000DA130(); };
struct CD_0020EE00 { char pad[0x10]; ~CD_0020EE00(); };
class C_0084B070 : public CD_000E45D0 {
public:
    char g[0x34];
    void* p54;
    s32 p58;
    void* p5C;
    s32 p60;
    void* p64;
    s32 p68;
    UnkVirt_001128E0* p6C;
    UnkVirt_001128E0* p70;
    CD_000D2850 m74;
    CD_000D2850 mA0;
    CD_000D2850 mCC;
    CD_000DA130 mF8;
    CD_0020EE00 m110;
    virtual ~C_0084B070();
    void operator delete(void* p) { func_000D6BF0(p); }
};
C_0084B070::~C_0084B070() {
    if (p70) { delete p70; p70 = 0; }
    if (p6C) { delete p6C; p6C = 0; }
    if (p54) { func_00539630(p54, D_00112A20); p54 = 0; }
    if (p5C) { func_000D6700(p5C); p5C = 0; }
    if (p64) { func_00539630(p64, D_00114C90); p64 = 0; }
}
