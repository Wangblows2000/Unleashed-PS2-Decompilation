#include "common.h"
struct T { u8 p0[0xA50]; s32 unkA50; };
extern "C" s32 func_0098D5E0(T* s, s32 k) {
    switch (s->unkA50) {
    case 0:
        switch (k) {
        case 0: case 1: case 2: case 3: case 4: return 1;
        }
    case 1:
        switch (k) {
        case 0: case 1: case 2: return 1;
        case 3: case 4: return 2;
        }
    case 2:
        switch (k) {
        case 0: case 1: return 2;
        case 2: case 3: return 3;
        case 4: return 1;
        }
    }
    return 0;
}
