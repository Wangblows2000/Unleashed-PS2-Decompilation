#include "common.h"
// Destructor-style teardown (TENTATIVE): unregisters from a shared registry, frees owned buffers, runs base/member dtors.
struct W19B { u32 d[4]; };
struct T102Pad20 { char pad[0x20]; };
struct T102B20 { char padb[4]; };
struct T102Self : T102Pad20, T102B20 {};
struct T102Reg { u32 d[16]; };
extern "C" u8 D_00857CA0[];
extern "C" u8 D_00857CD0[];
extern int D_008735E8;
extern s8 D_008735E4;
extern "C" char D_00891F90[];
extern T102Reg* D_00872D88;
extern s8 D_00872D50;
extern T102Reg D_0087C7C0;
extern W19B D_00891FB0;
extern void* D_008735EC;
extern "C" void func_000FAF80(void* p);
extern "C" void CMessageManager_Construct(T102Reg* r);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(T102Reg* m, void (*d)(), W19B* b);
extern "C" void func_00109FD0(T102Reg* r, T102B20* p);
extern "C" void func_004058F0();
extern "C" void func_00539630(void* p, void (*f)());
extern "C" void func_000D6C10(void* p);
extern "C" void CNutsEnemyLink_Destruct(void* p, int f);
extern "C" void CMessageActor_Destruct(void* p, int f);
extern "C" void TObject_Destruct(void* p, int f);
extern "C" void func_000D6BF0(void* p);
inline void T102DelArr(void* p) { if (p) func_000D6C10((char*)p - 0x10); }
extern "C" char* CEnemyLinker_Destruct(char* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00857CA0;
        *(void**)(self + 0x48) = D_00857CD0;
        if (*(u8*)(self + 0x9C)) {
            if (D_008735E8 > 0) {
                if (--D_008735E8 == 0) {
                    func_000FAF80(D_00891F90);
                    D_008735E4 = 0;
                }
                *(u8*)(self + 0x9C) = 0;
            }
        }
        T102B20* base = (T102Self*)self;
        if (!D_00872D88) {
            if (!D_00872D50) {
                CMessageManager_Construct(&D_0087C7C0);
                func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_00891FB0);
                D_00872D50 = 1;
            }
            D_00872D88 = &D_0087C7C0;
        }
        func_00109FD0(D_00872D88, base);
        *(int*)(self + 0x68) = 0;
        if (*(void**)(self + 0x64)) {
            func_00539630(*(void**)(self + 0x64), func_004058F0);
            *(void**)(self + 0x64) = 0;
        }
        if (*(void**)(self + 0x6C)) {
            T102DelArr(*(void**)(self + 0x6C));
            *(void**)(self + 0x6C) = 0;
        }
        if (*(void**)(self + 0x70)) {
            T102DelArr(*(void**)(self + 0x70));
            *(void**)(self + 0x70) = 0;
        }
        if (D_008735EC == self) D_008735EC = 0;
        CNutsEnemyLink_Destruct(self + 0x4C, -1);
        CMessageActor_Destruct(self + 0x20, 0);
        TObject_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* CEnemyLinker_Destruct was func_00403750 (address 0x00403750); evidence: analysis/naming/names.csv */
