#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D6C10(void*);
inline void DelArr(void* p) { if (p) func_000D6C10((char*)p - 0x10); }
class CD_002A34F0 {
public:
    char pad0[8];
    virtual ~CD_002A34F0();
};
class C_00853CA0 : public CD_002A34F0 {
public:
    char pC[0x24];
    void* m30;
    void* m34;
    char p38[0x4C];
    void* m84;
    void* m88;
    char p8C[0x120];
    void* m1AC;
    char p1B0[0x4];
    void* m1B4;
    char p1B8[0x1F8];
    void* m3B0;
    char p3B4[0x4];
    void* m3B8;
    char p3BC[0x28];
    void* m3E4;
    void* m3E8;
    char p3EC[0x8];
    void* m3F4;
    char p3F8[0x4];
    void* m3FC;
    char p400[0x28];
    void* m428;
    void* m42C;
    char p430[0x4];
    void* m434;
    char p438[0x4];
    void* m43C;
    char p440[0x14];
    void* m454;
    char p458[0x4];
    void* m45C;
    virtual ~C_00853CA0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
C_00853CA0::~C_00853CA0() {
    if (m3B0) { DelArr(m3B0); m3B0 = 0; }
    if (m3B8) { func_000D6C10(m3B8); m3B8 = 0; }
    if (m30) { DelArr(m30); m30 = 0; }
    if (m34) { DelArr(m34); m34 = 0; }
    if (m1AC) { func_000D6C10(m1AC); m1AC = 0; }
    if (m1B4) { DelArr(m1B4); m1B4 = 0; }
    if (m3F4) { DelArr(m3F4); m3F4 = 0; }
    if (m84) { DelArr(m84); m84 = 0; }
    if (m88) { DelArr(m88); m88 = 0; }
    if (m3FC) { DelArr(m3FC); m3FC = 0; }
    if (m428) { DelArr(m428); m428 = 0; }
    if (m42C) { DelArr(m42C); m42C = 0; }
    if (m3E4) { DelArr(m3E4); m3E4 = 0; }
    if (m3E8) { DelArr(m3E8); m3E8 = 0; }
    if (m434) { DelArr(m434); m434 = 0; }
    if (m43C) { DelArr(m43C); m43C = 0; }
    if (m454) { DelArr(m454); m454 = 0; }
    if (m45C) { func_000D6C10(m45C); m45C = 0; }
}
