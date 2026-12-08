#!/usr/bin/env python3
"""Run one build stage and record wall time, CPU time, peak RSS and block I/O (no /usr/bin/time on this host).

usage: stagetime.py [--log FILE] [--label NAME] -- CMD ARGS...
Prints and (with --log) appends one TSV line: label, wall_s, user_s, sys_s, cpu%, peak_rss_MiB, read_MiB,
write_MiB, loadavg_1min_at_start, exit status, command. Peak RSS is the largest single descendant process
(getrusage RUSAGE_CHILDREN), I/O is the block-layer reads/writes of all waited descendants (page-cache hits
are not reads). Exit status is the command's.
"""
import os, resource, subprocess, sys, time

def main(a):
    log = label = None
    while a and a[0] != '--':
        if a[0] == '--log': log = a[1]; a = a[2:]
        elif a[0] == '--label': label = a[1]; a = a[2:]
        else: sys.exit(__doc__)
    cmd = a[1:]
    if not cmd: sys.exit(__doc__)
    load = os.getloadavg()[0]
    r0 = resource.getrusage(resource.RUSAGE_CHILDREN); t0 = time.monotonic()
    rc = subprocess.call(cmd)
    t1 = time.monotonic(); r1 = resource.getrusage(resource.RUSAGE_CHILDREN)
    wall = t1 - t0; us = r1.ru_utime - r0.ru_utime; sy = r1.ru_stime - r0.ru_stime
    row = [label or os.path.basename(cmd[0]), '%.2f' % wall, '%.2f' % us, '%.2f' % sy, '%.0f' % (100 * (us + sy) / max(wall, 1e-9)),
           '%.0f' % (r1.ru_maxrss / 1024), '%.1f' % ((r1.ru_inblock - r0.ru_inblock) / 2048),
           '%.1f' % ((r1.ru_oublock - r0.ru_oublock) / 2048), '%.2f' % load, str(rc), ' '.join(cmd)]
    line = '\t'.join(row)
    print('stagetime: ' + line, file=sys.stderr)
    if log:
        new = not os.path.exists(log)
        with open(log, 'a') as f:
            if new: f.write('label\twall_s\tuser_s\tsys_s\tcpu_pct\tpeak_rss_mib\tread_mib\twrite_mib\tload1\trc\tcmd\n')
            f.write(line + '\n')
    sys.exit(rc)

if __name__ == '__main__':
    main(sys.argv[1:])
