"""Draw progress.svg: matching progress for the Saber region (analysis only).

Reads data/status.csv (region, size, status) and data/verified.csv (the
records behind every matched status) and writes progress.svg in the repo root:
two stacked bars, one by function count and one by bytes.

A function counts as matched / matched_hint / matched_asm only when
verified.csv has a record for it with that status; otherwise it falls back to
the light segment and a warning is printed.

Usage: python tools\\progress.py [--out FILE] [--date YYYY-MM-DD] [--quiet]
"""
import argparse
import csv
import datetime
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# (key, label, statuses)
SEGMENTS = [
    ('matched', 'matched', ('matched',)),
    ('hint', 'matched_hint / matched_asm', ('matched_hint', 'matched_asm')),
    ('tried', 'near / attempted', ('near', 'attempted')),
    ('rest', 'unstarted / other', None),  # everything else
]

# Fill colours chosen to read on both white and near-black backgrounds.
FILL = {'matched': '#2e9e4f', 'hint': '#e0a020', 'tried': '#8a8f98', 'rest': None}


def load(path):
    with open(path, newline='') as f:
        return list(csv.DictReader(f))


def collect():
    status_rows = [r for r in load(os.path.join(ROOT, 'data', 'status.csv'))
                   if r['region'] == 'saber']
    verified = {r['address'].lower(): r['status']
                for r in load(os.path.join(ROOT, 'data', 'verified.csv'))}
    counts = {k: 0 for k, _, _ in SEGMENTS}
    sizes = {k: 0 for k, _, _ in SEGMENTS}
    other = {}
    warnings = []
    for r in status_rows:
        st = r['status']
        size = int(r['size'] or 0)
        if st.startswith('matched') and verified.get(r['address'].lower()) != st:
            warnings.append('%s: status %s has no matching verified.csv record'
                            % (r['address'], st))
            st = 'unverified'
        key = 'rest'
        for k, _, sts in SEGMENTS:
            if sts and st in sts:
                key = k
                break
        if key == 'rest' and st != 'unstarted':
            other[st] = other.get(st, 0) + 1
        counts[key] += 1
        sizes[key] += size
    return counts, sizes, other, warnings


def pct(part, whole):
    return 100.0 * part / whole if whole else 0.0


def esc(s):
    return s.replace('&', '&amp;').replace('<', '&lt;').replace('>', '&gt;')


def bar(x, y, w, h, values, total):
    """Stacked bar; non-zero segments get at least 2 px so they stay visible."""
    out = ['<rect class="track" x="%d" y="%d" width="%d" height="%d" rx="4"/>'
           % (x, y, w, h)]
    out.append('<clipPath id="c%d"><rect x="%d" y="%d" width="%d" height="%d" rx="4"/></clipPath>'
               % (y, x, y, w, h))
    out.append('<g clip-path="url(#c%d)">' % y)
    pos = float(x)
    for k, _, _ in SEGMENTS:
        v = values[k]
        if not v or not total:
            continue
        sw = max(2.0, w * v / float(total))
        if k == 'rest':
            sw = x + w - pos
        cls = 'rest' if k == 'rest' else ''
        fill = '' if k == 'rest' else ' fill="%s"' % FILL[k]
        out.append('<rect%s x="%.2f" y="%d" width="%.2f" height="%d"%s/>'
                   % (' class="%s"' % cls if cls else '', pos, y, max(sw, 0), h, fill))
        pos += sw
    out.append('</g>')
    return out


