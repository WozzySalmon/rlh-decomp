from tryv import *
from al import asweep,put,aone
import itertools,sys
def split(n):
    t=src(n); i=t.index('*/')+3; return t[:i],t[i:].lstrip('\n')
V={}
def both(n,k,t): V[n,k]=t; V[n,k+'x']=as_cxx(t)
# light
h,b=split('light_phase_intensity')
i=b.index('    case 3:'); j=b.index('    default:')
for k,e in enumerate(('d->intensity * (seconds - d->phase_time) / seconds','(seconds - d->phase_time) * d->intensity / seconds','(d->intensity * (seconds - d->phase_time)) / seconds')):
    for m,w in enumerate(('        if (seconds != 0.0f)\n            return %s;\n','        if (seconds != 0.0f)\n            return %s;\n        break;\n','        if (seconds == 0.0f)\n            break;\n        return %s;\n')):
        t=b[:i]+'    case 3:\n'+w%e+b[j:]; both('light_phase_intensity',f'a{k}{m}',h+t)
        both('light_phase_intensity',f'b{k}{m}',h+t.replace('    default:\n        return 0.0f;\n    }\n','    }\n    return 0.0f;\n'))
# weapon draw
h,b=split('player_start_weapon_draw_or_stow'); H='#include "player.h"\n\n'
grepw=None
D='''/* The words this reads of the player's data block (player +0x168). */
typedef struct {
    char unknown_00[0x6c];
    int weapon_type;             /* +0x6c */
    char unknown_70[4];
    Actor *weapon;               /* +0x74 */
    char unknown_78[0x2c];
    int upper_request;           /* +0xa4 */
} DrawData;

'''
for k,b_ in {'a':'''    DrawData *d = (DrawData *)ACTOR_DATA(&p->actor);

    p->state = state;
    player_start_clip_unless_playing(p, 1, 1);
    if (actor_is_weapon(d->weapon) && (!check_pistol || d->weapon_type != WEAPON_FIRST_TYPE)) {
        @
        player_start_clip_unless_playing(p, 1, 1);
        p->state_return = state;
        p->state = PLAYER_UPPER_ONCE;
        return 1;
    }
    return 0;
''','b':'''    DrawData *d = (DrawData *)ACTOR_DATA(&p->actor);

    p->state = state;
    player_start_clip_unless_playing(p, 1, 1);
    if (!actor_is_weapon(d->weapon))
        return 0;
    if (check_pistol && d->weapon_type == WEAPON_FIRST_TYPE)
        return 0;
    @
    player_start_clip_unless_playing(p, 1, 1);
    p->state_return = state;
    p->state = PLAYER_UPPER_ONCE;
    return 1;
'''}.items():
    for m,x in enumerate(('d->upper_request = 2;\n    p->actor.anim->state = UPPER_DRAW;','p->actor.anim->state = UPPER_DRAW;\n    d->upper_request = 2;','do {\n    d->upper_request = 2;\n    p->actor.anim->state = UPPER_DRAW;\n    } while (0);','d->upper_request = 2;\n    DEBUG_STUB();\n    p->actor.anim->state = UPPER_DRAW;')):
        both('player_start_weapon_draw_or_stow',k+str(m),h+H+D+'int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol)\n{\n'+b_.replace('@',x)+'}\n')
