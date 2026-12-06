#include "common.h"
extern "C" char* func_00164070();
extern "C" void EnmFireMaster_CStateDamage_vfunc06_ENM_NIGH() {
    char* p = func_00164070();
    *(s32*)(p + 0xD74) = 0;
    if (*(s32*)(p + 0x1060) == 1) {
        *(s32*)(p + 0xD34) = 4;
        *(s32*)(p + 0x10C0) = 0;
    }
}
