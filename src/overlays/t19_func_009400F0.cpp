#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
class UnkSub_009400F0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(s32 a);
};
class UnkVirt_009400F0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(s32 a, s32 b);
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(void* r); virtual void v38();
};
extern "C" void* D_00872A40;
extern "C" u8 D_0097E850[];
extern "C" u8 D_0097E820[];
extern "C" void func_0093F540(void* s, s32 a, void* b);
extern "C" CVector_ENM_NIGH func_001F9D00(void* p);
extern "C" void func_00278330(void* a, void* b, const CVector_ENM_NIGH& v, void* c, f32 d, f32 e);
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" char* func_000FDA10(void* p, s32 i);
extern "C" void func_000DA520(void* a, void* b, void* c);
extern "C" void func_0028FBF0(void* p, s32 a);
extern "C" void func_0028FEC0(void* p, void* a);
extern "C" void func_0028FF10(void* p, void* a);
extern "C" void func_0028FAF0(void* p, s32 a);
extern "C" void func_0039C140(void* p, s32 a);
extern "C" void func_009400F0(UnkVirt_009400F0* self) {
    char* b = (char*)self;
    func_0093F540(self, 8, D_00872A40);
    func_00278330(self, self, func_001F9D00(b + 0x4D0), b + 0x530, *(f32*)(b + 0x9D4), *(f32*)(b + 0xCA4));
    void* r = func_001F7C90(1, 8);
    ((UnkSub_009400F0*)(b + 0x5A0))->v2(*(s32*)(func_000FDA10(func_000FDA10(r, 0), 0) + 0x14));
    func_000DA520(b + 0x4B0, b + 0x5A0, func_000FDA10(r, 1));
    self->v37(r);
    *(char**)(b + 0x594) = b + 0x5A0;
    *(char**)(b + 0x598) = b + 0x5A0;
    func_0028FBF0(*(char**)(b + 0x594) + 0x20, *(s32*)(func_000FDA10(func_000FDA10(r, 0), 0) + 0x14));
    func_0028FEC0(*(char**)(b + 0x594) + 0x20, D_0097E850);
    func_0028FF10(*(char**)(b + 0x594) + 0x20, D_0097E820);
    func_0028FAF0(*(char**)(b + 0x594) + 0x20, 0);
    func_0039C140(*(char**)(b + 0x594), 0);
    self->v19(2, 0x10003E8);
    self->v38();
    *(f32*)(b + 0xADC) = *(f32*)(b + 0xCB0);
}
