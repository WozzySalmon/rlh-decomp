import sys; sys.argv=['x']
from tryv import *
import fs
from concurrent.futures import ThreadPoolExecutor
t=open('w/cw/camera_track.c').read()
i=t.index('static __inline__ void set_position'); j=t.index('}\n',i)+2; k=t.index('/* the part of camera_track shared by')
H=t[:i]; H2=t[j:k]
BODY='''
void camera_track(CameraActor *camera)
{
    Actor *self = &camera->actor;
    CameraWords *w = &camera->words;
    PaddedVec look, point; Actor *subject = camera_follow_target();
        camera_look_point(self, subject, 17, &look.v);
        path_spline_walk(&point.v, w->spline, &w->word41, &w->walk_time);
        SETPOS
        if (w->look_mode == 2)
            camera_apply(camera, 0, SUBJECT_ROWS(self), 0);
        else
            camera_apply(camera, &look.v, 0, 0);
}
'''
def show(sp,call='set_position(self, &point.v);',h=''):
    it,cx=None,None
    d=tempfile.mkdtemp() if 'tempfile' in globals() else None
    src=H+h+'static __inline__ void set_position'+sp+'\n'+H2+BODY.replace('SETPOS',call)
    from rel import ours
    a,F=ours(src,'camera_track'); s=[n for n,z in enumerate(a) if z.startswith('jal')][2]
    return ' ; '.join(a[s+2:s+18])
