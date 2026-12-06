#include "common.h"
extern "C" void* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_008802A0[];
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void* p, void* f, void* d);
extern "C" void func_000E17D0(void* g);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_001EC880(void* p);
extern "C" void func_001ED040(void* p);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
static inline void* getG() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_008802A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
class CGameDocument {
public:
    char pad[0xD0];
    CVector a, b, c, d;
    char pad2[0x198 - 0x110];
    virtual ~CGameDocument();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CGameDocument::~CGameDocument() {
    func_001EC880(this);
    func_001ED040(this);
    func_000E17D0(getG());
}
