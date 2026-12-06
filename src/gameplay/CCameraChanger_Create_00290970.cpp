#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, int f);
extern "C" void* func_000E5540(void* p, int k);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" char D_00877120[];
extern "C" char D_00881400[];
extern "C" s8 D_00872C48;
extern "C" void* D_00872CD8;
class CC_CCameraChanger {
public:
    char pad[0x690];
    CC_CCameraChanger(void* p);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CC_CCameraChanger* CCameraChanger_Create(void* p) {
    void* q;
    if (p) {
        q = p;
    } else {
        if (D_00872CD8 == 0) {
            if (D_00872C48 == 0) {
                TMainTask_Construct(D_00877120);
                __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00881400);
                D_00872C48 = 1;
            }
            D_00872CD8 = D_00877120;
        }
        q = func_000E5540(D_00872CD8, 0xD);
    }
    return new CC_CCameraChanger(q);
}
/* CCameraChanger_Create was func_00290970 (address 0x00290970); evidence: analysis/naming/names.csv */
