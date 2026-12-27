#!/usr/bin/env python3
"""Which hot functions of a linked game lost their block layout: src/mem/blocks.txt has them, but for another flow graph (blkpack.cc then keeps GCC's order
and says nothing), or not at all.

usage: blkmiss.py ELF [blocks.txt] [--all]
Prints counts and the names of the hot ones (src/gametext/text_order.txt: the functions with a place of their own), --all: every name. Always exit 0: a lost layout costs cache
misses, never correctness. New list: tools/prof/newblocks.sh. The Makefile calls it after each link."""
import collections, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import blocks
a = [x for x in sys.argv[1:] if x != '--all']; elf = a[0]; lst = a[1] if len(a) > 1 else blocks.PORT + '/src/mem/blocks.txt'
if '.debug_blk' not in blocks.sections(elf): print('blkmiss: the plugin blkpack did not run: no function has the layout of blocks.txt'); sys.exit(0)
have = collections.defaultdict(set); there = collections.defaultdict(set)
for l in open(lst):
    p = l.split()
    if p and p[0][0] != '#': have[p[0]].add((int(p[1]), int(p[2], 16)))
for _, crc, n, name, _ in blocks.records(elf): there[name].add((n, crc))
size = collections.defaultdict(int)
for _, z, n in blocks.functions(elf): size[n] = max(size[n], z)
old = {n for n in have if n in there and not have[n] & there[n]}
hot = []
for l in open(blocks.PORT + '/src/gametext/text_order.txt'):
    p = l.split()
    if p and p[0][0] != '#': hot.append('_' + p[0].lstrip('+').split(':')[-1])
new = [n for n in dict.fromkeys(hot) if size[n] >= 96 and n not in have]     # (smaller ones: three lines at most)
lost = [n for n in dict.fromkeys(hot) if n in old]
print('blkmiss: block layout: %d functions have it, %d on the list have changed since (GCC\'s order now), %d of them hot; %d hot ones are not on the list'
      % (sum(1 for n in have if have[n] & there[n]), len(old), len(lost), len(new)))
for t, v in (('changed', sorted(old) if '--all' in sys.argv else lost), ('not on the list', new)):
    if v: print('blkmiss: %s: %s' % (t, ' '.join(n[1:] for n in sorted(v, key=lambda n: -size[n])[:None if '--all' in sys.argv else 24])))
if len(lost) + len(new) > 20: print('blkmiss: make the list again: tools/prof/newblocks.sh (docs/BUILD_PERF.md "Rare blocks")')
