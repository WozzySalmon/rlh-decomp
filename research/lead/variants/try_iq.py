import sys; SEED=int(sys.argv[1]) if len(sys.argv)>1 else 1; sys.argv=['x']
from argo import *
import clm,random
n='inv_quick_slots_draw'; t=open(ROOT+'/research/lead/nearstart/'+n+'.c').read(); O_=orig(n,94,(-99999,-99999)); BX=[N(z) for z in O_]
i=t.index('void inv_quick_slots_draw('); H=t[:i].replace('#define BUILT_AS_CXX\n','')
TAIL={0:'    for (i = 0; menu_quick_slot_texts[i].text != 0; i++) { text_set_colour(text_colour_bright); if (i <= 0) text_set_colour(text_colour_dim); text_from_fb_x(menu_quick_slot_texts[i].x, menu_quick_slot_texts[i].y); text_layout(menu_quick_slot_texts[i].text, 0, 0, 0, 0, 1.0f); }\n',
1:'    for (i = 0; menu_quick_slot_texts[i].text; i++) { text_set_colour(text_colour_bright); if (i < 1) text_set_colour(text_colour_dim); text_from_fb_x(menu_quick_slot_texts[i].x, menu_quick_slot_texts[i].y); text_layout(menu_quick_slot_texts[i].text, 0, 0, 0, 0, 1.0f); }\n'}
ST={'fc':['font_current = 0;'],'clip':['text_set_clip(10, 10, 438, 630);'],'y':['y = 0xac0000;','y = 172 << 16;'],'dy':['dy = -0x180000;','','dy = -24 << 16;'],'lab':['label = quick_slot_empty_labels;',''],'tab':['tab = (int *)item_table;','tab = (int *)item_table + 80;','','tab = &((int *)item_table)[80];'],'i':['i = 0;','']}
K=list(ST)
YS=['y += dy;','y -= 0x180000;','y += -0x180000;']
def mk(s):
    o,a,ys,lf,pos,tl,cx,fx=s; a=dict(zip(K,a))
    has=lambda k:ST[k][a[k]%len(ST[k])]!=''
    if ys==0 and not has('dy'): ys=1
    tabx='tab[80 + i]' if 'item_table;' in ST['tab'][a['tab']%4] else ('tab[i]' if has('tab') else '((int *)item_table)[80 + i]')
    if fx&1 and has('tab') and tabx=='tab[i]': tabx='*tab++'
    labx='*label' if has('lab') else 'quick_slot_empty_labels[i]'
    pre='    '+'\n    '.join(x for x in (ST[k][a[k]%len(ST[k])] for k in o) if x)+'\n'
    yx=YS[ys]; lx='label++;' if has('lab') else ''
    call='text_from_fb_x(200, y >> 16); text_layout(%s, 0, 0, 0, 0, 1.2f);'%labx
    if fx&2 and has('lab'): call='text_from_fb_x(200, y >> 16); text_layout(*label, 0, 0, 0, 0, 1.2f);'
    end=' '.join(x for x in ((lx,yx) if pos==0 else (yx,lx)) if x)
    init='' if has('i') else 'i = 0'
    if lf==0: loop='    for (%s; i < 3; i++) { if (%s < 0) { %s } %s }\n'%(init,tabx,call,end)
    elif lf==1: loop='    for (%s; i < 3; i++, %s) if (%s < 0) { %s }\n'%(init,end.replace(';',',').rstrip(','),tabx,call)
    elif lf==2: loop='    %s do { if (%s < 0) { %s } %s i++; } while (i < 3);\n'%(init+';' if init else '',tabx,call,end)
    else: loop='    for (%s; i < 3; i++) { if (%s >= 0) { %s continue; } %s %s }\n'%(init,tabx,end,call,end)
    x=H+'void inv_quick_slots_draw(MenuView *view)\n{\n    int i; int y; int dy; int *tab; char **label;\n'+pre+loop+'    ui_model_render(view, MODEL_CLUMP(414), 1);\n'+TAIL[tl]+'}\n'
    return as_cxx(x) if cx else x
def sc(s):
    try: return dist([N(z) for z in ours(mk(s),n)[0]],BX)
    except BaseException as e: return 9999
def mv(s,r):
    o,a,ys,lf,pos,tl,cx,fx=list(s[0]),list(s[1]),*s[2:]; x=r.random()
    if x<.45: q=r.randrange(len(o)); v=o.pop(q); o.insert(r.randrange(len(o)+1),v)
    elif x<.65: k=r.randrange(len(K)); a[k]=r.randrange(len(ST[K[k]]))
    elif x<.75: ys=r.randrange(3)
    elif x<.83: lf=r.randrange(4)
    elif x<.88: pos^=1
    elif x<.91: tl^=1
    elif x<.95: cx^=1
    else: fx=r.randrange(4)
    if o.index('clip')<0: pass
    return (tuple(o),tuple(a),ys,lf,pos,tl,cx,fx)
s0=(('fc','clip','dy','y','lab','tab','i'),(0,0,0,0,0,0,1),0,0,0,0,1,0)
if __name__=='__main__':
    print(sc(s0)); b=clm.go(sc,s0,mv,25,T0=2,seed=SEED); open('w/iq.c','w').write(mk(b[1]))
