#include "common.h"
class UnkVirt_0068EB40 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); };
extern "C" void func_000DED30();
extern "C" void MChangeScreenModeSeq_vfunc04(char* p) {
    UnkVirt_0068EB40* o = *(UnkVirt_0068EB40**)(p + 0xC);
    if (o) o->v10();
    func_000DED30();
}
/* MChangeScreenModeSeq_vfunc04 was func_0068EB40 (address 0x0068EB40); evidence: analysis/naming/names.csv */
