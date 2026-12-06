#include "common.h"
extern "C" u8 D_00861E50[];
extern "C" u8 D_0084FB30[];
extern "C" s32 D_00873F7C;
extern "C" s8 D_00873F78;
extern "C" char D_008B4080[];
extern "C" void func_000FAF80(void* p);
extern "C" void CVector_Destruct(void* p, int f);
extern "C" void func_00176100(void* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" void* CPlayerSpeedStateReactionAttack_Destruct(char* t, short fl) {
    if (t) {
        *(void**)t = D_00861E50;
        if (*(u8*)(t + 0xB0)) {
            if (D_00873F7C > 0) {
                D_00873F7C = D_00873F7C - 1;
                if (D_00873F7C == 0) {
                    func_000FAF80(D_008B4080);
                    D_00873F78 = 0;
                }
                *(u8*)(t + 0xB0) = 0;
            }
        }
        if (t) {
            *(void**)t = D_0084FB30;
            CVector_Destruct(t + 0xA0, -1);
            CVector_Destruct(t + 0x70, -1);
            func_00176100(t, 0);
        }
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
/* CPlayerSpeedStateReactionAttack_Destruct was func_00694250 (address 0x00694250); evidence: analysis/naming/names.csv */
