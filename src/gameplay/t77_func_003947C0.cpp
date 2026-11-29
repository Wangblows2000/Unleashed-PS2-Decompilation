#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Q { f32 v[4]; };
struct M { char b[0x40]; };
class UnkVirt_003947C0 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); char pad2[0xC0 - 0x20]; M m; };
struct G { char pad[0x20]; void* p20; void* p24; };
extern "C" G* D_00873418;
extern "C" void func_001096B0(UnkVirt_003947C0*, void*);
extern "C" void func_001091E0(UnkVirt_003947C0*, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" Q func_001F8B90(void*);
extern "C" void* func_00109970(UnkVirt_003947C0*, s32);
extern "C" void* func_00109540(UnkVirt_003947C0*, s32);
extern "C" void func_00212DD0(void*, const C_0084A2C0&);
extern "C" void func_00211690(void*, const Q&);
extern "C" void func_0020F470(void*, f32);
extern "C" void func_001FE260(void*, void*);
extern "C" void func_003948C0(UnkVirt_003947C0*, s32);
extern "C" void func_003947C0(UnkVirt_003947C0* self) {
    func_001096B0(self, D_00873418->p20);
    func_00212DD0(func_00109970(self, 0), func_001F9D00(&self->m));
    void* a = func_00109970(self, 0);
    func_00211690(a, func_001F8B90(&self->m));
    a = func_00109970(self, 0);
    func_0020F470(a, self->v1());
    func_001091E0(self, D_00873418->p24);
    func_001FE260(func_00109540(self, 0), &self->m);
    func_003948C0(self, 0);
}
