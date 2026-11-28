#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_0016EDB0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); char pad[0x10 - 4]; f32 f10, f14, f18, f1c; };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_0016EDB0(UnkVirt_0016EDB0* self_) {
    char* self = (char*)self_;
    self_->v16();
    *(f32*)(self + 0x70) = *(f32*)(self + 0x10);
    *(f32*)(self + 0x74) = *(f32*)(self + 0x14);
    *(f32*)(self + 0x78) = *(f32*)(self + 0x18);
    *(f32*)(self + 0x7C) = *(f32*)(self + 0x1C);
    func_000DB420(self + 0x80, self + 0x20);
    func_001FA490(self + 0x90, self + 0x30);
}
