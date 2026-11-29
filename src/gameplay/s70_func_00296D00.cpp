#include "common.h"
struct S70Z { char q[0x10]; int f10; char p[0x3C]; };
struct S70W { char p0[0x4F0]; int n; int x; S70Z* arr; };
extern "C" int func_00296D00(S70W* w, int k, int i) {
  int r = 0;
  if (k == 4) r = 2;
  if (k == 6) r = 1;
  if (k == 8) {
    if (i >= 0 && i < w->n && w->arr[i].f10 == 1) r = 1;
  }
  if (k == 9) r = 1;
  if (k == 10) r = 1;
  if (k == 11) r = 1;
  if (k == 12) r = 2;
  return r;
}
