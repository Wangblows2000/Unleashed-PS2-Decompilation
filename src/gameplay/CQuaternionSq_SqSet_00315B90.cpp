#include "common.h"
extern "C" {
extern char D_007D31D0[];
s32 func_00119AD0(void* L);
s32 func_0030A710(char** out, void* L, s32 i);
s32 func_0030A6E0(s32* out, void* L, s32 i);
void func_001191F0(void* L, s32 i, f32* out);
void func_00116D90(void* L, f32 v);
s32 sq_throwerror(void* L, char* m);
}
struct Q { f32 x, y, z, w; };
extern "C" s32 CQuaternionSq_SqSet(Q** self, void* L) {
    s32 top = func_00119AD0(L);
    char* s = 0;
    s32 k = 0;
    if (func_0030A710(&s, L, 2) || func_0030A6E0(&k, L, 2)) {
        if (s) {
            s32 c = s[0];
            if (c == 0 || s[1] != 0) goto err;
            k = (s8)c;
        }
        switch (k) {
        case 0: case 'x': {
            f32 v = 0.0f;
            s32 lt = top < 3;
            if (!lt) func_001191F0(L, 3, &v);
            func_00116D90(L, (*self)->x = v);
            return 1;
        }
        case 1: case 'y': {
            f32 v = 0.0f;
            s32 lt = top < 3;
            if (!lt) func_001191F0(L, 3, &v);
            func_00116D90(L, (*self)->y = v);
            return 1;
        }
        case 2: case 'z': {
            f32 v = 0.0f;
            s32 lt = top < 3;
            if (!lt) func_001191F0(L, 3, &v);
            func_00116D90(L, (*self)->z = v);
            return 1;
        }
        case 3: case 'w': {
            f32 v = 0.0f;
            s32 lt = top < 3;
            if (!lt) func_001191F0(L, 3, &v);
            func_00116D90(L, (*self)->w = v);
            return 1;
        }
        }
    }
err:
    return sq_throwerror(L, D_007D31D0);
}
/* CQuaternionSq_SqSet was func_00315B90 (address 0x00315B90); evidence: analysis/naming/names.csv */
