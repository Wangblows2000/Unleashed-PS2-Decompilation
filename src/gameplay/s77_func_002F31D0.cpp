#include "common.h"
extern "C" void TMainTask_Construct(void* o);
extern "C" void func_00539F80(void* o, void* d, void* t);
extern "C" void* func_000E5540(void* o, int n);
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_002A3540(void* p, int a);
extern "C" u8 D_00877120[];
extern "C" u8 D_000E4CE0[];
extern "C" u8 D_00885E50[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_008732C0;
extern "C" int D_0087189C;
static inline void* sobj(int n) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, D_000E4CE0, D_00885E50);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, n);
}
class CC_CNutsBattle { public: char pad[0x630]; CC_CNutsBattle(); };
class CC_TObject { public: int g0; char pad[0x18]; virtual void v0() {} CC_TObject(void* a); };
class CObjNutsBattle : public CC_TObject {
public:
    CC_CNutsBattle m; int tail; char pad2[0xC];
    CObjNutsBattle(void* a, int x) : CC_TObject(a) {
        g0 = D_0087189C;
        func_002A3540(&m, x);
        tail = 0;
    }
    virtual void v0() {}
};
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void* CObjNutsBattle_CreateSingleton(int x) {
    if (D_008732C0) return D_008732C0;
    CObjNutsBattle* p = new CObjNutsBattle(sobj(9), x);
    D_008732C0 = p;
    return p;
}
/* CObjNutsBattle_CreateSingleton was func_002F31D0 (address 0x002F31D0); evidence: analysis/naming/names.csv */
