#include "common.h"
struct S_0010D350 { char pad[0x8A]; s16 h8A; char pad2[4]; s32 p90; };
extern "C" int func_0010D350(S_0010D350* s) {
    if (!s->h8A) return 0;
    switch (s->p90) {
    case 0xA: case 0xB: case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12: case 0x6E: case 0x6F: case 0x70: case 0x71: case 0x72: case 0x73: case 0x74: case 0x75: case 0x76: case 0x77: case 0x78:
        return 1;
    }
    return 0;
}
