#include "common.h"
extern "C" {
int func_0067DA60(int c);
int func_0067DA40(int c);
int func_0067DB18(int c);
int func_0067DA98(int c);
int func_0067DB50(int c);
int func_0067DA80(int c);
int func_0067DB00(int c);
int func_0067DAB0(int c);
int func_0067DB30(int c);
}
extern "C" int func_0015B5A0(int cl, s8 c) {
    switch (cl) {
    case 'a': return func_0067DA60(c) != 0;
    case 'A': return (bool)!func_0067DA60(c);
    case 'w': { bool r = func_0067DA40(c) || c == '_'; return r; }
    case 'W': { bool r = !func_0067DA40(c) && c != '_'; return r; }
    case 's': return func_0067DB18(c) != 0;
    case 'S': return (bool)!func_0067DB18(c);
    case 'd': return func_0067DA98(c) != 0;
    case 'D': return (bool)!func_0067DA98(c);
    case 'x': return func_0067DB50(c) != 0;
    case 'X': return (bool)!func_0067DB50(c);
    case 'c': return func_0067DA80(c) != 0;
    case 'C': return (bool)!func_0067DA80(c);
    case 'p': return func_0067DB00(c) != 0;
    case 'P': return (bool)!func_0067DB00(c);
    case 'l': return func_0067DAB0(c) != 0;
    case 'u': return func_0067DB30(c) != 0;
    }
    return false;
}
