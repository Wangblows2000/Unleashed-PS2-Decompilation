#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_0041E9A0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); virtual void v4(); virtual void v5(); };
extern "C" {
extern char* D_00873668; extern int D_00872FAC; extern float D_00870050;
void* func_001FE730(void*, int);
void* Bitset128_ConstructWithBit(void*, int);
void* func_001FEE70(void*, void*);
void func_00108E40(void*, int, float, float, float);
UnkVirt_0041E9A0* func_001090D0(void*, int);
UnkVirt_0041E9A0* func_00109970(void*, int);
void func_002152F0(void*, void*);
void func_001096B0(void*, int);
C_0084A2C0 func_001F9D00(void*);
void func_00212DD0(void*, const C_0084A2C0&);
void func_0041E9A0(char* s) {
    char b0[16], b1[16];
    void* a = func_001FE730(b0, 0x22);
    void* b = Bitset128_ConstructWithBit(b1, 0xB);
    void* r = func_001FEE70(a, b);
    func_00108E40(s, *(int*)(D_00873668 + 0x1D4), 1.0f, 0.5f, D_00870050);
    func_001090D0(s, 0)->v3(r);
    func_002152F0(func_001090D0(s, 0), s + 0xC0);
    func_001096B0(s, *(int*)(D_00873668 + 0x1D4));
    func_00109970(s, 0)->v3((void*)D_00872FAC);
    C_0084A2C0 t = func_001F9D00(s + 0xC0);
    func_00212DD0(func_00109970(s, 0), t);
}
}
