#!/usr/bin/env python3
"""Convert the video of all SFD movies to Dreamcast streams: <NAME>.M1V (MPEG-1, 320x176, 30 fps, ~260 kbps, GOP 30,
no B-frames for cheaper SH-4 decode; luma/chroma pre-mapped to the PowerVR2 YUV converter's levels, docs/MOVIE.md).
The audio track is converted by the AICA stage (src/aica/tools/aica_convert.py --only mov, Makefile
$(ST)/movie_audio) to <NAME>.AST next to the M1V on the disc; the movie player plays it through src/aica/aica_movie.h.
Originals stay untouched.

usage: convert_movies.py GAME_ROOT ASSETS_DIR
Output: ASSETS_DIR/converted/movie/{MOVIE1,MOVIE2}/NAME.M1V (conversion cache), staged as a hard link (copy if
linking fails) to ASSETS_DIR/converted/disc/PS2_MOV/{MOVIE1,MOVIE2}/NAME.M1V, and converted/movies.csv.
<NAME>.ADX files of the earlier runtime-ADX movie audio are removed from both trees (one movie-audio path: AST).
Source frame rate per file from sfd_inventory.csv (30 or 29.97). 512x360 -> 320x176 keeps the aspect
within 2% while staying macroblock aligned.
"""
import csv, os, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
FF = os.path.expanduser('~/src/ffmpeg/inst/bin/ffmpeg')
W, H, VBR = 320, 176, '260k'
LEVELS = 'pvr1'   # video level mapping version (converted/movie/LEVELS); a change re-converts the video

def stage(src, dst):
    """dst = src (hard link, or a copy across file systems); replaces a stale dst."""
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.exists(dst):
        if os.path.samefile(src, dst): return
        os.remove(dst)
    try: os.link(src, dst)
    except OSError: shutil.copy2(src, dst)

def main(game, assets):
    inv = {r['path']: r for r in csv.DictReader(open(os.path.join(assets, 'sfd_inventory.csv')))}
    lv = os.path.join(assets, 'converted/movie/LEVELS')   # videos older than this marker predate the level mapping
    os.makedirs(os.path.dirname(lv), exist_ok=True)
    if not os.path.exists(lv) or open(lv).read().strip() != LEVELS: open(lv, 'w').write(LEVELS + '\n')
    t_lv = os.path.getmtime(lv)
    rows = []
    for rel, r in sorted(inv.items()):
        sub = os.path.basename(os.path.dirname(rel)); name = os.path.splitext(os.path.basename(rel))[0]
        od = os.path.join(assets, 'converted/movie', sub); os.makedirs(od, exist_ok=True)
        dd = os.path.join(assets, 'converted/disc/PS2_MOV', sub)
        mv = os.path.join(od, name + '.M1V')
        if os.path.exists(mv) and os.path.getmtime(mv) < t_lv: os.remove(mv)
        if not os.path.exists(mv):
            with tempfile.TemporaryDirectory() as t:
                pre = os.path.join(t, 's')
                subprocess.run([sys.executable, '-I', os.path.join(HERE, 'sfd_demux.py'), os.path.join(game, rel), pre], check=True, capture_output=True)
                fps = r['fps'] or '30'
                dec = subprocess.Popen([FF, '-loglevel', 'error', '-f', 'mpegvideo', '-i', pre + '.m1v', '-f', 'rawvideo', '-pix_fmt', 'yuv420p', 'pipe:1'], stdout=subprocess.PIPE)
                scl = subprocess.Popen([sys.executable, '-I', os.path.join(HERE, 'yuv_scale.py'), r['width'], r['height'], str(W), str(H), '--pvr-levels'], stdin=dec.stdout, stdout=subprocess.PIPE)
                enc = subprocess.run([FF, '-loglevel', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'yuv420p', '-s', f'{W}x{H}', '-r', fps, '-i', 'pipe:0',
                                      '-c:v', 'mpeg1video', '-b:v', VBR, '-g', '30', '-bf', '0', '-f', 'mpeg1video', mv + '.tmp'], stdin=scl.stdout)
                dec.wait(); scl.wait()
                if enc.returncode: print('FAIL video', rel); continue
                os.replace(mv + '.tmp', mv)
        stage(mv, os.path.join(dd, name + '.M1V'))
        for stale in (os.path.join(od, name + '.ADX'), os.path.join(dd, name + '.ADX')):
            if os.path.exists(stale): os.remove(stale)
        ast = os.path.join(dd, name + '.AST')   # written by the AICA stage (may run after this one)
        rows.append([rel, os.path.relpath(mv, assets), os.path.getsize(mv), os.path.relpath(ast, assets),
                     os.path.getsize(ast) if os.path.exists(ast) else 0, r['seconds']])
        print(rel, rows[-1][2], flush=True)
    with open(os.path.join(assets, 'converted/movies.csv'), 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['source', 'video', 'video_bytes', 'audio', 'audio_bytes', 'seconds']); w.writerows(rows)
    print('movies %d, video %.1f MB (audio: AICA stage, PS2_MOV/*.AST)' % (len(rows), sum(r[2] for r in rows) / 1e6))

if __name__ == '__main__':
    main(*sys.argv[1:3])
