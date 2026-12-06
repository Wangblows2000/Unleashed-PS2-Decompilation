#include "common.h"
class UnkVirt_004D5450 { public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual void v11(f32 a); };
extern "C" int func_0039CC10(void*);
extern "C" int func_000DBBD0(void*);
extern "C" void func_004D6700(void*, const char*, int, int, f32);
extern "C" void func_004D69F0(void*, void*, void*);
extern "C" void func_00351970(void*, f32);
extern "C" void func_0020EF40(void*, void*, f32);
extern "C" void clConsoleModel_vfunc03(char* self, f32 f) {
    if (*(u8*)(self + 0x468)) {
        if (*(u8*)(self + 0x4BA)) {
            if (*(int*)(self + 0x55C)) {
                bool r;
                if (*(int*)(self + 0x450) == 2) r = func_0039CC10(self + 0x1F0) != 0;
                else r = func_000DBBD0(self + 0xB0) != 0;
                if (!r) {
                    char* p = *(char**)(self + 0x564);
                    char* s = p + 8;
                    const char* name;
                    if (*(u32*)(p + 8) & 1) name = *(char**)(s + 8);
                    else name = s + 1;
                    func_004D6700(self, name, *(u8*)(s + 0xC), *(u8*)(s + 0xD), *(f32*)(s + 0x10));
                    char a[4];
                    void* b = *(void**)(self + 0x564);
                    func_004D69F0(a, self + 0x55C, &b);
                }
            }
            if (*(int*)(self + 0x464) & 1) {
                if (*(int*)(self + 0x450) == 2) func_0020EF40(self + 0x358, self + 0x1F0, f);
                else func_0020EF40(self + 0x358, self + 0xB0, f);
            }
            if (*(int*)(self + 0x464) & 2) {
                if (*(u8*)(self + 0x4B9) == 1) {
                    if (*(int*)(self + 0x450) == 2) ((UnkVirt_004D5450*)(self + 0x1F0))->v11(f * *(f32*)(self + 0x4BC));
                    else ((UnkVirt_004D5450*)(self + 0xB0))->v11(f * *(f32*)(self + 0x4BC));
                }
            }
            func_00351970(self + 0x370, 0.0f);
        }
    }
}
/* clConsoleModel_vfunc03 was func_004D5450 (address 0x004D5450); evidence: analysis/naming/names.csv */
