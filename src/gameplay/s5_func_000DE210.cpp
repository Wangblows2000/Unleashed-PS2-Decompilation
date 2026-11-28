#include "common.h"
extern char D_0087C240[];
extern "C" char* func_000DE210(char* s) {
  for (int i = 0; i < 0x20; i++) {
    char c = s[i];
    if (c == '.') {
      D_0087C240[i] = 0;
      break;
    }
    if (c >= 0x61 && c < 0x7B) D_0087C240[i] = c - 0x20;
    else D_0087C240[i] = c;
    if (!D_0087C240[i]) break;
  }
  return D_0087C240;
}
