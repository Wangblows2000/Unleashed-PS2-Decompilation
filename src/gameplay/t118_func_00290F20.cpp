#include "common.h"
extern "C" {
void func_000D6C10(void* p);
void func_00539630(void* p, void* d);
void func_000E5E20();
void func_000D6BF0(void* p);
}
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct N2 { char pad[0x10]; CVector v; ~N2() {} };
struct N1 { char pad[0x10]; N2 n; ~N1() {} };
class CD_000E45D0 { public: char pad[0x1C]; virtual ~CD_000E45D0(); };
struct CD_00351840 { char pad[0x130]; ~CD_00351840(); };
struct CD_00387F70 { char pad[0xA0]; ~CD_00387F70(); };
struct CD_003BA230 { char pad[0x50]; ~CD_003BA230(); };
struct CD_0041F5F0 { char pad[0x10]; ~CD_0041F5F0(); };
struct E { void* a; void* b; int c; };
class CCameraChanger : public CD_000E45D0 {
public:
    char f20[0x20];
    N1 m40;
    char f70[0x30];
    N1 mA0;
    char fD0[0x30];
    N1 m100;
    char f130[0x30];
    N1 m160;
    char f190[0x40];
    N1 m1D0;
    char f200[0x30];
    CD_00351840 m230;
    N1 m360;
    char f390[0x30];
    CD_00387F70 m3C0;
    N1 m460;
    char f490[0x28];
    E arr[16];
    char f578[0xA8];
    CD_003BA230 m620;
    CD_0041F5F0 m670;
    virtual ~CCameraChanger();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CCameraChanger::~CCameraChanger() {
    for (int i = 0; i < 16; i++) {
        if (arr[i].a) { func_000D6C10(arr[i].a); arr[i].a = 0; }
        if (arr[i].b) { func_00539630(arr[i].b, (void*)func_000E5E20); arr[i].b = 0; }
    }
}