# spawn decl
h,b=split('actor_spawn_level_declarations'); i=b.index('int actor_spawn_level_declarations(void)')
for k,b_ in {'a':'''    int spawned = 0;
    ActorDeclaration *declaration = (ActorDeclaration *)decl_table;
    unsigned int i;

    for (i = 0; i < actor_decl_count; i++, declaration++) {
@    }
    return spawned;
''','b':'''    int spawned = 0;
    ActorDeclaration *declaration = (ActorDeclaration *)decl_table;
    unsigned int i;

    for (i = 0; i < actor_decl_count; i++) {
@        declaration++;
    }
    return spawned;
''','c':'''    ActorDeclaration *declaration = (ActorDeclaration *)decl_table;
    int spawned = 0;
    unsigned int i;

    for (i = 0; i < actor_decl_count; declaration++, i++) {
@    }
    return spawned;
''','d':'''    int spawned = 0;
    ActorDeclaration *declaration = (ActorDeclaration *)decl_table;
    unsigned int i;

    for (i = 0; i < actor_decl_count; i++) {
@    }
    return spawned;
'''}.items():
    for m,x in enumerate(('''        if (!(declaration->flags & 1) && !actor_declaration_excluded(5, declaration->exclusion, 0, 1)) {
            Actor *actor = ((Actor *(*)(char *))actor_spawn_from_record)((char *)declaration);

            decl_actors[i] = actor;
            actor->field_2c = i;
            actor->flags |= 0x800;
            spawned++;
        }
''','''        if (!(declaration->flags & 1) && !actor_declaration_excluded(5, declaration->exclusion, 0, 1)) {
            decl_actors[i] = ((Actor *(*)(char *))actor_spawn_from_record)((char *)declaration);
            decl_actors[i]->field_2c = i;
            decl_actors[i]->flags |= 0x800;
            spawned++;
        }
''','''        if (!(declaration->flags & 1) && !actor_declaration_excluded(5, declaration->exclusion, 0, 1)) {
            Actor *actor = ((Actor *(*)(char *))actor_spawn_from_record)((char *)declaration);

            actor->field_2c = i;
            actor->flags |= 0x800;
            decl_actors[i] = actor;
            spawned++;
        }
''','''        Actor *actor;

        if (declaration->flags & 1)
            continue;
        if (actor_declaration_excluded(5, declaration->exclusion, 0, 1))
            continue;
        actor = ((Actor *(*)(char *))actor_spawn_from_record)((char *)declaration);
        decl_actors[i] = actor;
        actor->field_2c = i;
        actor->flags |= 0x800;
        spawned++;
''')):
        if k=='d': x=x.replace('declaration->','decl[i].').replace('(char *)declaration','(char *)&decl[i]')
        bb=b_.replace('@',x)
        if k=='d': bb=bb.replace('*declaration =','*decl =')
        both('actor_spawn_level_declarations',k+str(m),h+b[:i]+'int actor_spawn_level_declarations(void)\n{\n'+bb+'}\n')
# pool_destroy
h,b=split('pool_destroy'); i=b.index('void pool_destroy(')
for k,b_ in {'a':'''    for (i = 0; i < pool_count; i++)
        if (pool_list[i] == pool)
            break;
    for (; i < pool_count; i++)
        pool_list[i] = pool_list[i + 1];
    pool_count--;
''','b':'''    for (i = 0; i < pool_count && pool_list[i] != pool; i++)
        ;
    for (; i < pool_count; i++)
        pool_list[i] = pool_list[i + 1];
    pool_count--;
''','c':'''    for (i = 0; i < pool_count; i++) {
        if (pool_list[i] == pool) {
            for (; i < pool_count; i++)
                pool_list[i] = pool_list[i + 1];
            break;
        }
    }
    pool_count--;
''','d':'''    int n = pool_count;

    for (i = 0; i < n && pool_list[i] != pool; i++)
        ;
    for (; i < n; i++)
        pool_list[i] = pool_list[i + 1];
    pool_count--;
''','e':'''    i = 0;
    while (i < pool_count && pool_list[i] != pool)
        i++;
    while (i < pool_count) {
        pool_list[i] = pool_list[i + 1];
        i++;
    }
    pool_count--;
''','f':'''    int n = pool_count;

    for (i = 0; i < n; i++)
        if (pool_list[i] == pool)
            break;
    for (; i < n; i++)
        pool_list[i] = pool_list[i + 1];
    pool_count = n - 1;
'''}.items():
    both('pool_destroy',k,h+b[:i]+'void pool_destroy(Pool *pool, int flags)\n{\n    int i;\n'+('' if 'int n' in b_ else '\n')+(b_.replace('\n\n','\n\n    pool_free_storage(pool);\n',1).replace('int n = pool_count;\n\n    pool_free_storage(pool);\n','int n;\n\n    pool_free_storage(pool);\n    n = pool_count;\n') if 'int n' in b_ else '    pool_free_storage(pool);\n'+b_)+'    if (flags & 1)\n        mem_free_any(pool);\n}\n')
if __name__=='__main__':
    for n in dict.fromkeys(k[0] for k in V): print('==',n); asweep({k:x for k,x in V.items() if k[0]==n},3)
