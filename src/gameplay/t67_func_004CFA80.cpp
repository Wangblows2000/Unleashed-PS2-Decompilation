#include "common.h"
class CVector { public: char pad[0xC]; CVector() {} virtual ~CVector() {} };
struct Q { f32 x, y, z, w; };
extern "C" char D_007C2DD0[];
extern "C" void func_001FA0A0(void*);
extern "C" void func_001FA0B0(void*, CVector*);
extern "C" void func_001F9E80(void*, const Q&);
extern "C" void func_00517E30(CVector*, void*);
extern "C" Q func_00516E40(void*);
extern "C" CVector func_000DB420(void*, void*);
extern "C" void func_001099B0(void*, s32, s32);
extern "C" void func_004CFA80(char* self) {
    func_001FA0A0(self + 0xC0);
    {
        CVector v;
        func_00517E30(&v, self + 0x17C);
        func_001FA0B0(self + 0xC0, &v);
    }
    func_001F9E80(self + 0xC0, func_00516E40(self + 0x188));
    self[0x1E0] = 0;
    self[0x1E1] = 0;
    func_000DB420(self + 0x1F0, D_007C2DD0);
    func_001099B0(self, 1, 0);
    func_001099B0(self, 2, 0);
    func_001099B0(self, 4, 0);
}
