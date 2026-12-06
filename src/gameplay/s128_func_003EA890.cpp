#include "common.h"
extern "C" u8 D_00857470[];
extern "C" u8 D_008574A0[];
extern "C" u8 D_008574F0[];
extern "C" u8 D_00857520[];
extern "C" void MoveSystem_Destruct2(void*, int);
extern "C" void func_00108F90(void*);
extern "C" void func_000DA190(void*);
extern "C" void func_003D7B40(void*);
extern "C" void func_005396D0(void*, void*, int, int);
extern "C" void Gimmick_Destruct(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" void NNTexList_Destruct(void*);
extern "C" void NNModel_Destruct(void*);
class UnkVirt_003EA890 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); };
class R { public: virtual ~R(); u16 f4; s16 f6; };
extern "C" void* GimEvilColumn2_Destruct2(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_00857470;
        *(void**)(t + 0x48) = D_008574A0;
        MoveSystem_Destruct2(t + 0x270, -1);
        if (t) {
            *(void**)(t + 0x1C) = D_008574F0;
            *(void**)(t + 0x48) = D_00857520;
            ((UnkVirt_003EA890*)t)->v26();
            func_00108F90(t);
            R* r = *(R**)(t + 0x264);
            if (r) {
                if (r->f4 != 0) {
                    if (--r->f6 == 0) {
                        delete r;
                    }
                }
                *(R**)(t + 0x264) = 0;
            }
            for (u32 i = 0; i < 3; i++) {
                func_000DA190(t + 0x21C + i * 24);
                func_003D7B40(t + 0x1BC + i * 32);
            }
            func_005396D0(t + 0x21C, (void*)NNTexList_Destruct, 0x18, 3);
            func_005396D0(t + 0x1BC, (void*)NNModel_Destruct, 0x20, 3);
            Gimmick_Destruct(t, 0);
        }
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
/* GimEvilColumn2_Destruct2 was func_003EA890 (address 0x003EA890); evidence: analysis/naming/names.csv */
