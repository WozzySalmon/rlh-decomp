All paths below are relative to the repository root.

## broken_door_make_panel

    build/astra/b/result/broken_door_make_panel.c: broken_door_make_panel: MATCH (702 words, 30 addresses right)

Retains BUILT_AS_CXX from start/. No header changes, asm, volatile, register pin or empty statement. I used a nonempty single-pass do block around the far-plane assignment and the UV bounds scan. Its presence as a macro in the original is inferred. The boundary affects scheduling and the block can be removed without changing the source semantics.

Verified in build/astra/b/res/a.cc.sched and .sched2 block 42, the final U multiply issues at cycle 26 and the load at 29 in BOTH passes. The original premise that .sched had to put the load first was too strong. Separating the subtraction and division into two assignments to step_u1 makes pseudo 394 the result of both operations, with 6 references and 2 sets in .lreg. In g2/ with the boundary alone the subtraction instead writes a local temporary (469), which takes f1, changing many other registers. Separating the assignments restores f2. Moving i = 0 before the block keeps it available for issue beside the first index load. The alternate build in x/ uses a literal empty loop for comparison only.

## creature_chase_check

    build/astra/b/start/creature_chase_check.c: creature_chase_check: NO MATCH (41 word(s) differ, ours 359 words, original 360, first at +0x60)
    build/astra/b/diagnostic/creature_chase_check.c: creature_chase_check: MATCH (360 words, 26 addresses right)

The start file remains the closest plain C, two aligned differences. The diagnostic is forced and unsuitable for landing. It uses two empty asm inputs and no register pins. I used one variable for the signed flags test and the masked reach, and another for the route bit and route call result. Reading the respective variable at each shared failure block left v0 live there (u/a.i.jump2 insns 983 and 1057). Removing both reads gives the original two differences (use0.c). Reading only flags fixes +0x510 (use3.c), reading only the route result fixes +0x568 (use1.c). This verifies that liveness alone is sufficient without a label after bgez. The original source of these effects remains open. Explicitly storing the known zero of the failed route result instead of literal zero did not keep it live, and widening the flags then narrowing them again can leave the desired nop but also two shifts.
