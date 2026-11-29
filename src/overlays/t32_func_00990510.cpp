#include "common.h"
extern "C" const char* D_0099E740[];
extern "C" const char* D_0099E750[];
extern "C" const char* D_0099E768[];
extern "C" const char* D_0099E780[];
extern "C" const char* D_0099E798[];
extern "C" const char* D_0099E7A8[];
extern "C" const char* D_0099E7C0[];
extern "C" const char* D_0099E7D8[];
extern "C" const char* D_0099E7E8[];
extern "C" const char* D_0099E800[];
extern "C" const char* D_0099E818[];
extern "C" const char* D_0099E830[];
extern "C" const char* D_0099E848[];
extern "C" const char* D_0099E858[];
extern "C" const char* D_0099E868[];
extern "C" const char* D_0099E880[];
extern "C" const char* D_0099E898[];
extern "C" const char* D_0099E8B0[];
extern "C" const char* D_0099E8C8[];
extern "C" const char* D_0099E710[];
extern "C" const char* D_0099E728[];
extern "C" const char* D_0099E8E0[];
extern "C" const char* D_0099E8F8[];
extern "C" const char* D_0099E910[];
extern "C" const char* D_0099E928[];
extern "C" const char* D_0099E940[];
extern "C" const char* D_0099E958[];
extern "C" const char* D_0099E968[];
extern "C" const char* D_0099E978[];
extern "C" const char* D_0099E988[];
extern "C" const char* D_0099E998[];
extern "C" const char* D_0099E9A8[];
extern "C" const char* D_0099E9B8[];
extern "C" const char* D_0099E9C8[];
extern "C" const char* D_0099E9D8[];
extern "C" const char* D_0099E9E8[];
struct S { u8 p0[0x594]; void* p594; u8 p598[0xE50 - 0x598]; s32 aE50[49]; };
extern "C" s32 func_0039CCA0(void*, const char*);
extern "C" void func_00990510(S* s) {
    const char* tbl[36] = { D_0099E740[0], D_0099E750[0], D_0099E768[0], D_0099E780[0], D_0099E798[0], D_0099E7A8[0], D_0099E7C0[0], D_0099E7D8[0], D_0099E7E8[0], D_0099E800[0], D_0099E818[0], D_0099E830[0], D_0099E848[0], D_0099E858[0], D_0099E868[0], D_0099E880[0], D_0099E898[0], D_0099E8B0[0], D_0099E8C8[0], D_0099E710[0], D_0099E728[0], D_0099E8E0[0], D_0099E8F8[0], D_0099E910[0], D_0099E928[0], D_0099E940[0], D_0099E958[0], D_0099E968[0], D_0099E978[0], D_0099E988[0], D_0099E998[0], D_0099E9A8[0], D_0099E9B8[0], D_0099E9C8[0], D_0099E9D8[0], D_0099E9E8[0] };
    if (s->p594 != 0) {
        for (u32 i = 0; i < 49; i++) {
            if (i < 36) s->aE50[i] = func_0039CCA0(s->p594, tbl[i]);
            else s->aE50[i] = i - 36;
        }
    }
}
