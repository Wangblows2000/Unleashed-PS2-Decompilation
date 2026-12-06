#include "common.h"
extern "C" u8 D_007F5A90[];
extern "C" s32 func_00119AD0(void*);
extern "C" void* sq_throwerror(void*, void*);
extern "C" void SquirrelObject_Construct(void*);
extern "C" s32 func_0030A730(void*, void*, s32);
extern "C" void func_003DBF70(void*, void*, s32);
extern "C" void SquirrelObject_Destruct(void*, s32);
struct L { char b[16]; };
extern "C" void* TChipTalk_SQ_SetTalkData(u8* self, void* a1) {
    if (func_00119AD0(a1) != 2) return sq_throwerror(a1, D_007F5A90);
    L l;
    SquirrelObject_Construct(&l);
    if (func_0030A730(&l, a1, 2) == 0) {
        void* r = sq_throwerror(a1, D_007F5A90);
        SquirrelObject_Destruct(&l, -1);
        return r;
    }
    func_003DBF70(self + 0x5C, &l, 1);
    SquirrelObject_Destruct(&l, -1);
    return 0;
}
/* TChipTalk_SQ_SetTalkData was func_003F70D0 (address 0x003F70D0); evidence: analysis/naming/names.csv */
