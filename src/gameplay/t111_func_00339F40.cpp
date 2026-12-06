#include "common.h"
extern "C" {
void func_00681230(char* buf, const char* fmt, ...);
void func_00218D20(void* a, void* b, void* c, char* d);
void func_002178B0(void* a, void* b);
void func_00217920(void* a, void* b);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_00339300(void*);
void func_003390C0(void*);
void func_003391E0(void*);
void func_00338E10(void*);
}
struct CD_000D2760 {
    u32 w0; char c[4]; char* p;
    char* c_str() { return (w0 & 1) ? p : (char*)this + 1; }
    ~CD_000D2760();
};
typedef CD_000D2760 Str;
extern "C" Str func_00332970(void* self, unsigned i);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" char D_007D50D0[], D_007D5168[], D_007D5178[], D_007D50E0[], D_007D5180[], D_007D50F0[], D_007D5190[];
extern "C" char D_007D5080[], D_007D5050[], D_007D5090[], D_007D50C0[], D_007D50A0[], D_007D50B0[], D_007D5320[], D_007D4FB0[];
extern "C" char* D_00871A50;
extern "C" void func_00339F40(char* self) {
    char buf[40];
    func_00681230(buf, D_00871A50, 0, 0, 0);
    func_00218D20(self + 0x1A4, D_007D50D0, D_007D5168, buf);
    func_00681230(buf, D_007D5178, 0);
    func_00218D20(self + 0x1A4, D_007D50E0, D_007D5180, buf);
    func_00681230(buf, D_007D5178, 0);
    func_00218D20(self + 0x1A4, D_007D50F0, D_007D5190, buf);
    func_00339300(self);
    func_003390C0(self);
    func_003391E0(self);
    func_00338E10(self);
    unsigned i = 0;
    do {
        func_002178B0(self + 0x1A4, func_00332970(self, i).c_str());
        i++;
    } while (i < 4);
    func_002178B0(self + 0x1A4, D_007D5080);
    func_002178B0(self + 0x1A4, D_007D5050);
    func_002178B0(self + 0x1A4, D_007D5090);
    func_002178B0(self + 0x1A4, D_007D50D0);
    func_002178B0(self + 0x1A4, D_007D50C0);
    func_002178B0(self + 0x1A4, D_007D50A0);
    func_002178B0(self + 0x1A4, D_007D50E0);
    func_002178B0(self + 0x1A4, D_007D50B0);
    func_002178B0(self + 0x1A4, D_007D50F0);
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x18C, D_007D5320, D_007D4FB0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    func_00217920(self + 0x18C, D_007D5320);
}
