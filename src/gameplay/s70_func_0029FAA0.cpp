#include "common.h"
struct S70I { int f0; s16 f4; u8 f6; u8 f7; int f8; };
struct S70J { S70I h; char p[0x200 - 0xC]; u8 f200; };
struct S70K2 { char p[0x110]; S70J* in; };
struct S70L2 { S70K2* in; };
extern "C" {
void func_002E1F60(void*, void*);
void func_0029F8A0(void*, void*);
void func_0029F870(void*, void*);
void func_0029F850(void*, void*);
void func_0029F7F0(void*, void*);
void func_0029F7C0(void*, void*);
void func_0029F730(void*, void*);
void func_0029F720(void*, void*);
}
extern "C" S70K2* func_0029FAA0(S70K2* d, S70K2* s) {
  S70J* sj = s->in;
  S70J* dj = d->in;
  dj->h.f0 = sj->h.f0;
  dj->h.f4 = sj->h.f4;
  dj->h.f6 = sj->h.f6;
  dj->h.f7 = sj->h.f7;
  dj->h.f8 = sj->h.f8;
  char* sc = (char*)sj;
  char* dc = (char*)dj;
  func_002E1F60(dc + 0xC, sc + 0xC);
  func_002E1F60(dc + 0x10, sc + 0x10);
  func_002E1F60(dc + 0x14, sc + 0x14);
  func_0029F8A0(dc + 0x20, sc + 0x20);
  func_0029F870(dc + 0x160, sc + 0x160);
  func_0029F850(dc + 0x178, sc + 0x178);
  func_0029F7F0(dc + 0x184, sc + 0x184);
  func_0029F7F0(dc + 0x1B0, sc + 0x1B0);
  func_0029F7C0(dc + 0x1DC, sc + 0x1DC);
  func_0029F730(dc + 0x1E8, sc + 0x1E8);
  func_0029F720(dc + 0x1F4, sc + 0x1F4);
  dj->f200 = sj->f200;
  *(S70K2**)d->in = d;
  return d;
}
