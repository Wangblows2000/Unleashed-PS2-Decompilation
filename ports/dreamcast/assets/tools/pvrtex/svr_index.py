#!/usr/bin/env python3
"""Index-only pass: converted/svr_index.tsv (sha1 -> path of every unpacked .svr), without the .DT conversion.

usage: svr_index.py ASSETS_DIR [--rescan]
Same file, format and cache key as the textures stage (convert_textures.svr_index, imported, not copied):
assets/tools/buttons/gen_buttons.py reads it, and the AFS path needs nothing else from the textures stage
(native PVN1 leaves are converted inside build_dc_afs.py by assets/tools/pvrtex/afs_plugin.py). A rerun reads the
cached index while extracted/oneps2/one_tree.csv is unchanged; --rescan rehashes every .svr.
"""
import os, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import convert_textures


def main(a):
    if not a:
        sys.exit(__doc__)
    assets = a[0]
    os.makedirs(os.path.join(assets, 'converted'), exist_ok=True)
    rows = convert_textures.svr_index(assets, os.path.join(assets, 'extracted/oneps2/unpacked'), '--rescan' in a)
    print('svr_index: %d .svr, %d unique -> %s' % (len(rows), len({h for h, _ in rows}),
                                                os.path.join(assets, 'converted/svr_index.tsv')))


if __name__ == '__main__':
    main(sys.argv[1:])
