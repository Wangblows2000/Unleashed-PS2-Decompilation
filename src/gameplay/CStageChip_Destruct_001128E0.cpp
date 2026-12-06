#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D6700(void*);
extern "C" void func_00539630(void*, void*);
extern char D_00112A20[];
extern char D_00114C90[];
class CD_TObject { public: char pad[0x1C]; virtual ~CD_TObject(); };
class UnkVirt_001128E0 { public: virtual ~UnkVirt_001128E0(); };
struct CD_DisplayerBase { char pad[0x2C]; ~CD_DisplayerBase(); };
struct CD_NNTexList { char pad[0x18]; ~CD_NNTexList(); };
struct CD_0020EE00 { char pad[0x10]; ~CD_0020EE00(); };
class CStageChip : public CD_TObject {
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
    CD_DisplayerBase m74;
    CD_DisplayerBase mA0;
    CD_DisplayerBase mCC;
    CD_NNTexList mF8;
    CD_0020EE00 m110;
    virtual ~CStageChip();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CStageChip::~CStageChip() {
    if (p70) { delete p70; p70 = 0; }
    if (p6C) { delete p6C; p6C = 0; }
    if (p54) { func_00539630(p54, D_00112A20); p54 = 0; }
    if (p5C) { func_000D6700(p5C); p5C = 0; }
    if (p64) { func_00539630(p64, D_00114C90); p64 = 0; }
}
