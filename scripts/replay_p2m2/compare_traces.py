#!/usr/bin/env python3
"""Two traces of the same play, row by row by update counter: the owner's
live trace and a replay of their input recording (replay_p2m2.py).

  python3 scripts/replay_p2m2/compare_traces.py LIVE.jsonl.gz REPLAY.jsonl.gz

Compares every field but `raw` (the memory a row changed since the row
before: it depends on which rows each run caught). Prints the updates both
have, how many are equal, and the first that differs and in what.
"""
import gzip
import json
import sys


def rows(path):
    opener = gzip.open if path.endswith('.gz') else open
    out = {}
    with opener(path, 'rt') as f:
        for line in f:
            row = json.loads(line)
            row.pop('raw', None)
            out[row['u']] = row
    return out


def differ(a, b, path=''):
    """The first path where a and b differ, or None."""
    if type(a) is not type(b):
        return path or '.'
    if isinstance(a, dict):
        for k in sorted(set(a) | set(b)):
            if k not in a or k not in b:
                return f'{path}.{k} (only one has it)'
            d = differ(a[k], b[k], f'{path}.{k}')
            if d:
                return d
        return None
    if isinstance(a, list):
        if len(a) != len(b):
            return f'{path} (length {len(a)} / {len(b)})'
        for i, (x, y) in enumerate(zip(a, b)):
            d = differ(x, y, f'{path}[{i}]')
            if d:
                return d
        return None
    return None if a == b else f'{path}: {a!r} / {b!r}'


def main():
    live, replay = rows(sys.argv[1]), rows(sys.argv[2])
    both = sorted(set(live) & set(replay))
    print(f'live {len(live)} rows (u {min(live)}-{max(live)}), replay {len(replay)} rows '
          f'(u {min(replay)}-{max(replay)}), {len(both)} updates in both')
    equal, first = 0, None
    for u in both:
        d = differ(live[u], replay[u])
        if d is None:
            equal += 1
        elif first is None:
            first = (u, d, live[u]['level'])
    print(f'{equal} of {len(both)} equal')
    if first:
        print(f'first difference: update {first[0]} ({first[2]}): {first[1][:300]}')
        last_equal = max((u for u in both if u < first[0]), default=None)
        print(f'equal through update {last_equal}')


if __name__ == '__main__':
    main()
