#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct W { char b[16]; };
class Obj { public: char pad[0x1C]; virtual void v0(); };
struct P { char pad[0x1C]; void** vt; char p2[0x1B4-0x20]; int h; };
extern "C" void GimSonicDGFeeler_CreateCollision(void*);
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F97A0(W*, CVector*);
extern "C" void func_001F80F0(void*, CVector*);
extern "C" int func_002C5D30(int, W*, int, int, f32);
class Q { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int, int); char p2[0x1B4-0x20]; int h; };
extern "C" void GimSonicDGFeeler_vfunc02(char* s) {
    Q* q = (Q*)s;
    W w;
    GimSonicDGFeeler_CreateCollision(s);
    {
        CVector t = func_001F9D00(s + 0xC0);
        func_001F80F0(s, &t);
    }
    q->v19(2, 0x7D0);
    CVector a = func_001F9D00(s + 0xC0);
    func_001F97A0(&w, &a);
    q->h = func_002C5D30(0x1925AE, &w, 0, 0, 0.0f);
}
/* GimSonicDGFeeler_vfunc02 was func_004A8780 (address 0x004A8780); evidence: analysis/naming/names.csv */
