from bs2 import *
IN2={'plain':('','bolt->next = bolt_pool.active; if (bolt->next) bolt->next->prev_link = &bolt->next; bolt->prev_link = &bolt_pool.active; bolt_pool.active = bolt;'),
'hv':('','{ Bolt *head = bolt_pool.active; bolt->next = head; if (head) head->prev_link = &bolt->next; bolt->prev_link = &bolt_pool.active; bolt_pool.active = bolt; }'),
'pool':('static __inline__ void ins(BoltPool *p, Bolt *b) { Bolt *h = p->active; b->next = h; if (h) h->prev_link = &b->next; b->prev_link = &p->active; p->active = b; }\n','ins(&bolt_pool, bolt);'),
'link':('static __inline__ void ins(Bolt **l, Bolt *b) { b->next = *l; if (*l) (*l)->prev_link = &b->next; b->prev_link = l; *l = b; }\n','ins(&bolt_pool.active, bolt);'),
'bsd':('','if ((bolt->next = bolt_pool.active) != 0) bolt_pool.active->prev_link = &bolt->next; bolt_pool.active = bolt; bolt->prev_link = &bolt_pool.active;')}
P='bolt_pool.generation'
GN={'a':('','%s = %s + 1; if (%s > 0xffff) %s = 1; bolt->generation = %s;'%((P,)*5)),
'ret':('static __inline__ int next_gen(void) { %s++; if (%s > 0xffff) %s = 1; return %s; }\n'%((P,)*4),'bolt->generation = next_gen();'),
'retp':('static __inline__ int next_gen(BoltPool *p) { p->generation++; if (p->generation > 0xffff) p->generation = 1; return p->generation; }\n','bolt->generation = next_gen(&bolt_pool);'),
'reti':('static __inline__ int next_gen(int *g) { (*g)++; if (*g > 0xffff) *g = 1; return *g; }\n','bolt->generation = next_gen(&bolt_pool.generation);'),
'stamp':('static __inline__ void stamp(BoltPool *p, Bolt *b) { p->generation++; if (p->generation > 0xffff) p->generation = 1; b->generation = p->generation; }\n','stamp(&bolt_pool, bolt);'),
'tern':('','%s = %s + 1 > 0xffff ? 1 : %s + 1; bolt->generation = %s;'%((P,)*4)),
'tern2':('','%s++; %s = %s > 0xffff ? 1 : %s; bolt->generation = %s;'%((P,)*5)),
'loc':('','{ int g = %s + 1; if (g > 0xffff) g = 1; %s = g; bolt->generation = g; }'%((P,)*2)),
'chain':('','%s++; if (%s > 0xffff) %s = 1; bolt->generation = %s;'%((P,)*4)),
'mask':('','if ((%s = %s + 1) > 0xffff) %s = 1; bolt->generation = %s;'%((P,)*4)),
'min':('','%s++; if (%s <= 0xffff) ; else %s = 1; bolt->generation = %s;'%((P,)*4)),
'ptr':('','{ int *g = &%s; *g = *g + 1; if (*g > 0xffff) *g = 1; bolt->generation = *g; }'%P),
'pptr':('','{ BoltPool *p = &bolt_pool; p->generation++; if (p->generation > 0xffff) p->generation = 1; bolt->generation = p->generation; }'),
}
PP={'d':('','Bolt *bolt = bolt_pool.free; if (bolt == 0) return 0; bolt_pool.free = bolt->next;'),
'popv':('static __inline__ Bolt *pop(BoltPool *p) { Bolt *b = p->free; p->free = b->next; return b; }\n','Bolt *bolt; if (bolt_pool.free == 0) return 0; bolt = pop(&bolt_pool);'),
'e':('','Bolt *bolt; if (bolt_pool.free == 0) return 0; bolt = bolt_pool.free; bolt_pool.free = bolt->next;'),
'e2':('','Bolt *bolt; if (bolt_pool.free == 0) return 0; bolt = bolt_pool.free; bolt_pool.free = bolt_pool.free->next;'),
'popm':('','Bolt *bolt = bolt_pool.free; if (bolt == 0) return 0; if (bolt->next) ; bolt_pool.free = bolt->next;')}
HN={'':('','(bolt->generation << 16) | (bolt - bolt_pool.records)'),'h':('static __inline__ int handle(Bolt *b) { return (b->generation << 16) | (b - bolt_pool.records); }\n','handle(bolt)'),'hp':('static __inline__ int handle(BoltPool *p, Bolt *b) { return (b->generation << 16) | (b - p->records); }\n','handle(&bolt_pool, bolt)')}
RN={'r':('','bolt->random = (float)(rand() % 0xffff) / 65535.0f; bolt->age = 0.0f;'),'ri':('static __inline__ float rnd(void) { return (float)(rand() % 0xffff) / 65535.0f; }\n','bolt->random = rnd(); bolt->age = 0.0f;'),'ra':('','bolt->age = 0.0f; bolt->random = (float)(rand() % 0xffff) / 65535.0f;')}
W={}
for i_,g,p,h,r in itertools.product(IN2,GN,PP,HN,RN):
    x=H+IN2[i_][0]+GN[g][0]+PP[p][0]+HN[h][0]+RN[r][0]+'int bolt_spawn(void)\n{\n    '+'\n    '.join((PP[p][1],IN2[i_][1],GN[g][1],RN[r][1]))+'\n    return '+HN[h][1]+';\n}\n'
    W[(i_,g,p,h,r,0)]=x
    if r=='r': W[(i_,g,p,h,r,1)]=as_cxx(x)
if __name__=='__main__': run(W,16)
