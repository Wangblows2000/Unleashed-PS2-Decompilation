#include "common.h"
extern "C" char D_00815BF8[];
extern "C" char D_00815C08[];
extern "C" int func_00681AF0(const char* s);
extern "C" int func_00681230(char* d, const char* f, ...);
extern "C" int func_004DEE60(char* s);
extern "C" bool func_00502230(char* s) {
    char buf[128];
    int n = func_00681AF0(D_00815BF8);
    if ((s[0] == 'o' || s[0] == 'O') && (s[1] == 'n' || s[1] == 'N') && (s[2] == 'e' || s[2] == 'E')) {
        func_00681230(buf, D_00815C08, s + n);
    } else if ((s[1] == 'o' || s[0] == 'O') && (s[2] == 'n' || s[0] == 'N') && (s[3] == 'e' || s[0] == 'E')) {
        func_00681230(buf, D_00815C08, s + (n + 1));
    } else if ((s[2] == 'o' || s[0] == 'O') && (s[3] == 'n' || s[0] == 'N') && (s[4] == 'e' || s[0] == 'E')) {
        func_00681230(buf, D_00815C08, s + (n + 2));
    } else {
        func_00681230(buf, D_00815C08, s);
    }
    return func_004DEE60(buf) >= 0;
}
