"""stale.py ROOT: placeholder names that comments still mention though no code has them (the file, or anywhere)"""
import re,glob,sys,collections
R=sys.argv[1].rstrip('/')+'/'; T={f:open(f).read() for f in sorted(glob.glob(R+'src/*.c')+glob.glob(R+'include/*.h'))}
code=collections.Counter(); 
for t in T.values(): code.update(set(re.findall(r'\b[A-Za-z_]\w*\b',re.sub(r'/\*.*?\*/',' ',t,flags=re.S))))
PH=re.compile(r'\b(?:(?:alt_)?(?:field|unknown|word|half|byte|saved|answer|swarm_field)_?[0-9a-f]{1,3}|[wf][0-9a-f]{2}|\w+_word_?\d+|(?:instance|scale|tex_state|colour)_[ab]|shell_kind\w*|exclude_word37|back_axis|override_state|hold_idle|variant_hold|goal_node|follow_actor|drain_gauge|trail_cap|children_head|clear_body_flag|screen05_toggle|BLEND_FUNCTION|BlastData|other_stick_whole|iop_status_word|stream_memory_left|unknown_pad)\b')
for f,t in T.items():
    for m in re.finditer(r'/\*.*?\*/',t,re.S):
        for q in PH.finditer(m.group(0)):
            if not code[q.group(0)]: print(f.replace(R,''),t.count('\n',0,m.start()+q.start())+1,q.group(0),'|',' '.join(m.group(0)[max(0,q.start()-60):q.end()+50].split()))
