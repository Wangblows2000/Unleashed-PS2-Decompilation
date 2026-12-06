#include "common.h"
extern "C" void func_001F94C0(void* v);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} C_0084A2C0() { func_001F94C0(this); } };
struct Q { C_0084A2C0 p; C_0084A2C0 q; int r; };
extern "C" void func_00202200(int a, int b);
extern "C" void func_002021F0(int a, int b);
extern "C" int func_002021E0(int a, void* q);
extern "C" int func_00201C00(int a);
extern "C" int func_0010BB70(int a);
extern "C" void func_00450B30(void* t, int a, int b);
extern "C" C_0084A2C0 func_000ED2F0(void* a, int b);
extern "C" float func_001F93A0(const C_0084A2C0& v);
struct T { char pad0[0x114]; int o114; int f118; int f11C; char pad1[0x50]; float f170; };
extern "C" float CPyramidHandle_vfunc01(T* t, int a1, int a2) {
    func_00202200(t->o114, a2);
    func_002021F0(t->o114, a1);
    Q q;
    if (func_002021E0(t->o114, &q)) {
        int s4 = func_00201C00(q.r);
        if (s4) {
            int s3 = t->f11C;
            if (s3 != func_0010BB70(s4)) {
                t->f118 = func_0010BB70(s4);
                func_00450B30(t, q.r, a2);
                float r;
                t->f170 = (r = func_001F93A0(func_000ED2F0((char*)t + 0x160, a1)));
                return r;
            }
        }
    }
    t->f170 = 0.0f;
    return 0.0f;
}
/* CPyramidHandle_vfunc01 was func_00450A00 (address 0x00450A00); evidence: analysis/naming/names.csv */
