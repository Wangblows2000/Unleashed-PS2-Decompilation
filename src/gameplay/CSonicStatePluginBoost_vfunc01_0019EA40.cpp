#include "common.h"
extern "C" void* func_00168CE0();
extern "C" void func_0019EAC0(void*);
extern "C" void func_0019EB00(void*);
extern "C" void CSonicStatePluginBoost_EndBoost(void*);
extern "C" int func_00185D50(void*);
extern "C" void func_00185D00(void*);
extern "C" void func_001D9E40(void*);
extern "C" void func_0019EEA0(void*);
extern "C" void CSonicStatePluginBoost_vfunc01(void* self) {
    void* p = func_00168CE0();
    func_0019EAC0(self);
    func_0019EB00(self);
    CSonicStatePluginBoost_EndBoost(self);
    if (func_00185D50(p)) func_00185D00(p);
    func_001D9E40(p);
    func_0019EEA0(self);
}
/* CSonicStatePluginBoost_vfunc01 was func_0019EA40 (address 0x0019EA40); evidence: analysis/naming/names.csv */