def svg(counts, sizes, date):
    n_total = sum(counts.values())
    b_total = sum(sizes.values())
    n_done = counts['matched'] + counts['hint']
    b_done = sizes['matched'] + sizes['hint']

    W, X, BW, BH = 760, 24, 712, 22
    lines = []
    lines.append('<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="250" '
                 'viewBox="0 0 %d 250" role="img" aria-labelledby="t d">' % (W, W))
    lines.append('<title id="t">TimeShift decompilation progress</title>')
    lines.append('<desc id="d">Saber region: %d of %d functions matched (%.1f%%), '
                 '%d of %d bytes (%.1f%%). Last updated %s.</desc>'
                 % (n_done, n_total, pct(n_done, n_total), b_done, b_total,
                    pct(b_done, b_total), date))
    lines.append('''<style>
  .card { fill: #ffffff; stroke: #d0d7de; }
  .track { fill: #eef0f3; }
  .rest { fill: #dfe3e8; }
  text { font-family: -apple-system, "Segoe UI", Helvetica, Arial, sans-serif; fill: #1f2328; }
  .muted { fill: #57606a; }
  .h { font-size: 16px; font-weight: 600; }
  .l { font-size: 13px; font-weight: 600; }
  .n { font-size: 13px; }
  .s { font-size: 12px; }
  @media (prefers-color-scheme: dark) {
    .card { fill: #161b22; stroke: #30363d; }
    .track { fill: #21262d; }
    .rest { fill: #373e47; }
    text { fill: #e6edf3; }
    .muted { fill: #9198a1; }
  }
</style>''')
    lines.append('<rect class="card" x="0.5" y="0.5" width="%d" height="249" rx="8"/>' % (W - 1))
    lines.append('<text class="h" x="%d" y="32">TimeShift decompilation: Saber code</text>' % X)
    lines.append('<text class="s muted" x="%d" y="32" text-anchor="end">last updated %s</text>'
                 % (W - X, date))

    rows = [
        ('By functions', counts, n_total,
         '%s of %s functions, %.1f%%' % ('{:,}'.format(n_done), '{:,}'.format(n_total),
                                         pct(n_done, n_total))),
        ('By bytes', sizes, b_total,
         '%s of %s bytes, %.1f%%' % ('{:,}'.format(b_done), '{:,}'.format(b_total),
                                     pct(b_done, b_total))),
    ]
    y = 62
    for label, values, total, text in rows:
        lines.append('<text class="l" x="%d" y="%d">%s</text>' % (X, y, label))
        lines.append('<text class="n" x="%d" y="%d" text-anchor="end">%s</text>'
                     % (W - X, y, esc(text)))
        lines.extend(bar(X, y + 8, BW, BH, values, total))
        y += 64

    # legend
    lx, ly = X, y + 2
    for k, label, _ in SEGMENTS:
        if k == 'rest':
            lines.append('<rect class="rest" x="%d" y="%d" width="12" height="12" rx="2"/>' % (lx, ly - 10))
        else:
            lines.append('<rect x="%d" y="%d" width="12" height="12" rx="2" fill="%s"/>'
                         % (lx, ly - 10, FILL[k]))
        t = '%s (%s)' % (label, '{:,}'.format(counts[k]))
        lines.append('<text class="s" x="%d" y="%d">%s</text>' % (lx + 18, ly, esc(t)))
        lx += 18 + int(len(t) * 6.6) + 22
    lines.append('<text class="s muted" x="%d" y="%d">Saber region 0x401000-0x9bd000. '
                 'Bytes = function sizes in data/status.csv. Green counts in status.py summary.</text>'
                 % (X, ly + 26))
    lines.append('</svg>')
    return '\n'.join(lines) + '\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--out', default=os.path.join(ROOT, 'progress.svg'))
    ap.add_argument('--date', default=datetime.date.today().isoformat())
    ap.add_argument('--quiet', action='store_true')
    args = ap.parse_args()

    counts, sizes, other, warnings = collect()
    for w in warnings:
        print('warning:', w, file=sys.stderr)
    with open(args.out, 'w', newline='\n', encoding='utf-8') as f:
        f.write(svg(counts, sizes, args.date))
    if args.quiet:
        return
    n_total, b_total = sum(counts.values()), sum(sizes.values())
    print('%-28s %8s %7s %12s %7s' % ('segment', 'funcs', '%', 'bytes', '%'))
    for k, label, _ in SEGMENTS:
        print('%-28s %8s %6.2f%% %12s %6.2f%%' % (label, '{:,}'.format(counts[k]),
              pct(counts[k], n_total), '{:,}'.format(sizes[k]), pct(sizes[k], b_total)))
    print('%-28s %8s %7s %12s' % ('total', '{:,}'.format(n_total), '', '{:,}'.format(b_total)))
    if other:
        print('"unstarted / other" holds besides unstarted: ' + ', '.join('%s %d' % kv for kv in sorted(other.items())))
    print('wrote', os.path.relpath(args.out, ROOT))


if __name__ == '__main__':
    main()
