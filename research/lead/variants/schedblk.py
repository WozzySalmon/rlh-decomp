"""blk.py DUMP TEXT [all]: the scheduler's listing of the block whose schedule holds TEXT"""
import sys
t=open(sys.argv[1]).read().split('-- basic block ')
for b in t[1:]:
    b=b.split('total time')[0]
    if sys.argv[2] in b:
        i=b.index('insn  code'); j=b.index('Ready list init')
        print('block',b[:12]); print(b[i:j])
        if 'all' in sys.argv: print('\n'.join(l for l in b.split('\n') if 'Ready list (t' in l or 'scheduling insn' in l))
        print('\n'.join(l[:200].rstrip(' -') for l in b[b.index('clock  '):].split('\n') if l.strip(';. ')))
