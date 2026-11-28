#include "common.h"
extern "C" void func_004CA960();
extern "C" void func_00215B80(int a);
extern "C" void func_003C6D50(void* a, int b);
extern "C" void func_001ECED0(void* a);
extern "C" void func_002A6A30();
extern "C" void func_001FF550();
extern "C" void func_000D91A0(void* a, int b);
extern "C" void func_003204A0(void* a, int b);
extern "C" void func_000D6BF0(void* p);
extern "C" void* D_00872F48;
class C_00856B70 {
public:
    virtual ~C_00856B70();
    void* m4; void* m8; void* mC;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
C_00856B70::~C_00856B70() {
    func_004CA960();
    func_00215B80(1);
    func_003C6D50(mC, 1);
    func_001ECED0(D_00872F48);
    func_002A6A30();
    func_001FF550();
    func_000D91A0(this, 0x3C);
    func_003204A0(this, 0);
}
