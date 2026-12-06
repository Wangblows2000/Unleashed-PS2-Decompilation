#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, int);
extern "C" void func_000ED380(void*, void*);
extern "C" void func_000D2990(void*, void*, int, void*, int);
extern char D_00767C30[];
extern char* D_00872F48;
extern void* D_00872CE8;
extern "C" void ClassRadarMap_vfunc02(char* self) {
    func_000DB420(self + 0x360, (int)D_00872F48 + 0xD0);
    func_000ED380(D_00872CE8, self + 0x370);
    func_000D2990(self + 0x20, self, 0xC, D_00767C30, 0x3E8);
}
/* ClassRadarMap_vfunc02 was func_004E48C0 (address 0x004E48C0); evidence: analysis/naming/names.csv */
