"""slog.py DUMP REGEX [skip]: scheduler's ready lists and visualization of the block whose visualization matches REGEX"""
import re,sys
t=open(sys.argv[1]).read(); B=re.split(r'(?=;;\s+-- basic block \d+ from)',t)
h=[b for b in B if re.search(sys.argv[2],b)]
b=h[int(sys.argv[3]) if len(sys.argv)>3 else 0]
for l in b.split('\n'):
    if 'Ready list (t' in l or re.match(r';;\s+\d+\s+',l) or '-- basic block' in l: print(re.sub(r'\s{6,}','   ',l)[:170].replace('------------------------------','-'))
