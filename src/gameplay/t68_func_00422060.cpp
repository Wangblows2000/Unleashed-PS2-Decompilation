#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00897780[];
extern "C" u8 D_00858B00[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void func_000E4CE0(void* p, int n);
extern "C" void func_00539F80(void* o, void* d, void* l);
extern "C" void* func_000E5540(void* p, int n);
extern "C" void TObject_Construct(void* p, void* q);
extern "C" void func_000D2930(void* p);
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_00420EC0 {
    void* owner; char pad[0x58];
    CC_00420EC0(void* a);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
static inline void* getPool() {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)func_000E4CE0, D_00897780);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* func_00422060(char* self, void* a) {
    TObject_Construct(self, func_000E5540(getPool(), 0xC));
    *(void**)(self + 0x1C) = D_00858B00;
    func_000D2930(self + 0x20);
    CC_00420EC0* p = new CC_00420EC0(a);
    *(CC_00420EC0**)(self + 0x4C) = p;
    p->owner = self;
    return self;
}
