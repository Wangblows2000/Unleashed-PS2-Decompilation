#include "common.h"
struct B1 { u32 d[4]; };
struct S1 { u32 d[8]; };
extern S1 D_00877120;
extern B1 D_00877270;
extern S1* D_00872CD8;
extern s8 D_00872C48;
extern void* D_00872C6C;
extern s32 D_00872C70;
extern s8 D_00872C74;
extern "C" void TMainTask_Construct(S1*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S1* m, void (*d)(), B1* b);
extern "C" void* func_000E5540(S1*, int);
extern "C" void func_000E5550(void*);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void* Heap_Alloc(int, int, int, int);
extern "C" void func_0067ECC8(void*, int, int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_TObject { public: char pad[0x1C]; virtual void v0() {} CC_TObject(void* r); };
class FileIoSyncManager : public CC_TObject {
public:
    u32 f20; void* f24; void* f28; u32 f2C; u32 f30; u32 f34;
    virtual void v0() {}
    FileIoSyncManager(void* r) : CC_TObject(r) {
        f28 = Heap_Alloc(0x1580, 0, 0, 0);
        func_0067ECC8(f28, 0, 0x1580);
        f20 = 0; f2C = 0x20; f30 = 0; f34 = 0;
        D_00872C70 = 0; D_00872C74 = 0;
        func_000E5550(this);
    }
};
inline S1* getS() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00877270);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
extern "C" void FileIoSyncManager_CreateInstance() {
    if (!D_00872C6C) {
        D_00872C6C = new FileIoSyncManager(func_000E5540(getS(), 2));
    }
}
/* FileIoSyncManager_CreateInstance was func_000D46D0 (address 0x000D46D0); evidence: analysis/naming/names.csv */
