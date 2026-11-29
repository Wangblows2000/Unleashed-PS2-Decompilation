#include "common.h"
class UnkVirt_00461A00 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual s32 v32();
    char pad2[0x1B4 - 0x20]; char a[0x20]; char b[0x20]; };
extern "C" void* func_001F7D20(s32);
extern "C" void* func_000FDA10(void*, s32);
extern "C" void func_003D7B70(void*, void*, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_00461A00(UnkVirt_00461A00* self) {
    void* a = func_001F7D20(self->v32());
    void* b = func_000FDA10(func_000FDA10(a, 0), 0);
    func_003D7B70(self->a, *(void**)((char*)b + 0x14), 0);
    void* c = func_000FDA10(a, 1);
    func_000DA540(self->b, self->a, c);
}
