from sp3 import *
i=C_.index('static __inline__ Quad quad_of'); j=C_.index('/* The first three of a quad, copied')
D_=C_[:i]+'''/* Builds a quad in one of its own and copies it. */
#define SET_QUAD(o, a, b, c, d) \\
    do { \\
        Quad q; \\
        q.x = (a); \\
        q.y = (b); \\
        q.z = (c); \\
        q.w = (d); \\
        (o) = q; \\
    } while (0)

'''+C_[j:]
D_=re.sub(r'Quad (\w+) = quad_of\((.*?)\);',r'Quad \1;\nSET_QUAD(\1, \2);',D_)
D_=rep(D_,('        if (CURVE(v) == 1)\n            knee = range * 0.2f;\n        else\n            knee = range / 10.0f;\n','        if (CURVE(v) != 1)\n            knee = range / 10.0f;\n        else\n            knee = range * 0.2f;\n'),
('                RwMatrix inverse;\n                RwMatrix frame;\n                RwV3d point __attribute__((aligned(16)));\n                ListenerQuads ears;\n                float angle;\n','                float angle;\n                float turn;\n'),
('            float left;\n            float right;\n\n            if (sound_system.output_mode == 1) {','            float left;\n            float right;\n            RwMatrix inverse;\n            RwMatrix frame;\n            RwV3d point __attribute__((aligned(16)));\n            ListenerQuads ears;\n\n            if (sound_system.output_mode == 1) {'),
('                angle = atan2f(point.z, point.x);\n                if (angle > 0.0f)\n                    angle = 57.295776f * (6.2831855f - angle);\n                else\n                    angle = -angle * 57.295776f;\n','                turn = atan2f(point.z, point.x);\n                if (turn > 0.0f)\n                    angle = 57.295776f * (6.2831855f - turn);\n                else\n                    angle = -turn * 57.295776f;\n'),
('''                        if (v->surround_angle >= 270.0f && angle <= 90.0f)
                            v->surround_side = 0;
                        else if (v->surround_angle <= 90.0f && angle >= 270.0f)
                            v->surround_side = 0;
''','''                        if ((v->surround_angle >= 270.0f && angle <= 90.0f) || (v->surround_angle <= 90.0f && angle >= 270.0f))
                            v->surround_side = 0;
'''),
('                right = sqrtf((side.x + 1.0f) * 0.5f);\n                left = sqrtf((1.0f - side.x) * 0.5f);\n','                right = sqrtf((*(volatile float *)&side.x + 1.0f) * 0.5f);\n                left = sqrtf((1.0f - *(volatile float *)&side.x) * 0.5f);\n'),
('                v->pan_target[2] = PAN(full * (spread + 0.5f), full);\n                v->pan_target[3] = PAN(full * (spread + 0.5f), full);\n','                float behind = full * (spread + 0.5f);\n\n                v->pan_target[2] = PAN(behind, full);\n                v->pan_target[3] = PAN(behind, full);\n'))
D_=indent(D_,'void sound_positional_falloff(')
if __name__=='__main__': put(N,D_,'d')
