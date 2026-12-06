#!/usr/bin/env python3
"""Convert all SFD movies to Dreamcast streams: <NAME>.M1V (MPEG-1, 320x176, 30 fps, ~260 kbps, GOP 30,
no B-frames for cheaper SH-4 decode) + <NAME>.ADX (CRI ADX, stereo, 22,050 Hz). Originals stay untouched.

usage: convert_movies.py GAME_ROOT ASSETS_DIR
Output: ASSETS_DIR/converted/movie/{MOVIE1,MOVIE2}/NAME.M1V|ADX and converted/movies.csv.
Source frame rate per file from sfd_inventory.csv (30 or 29.97). 512x360 -> 320x176 keeps the aspect
within 2% while staying macroblock aligned.
"""
import csv, os, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
FF = os.path.expanduser('~/src/ffmpeg/inst/bin/ffmpeg')
W, H, VBR, AR = 320, 176, '260k', 22050

def main(game, assets):
    inv = {r['path']: r for r in csv.DictReader(open(os.path.join(assets, 'sfd_inventory.csv')))}
    rows = []
    for rel, r in sorted(inv.items()):
        sub = os.path.basename(os.path.dirname(rel)); name = os.path.splitext(os.path.basename(rel))[0]
        od = os.path.join(assets, 'converted/movie', sub); os.makedirs(od, exist_ok=True)
        mv, ad = os.path.join(od, name + '.M1V'), os.path.join(od, name + '.ADX')
        if not (os.path.exists(mv) and os.path.exists(ad)):
            with tempfile.TemporaryDirectory() as t:
                pre = os.path.join(t, 's')
                subprocess.run([sys.executable, '-I', os.path.join(HERE, 'sfd_demux.py'), os.path.join(game, rel), pre], check=True, capture_output=True)
                fps = r['fps'] or '30'
                dec = subprocess.Popen([FF, '-loglevel', 'error', '-f', 'mpegvideo', '-i', pre + '.m1v', '-f', 'rawvideo', '-pix_fmt', 'yuv420p', 'pipe:1'], stdout=subprocess.PIPE)
                scl = subprocess.Popen([sys.executable, '-I', os.path.join(HERE, 'yuv_scale.py'), r['width'], r['height'], str(W), str(H)], stdin=dec.stdout, stdout=subprocess.PIPE)
                enc = subprocess.run([FF, '-loglevel', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'yuv420p', '-s', f'{W}x{H}', '-r', fps, '-i', 'pipe:0',
                                      '-c:v', 'mpeg1video', '-b:v', VBR, '-g', '30', '-bf', '0', '-f', 'mpeg1video', mv + '.tmp'], stdin=scl.stdout)
                dec.wait(); scl.wait()
                if enc.returncode: print('FAIL video', rel); continue
                subprocess.run([FF, '-loglevel', 'error', '-y', '-i', pre + '.adx', '-ar', str(AR), '-c:a', 'adpcm_adx', '-f', 'adx', ad + '.tmp'], check=True)
                os.replace(mv + '.tmp', mv); os.replace(ad + '.tmp', ad)
        rows.append([rel, os.path.relpath(mv, assets), os.path.getsize(mv), os.path.relpath(ad, assets), os.path.getsize(ad), r['seconds']])
        print(rel, rows[-1][2], rows[-1][4], flush=True)
    with open(os.path.join(assets, 'converted/movies.csv'), 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['source', 'video', 'video_bytes', 'audio', 'audio_bytes', 'seconds']); w.writerows(rows)
    print('movies %d, video %.1f MB, audio %.1f MB' % (len(rows), sum(r[2] for r in rows) / 1e6, sum(r[4] for r in rows) / 1e6))

if __name__ == '__main__':
    main(*sys.argv[1:3])
