# Coverage map (2026-11-08)

Made by `scripts/coverage_map.py`: every usable savestate (none held out) and every playthrough snapshot (`RUN/NAME`, pressing the player's recorded input) replayed for 600 updates through the level update (`level_change` 0x1adc70), in 1259 s. Per function: `coverage-map.tsv`. A function counts as reached when its first instruction ran in a whole update; the words after its last `jr ra` and delay slot are not counted.

## In short

- **1543 of 2701 game functions are reached** (66% of the game code's bytes); 483 of them completely (every instruction, every branch both ways).
- 125702 of 239427 game-code instructions run (53%).
- Reached functions: 125538 of 157533 instructions run (80%), 5008 of 11061 branches both ways (45%).

## By size

| Size | Functions | Reached | Fully covered | Instructions run, of the reached |
|---|---|---|---|---|
| under 256 B | 1758 | 927 | 424 | 90% |
| 256 B to 1 KB | 745 | 468 | 56 | 83% |
| over 1 KB | 198 | 148 | 3 | 74% |

## By part (the port's notes)

Cited: the port's Rust code names the function or its address.

| Part | Functions | Reached | Cited by the port | Cited and reached |
|---|---|---|---|---|
| (not in the notes) | 595 | 496 | 593 | 495 |
| engine | 559 | 202 | 17 | 12 |
| gameplay | 1547 | 845 | 194 | 162 |

## The savestates

A savestate taken with a menu, help box or thought up (the front-end mode 0x41045c = 2) replays nearly nothing: `level_change` skips the world while it is 2, and only the front-end, outside the level update, closes it. A playthrough's replay closes a menu its update opened where the PS2's trace shows it closed (Menus closed: `replay_trace.Input.follow`); a savestate's replay without recorded input ends where a menu opens (Stopped: paused). Each update is followed by the draw pass (SWAP_DRAW=0: not); where the interpreter can't follow one, the case goes on without drawing (Drawing stopped: where, and the game's update count then).

| Savestate | Updates | Functions reached | Only this one reaches | Menu up | Menus closed | Stopped | Drawing stopped |
|---|---|---|---|---|---|---|---|
| c0d01a-26-arrival | 600 | 415 | 0 |  |  |  |  |
| c0d04a-28-door-11-closed | 600 | 488 | 0 |  |  |  |  |
| c0d04a-29-door-11-open | 600 | 498 | 0 |  |  |  |  |
| c0d04a-30-before-elevator-door | 600 | 526 | 0 |  |  |  |  |
| c0d06a-01-arrival-help-box | 600 | 213 | 0 | yes |  |  |  |
| c0d06a-02-arrival-play | 600 | 460 | 0 |  |  |  |  |
| c0d06a-03-after-sam-greeting | 600 | 427 | 0 |  |  |  |  |
| c0d06a-04-range-lesson-thought | 600 | 213 | 0 | yes |  |  |  |
| c0d06a-06-vr-room | 600 | 462 | 0 |  |  |  |  |
| c0d06a-07-vr-field-1-down | 600 | 418 | 0 |  |  |  |  |
| c0d06a-08-vr-past-field-1 | 600 | 415 | 0 |  |  |  |  |
| c0d06a-09-vr-droid-control | 600 | 387 | 0 |  |  |  |  |
| c0d06a-11-vr-ladder-corridor | 600 | 461 | 0 |  |  |  |  |
| c0d06a-12-vr-keypad-door-open | 600 | 426 | 0 |  |  |  |  |
| c0d06a-13-vr-ladder-top | 600 | 410 | 0 |  |  |  |  |
| c0d06a-14-vr-rifle-receipt | 600 | 206 | 0 | yes |  |  |  |
| c0d06a-15-vr-rifle | 600 | 205 | 0 | yes |  |  |  |
| c0d06a-17-vr-first-creature-down | 600 | 205 | 0 | yes |  |  |  |
| c0d06a-18-vr-second-wave-down | 600 | 211 | 0 | yes |  |  |  |
| c0d06a-19-vr-top-floor | 600 | 427 | 0 |  |  |  |  |
| c0d06a-21-vr-session-done | 600 | 443 | 0 |  |  |  |  |
| c0d06a-22-range-after-vr-thought | 600 | 214 | 0 | yes |  |  |  |
| c0d06a-23-after-range-movie | 600 | 428 | 0 |  |  |  |  |
| c0d06a-25-past-the-girl | 600 | 479 | 0 |  |  |  |  |
| c1d01a-27-chapter-1 | 600 | 438 | 0 |  |  |  |  |
| c1d01a-31-after-chase | 600 | 212 | 0 | yes |  |  |  |
| c1d01a-32-door-puzzle | 600 | 218 | 0 | yes |  |  |  |
| c1d01a-33-after-crowbar | 600 | 444 | 0 |  |  |  |  |
| c1d01a-34-after-struggle | 600 | 442 | 0 |  |  |  |  |
| c1d02a-35-robot-lure | 600 | 392 | 0 |  |  |  |  |
| c1d02a-36-after-grav-room | 600 | 446 | 0 |  |  |  |  |
| c2d03a-37-chapter-2 | 600 | 377 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0000302-74 | 299 | 133 | 1 |  |  | step limit |  |
| playthrough-20261106-093447/u0000603-74 | 600 | 137 | 2 |  |  |  |  |
| playthrough-20261106-093447/u0000930-0 | 600 | 438 | 16 |  |  |  |  |
| playthrough-20261106-093447/u0001402-C0D04a | 600 | 459 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0002288-C0D04a | 600 | 400 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0003188-C0D04a | 600 | 400 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0004088-C0D04a | 600 | 400 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0004988-C0D04a | 600 | 632 | 1 |  | 85 |  |  |
| playthrough-20261106-093447/u0005644-C0D04a | 600 | 724 | 0 |  | 7 |  |  |
| playthrough-20261106-093447/u0006157-C0D04a | 600 | 674 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0006898-C0D04a | 600 | 422 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0007798-C0D04a | 600 | 581 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0008568-C0D04a | 600 | 598 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0008970-C0D06a | 600 | 667 | 0 | yes | 5 |  |  |
| playthrough-20261106-093447/u0009769-C0D06a | 600 | 405 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0010436-C0D06a | 600 | 591 | 0 |  | 2 |  |  |
| playthrough-20261106-093447/u0011134-C0D06a | 600 | 858 | 1 |  | 4 |  |  |
| playthrough-20261106-093447/u0011895-C0D06a | 600 | 798 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0012695-C0D06a | 600 | 657 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0013459-C0D06a | 600 | 662 | 2 |  |  |  |  |
| playthrough-20261106-093447/u0014275-C0D06a | 600 | 531 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0015174-C0D06a | 600 | 707 | 0 |  | 9 |  |  |
| playthrough-20261106-093447/u0015785-C0D06a | 600 | 552 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0016010-C0D01a | 600 | 507 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0016317-C0D01a | 600 | 433 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0016318-C1D01a | 600 | 701 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0017069-C1D01a | 600 | 834 | 5 |  | 1 |  |  |
| playthrough-20261106-093447/u0017854-C1D01a | 600 | 862 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0018736-C1D01a | 600 | 855 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0019522-C1D01a | 600 | 432 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0020198-C1D01a | 600 | 725 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0021098-C1D01a | 600 | 663 | 0 |  | 2 |  |  |
| playthrough-20261106-093447/u0021959-C1D01a | 600 | 752 | 0 |  | 164 |  |  |
| playthrough-20261106-093447/u0022397-C1D01a | 600 | 686 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0023282-C1D01a | 600 | 628 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0024166-C1D01a | 600 | 646 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0024485-C1D01a | 600 | 730 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0025385-C1D01a | 600 | 613 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0025529-C1D01a | 600 | 589 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0026429-C1D01a | 600 | 741 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0027328-C1D01a | 600 | 643 | 4 |  |  |  |  |
| playthrough-20261106-093447/u0028228-C1D01a | 600 | 467 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0028736-C1D01a | 143 | 579 | 0 |  | 100 | step limit |  |
| playthrough-20261106-093447/u0028781-C1D01a | 600 | 644 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0029656-C1D01a | 600 | 432 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0030556-C1D01a | 600 | 556 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0031456-C1D01a | 600 | 578 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0031767-C1D02a | 600 | 801 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0032635-C1D02a | 600 | 826 | 0 |  | 352 |  |  |
| playthrough-20261106-093447/u0032997-C1D02a | 600 | 876 | 0 |  | 2 |  |  |
| playthrough-20261106-093447/u0033508-C1D02a | 600 | 734 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0034364-C1D02a | 600 | 674 | 0 |  | 306 |  |  |
| playthrough-20261106-093447/u0034670-C1D02a | 600 | 679 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0035496-C1D02a | 600 | 797 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0036394-C1D02a | 600 | 517 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0037294-C1D02a | 600 | 835 | 0 |  | 2 |  |  |
| playthrough-20261106-093447/u0038120-C1D02a | 600 | 766 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0038984-C1D02a | 600 | 723 | 0 |  | 294 |  |  |
| playthrough-20261106-093447/u0039571-C1D02a | 600 | 705 | 0 |  | 453 |  |  |
| playthrough-20261106-093447/u0040270-C1D02a | 600 | 570 | 2 |  |  |  |  |
| playthrough-20261106-093447/u0041170-C1D02a | 600 | 693 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0042043-C1D02a | 521 | 626 | 1 |  | 1 | step limit |  |
| playthrough-20261106-093447/u0042443-C1D02a | 600 | 799 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0043326-C1D02a | 600 | 886 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0044210-C1D02a | 600 | 745 | 0 |  | 314 |  |  |
| playthrough-20261106-093447/u0044505-C1D02a | 600 | 705 | 0 |  | 589 |  |  |
| playthrough-20261106-093447/u0044517-C1D02a | 149 | 574 | 0 |  | 69 | step limit |  |
| playthrough-20261106-093447/u0045890-C1D02a | 600 | 757 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0046648-C1D02a | 499 | 638 | 0 |  | 356 | step limit |  |
| playthrough-20261106-093447/u0047363-C1D02a | 600 | 768 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0048247-C1D02a | 600 | 773 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0048946-C1D02a | 600 | 756 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0049846-C1D02a | 600 | 483 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0049991-C2D03a | 600 | 572 | 0 |  | 1 |  |  |
| playthrough-20261106-093447/u0050874-C2D03a | 600 | 381 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0051774-C2D03a | 600 | 470 | 0 |  |  |  |  |
| playthrough-20261106-093447/u0052674-C2D03a | 600 | 400 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0066178-C2D03a | 600 | 584 | 0 |  | 2 |  |  |
| playthrough-20261107-044514/u0066436-C2D03a | 600 | 610 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0067164-C2D03a | 600 | 548 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0067343-C2D03a | 600 | 554 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0068003-C2D05a | 600 | 593 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0068903-C2D05a | 600 | 768 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0069802-C2D05a | 600 | 739 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0070647-C2D05a | 600 | 783 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0071490-C2D05a | 600 | 841 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0072350-C2D05a | 600 | 673 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0073130-C2D05a | 600 | 612 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0074029-C2D05a | 600 | 829 | 0 |  | 214 |  |  |
| playthrough-20261107-044514/u0074662-C2D05a | 600 | 850 | 0 |  | 2 |  |  |
| playthrough-20261107-044514/u0075115-C2D05a | 600 | 883 | 0 |  | 2 |  |  |
| playthrough-20261107-044514/u0075954-C2D05a | 600 | 715 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0076684-C2D05a | 600 | 860 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0077553-C2D05a | 600 | 729 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0077817-C2D05a | 600 | 804 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0078716-C2D05a | 307 | 555 | 0 |  | 244 | step limit |  |
| playthrough-20261107-044514/u0079023-C2D05a | 600 | 600 | 0 | yes | 454 |  |  |
| playthrough-20261107-044514/u0079255-C2D05a | 600 | 579 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0080061-C2D05a | 600 | 671 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0080958-C2D05a | 600 | 724 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0081747-C2D05a | 600 | 816 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0082620-C2D05a | 600 | 823 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0083453-C2D05a | 600 | 760 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0084286-C2D05a | 600 | 814 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0085186-C2D05a | 600 | 614 | 2 |  |  |  |  |
| playthrough-20261107-044514/u0086053-C2D05a | 600 | 609 | 0 |  | 587 |  |  |
| playthrough-20261107-044514/u0086308-C2D05a | 600 | 708 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0087183-C2D05a | 600 | 822 | 0 |  | 119 |  |  |
| playthrough-20261107-044514/u0087969-C2D05a | 600 | 812 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0088634-C2D06b | 600 | 682 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0089533-C2D06b | 600 | 581 | 0 |  | 2 |  |  |
| playthrough-20261107-044514/u0089728-C2D06b | 600 | 740 | 0 |  | 81 |  |  |
| playthrough-20261107-044514/u0090251-C2D06b | 600 | 702 | 0 |  | 151 |  |  |
| playthrough-20261107-044514/u0090706-C2D06b | 600 | 597 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0091605-C2D06b | 600 | 750 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0092505-C2D06b | 600 | 777 | 0 |  | 258 |  |  |
| playthrough-20261107-044514/u0092961-C2D06b | 600 | 584 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0093824-C2D06b | 600 | 369 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0093959-C3D02b | 600 | 829 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0094859-C3D02b | 600 | 378 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0095759-C3D02b | 600 | 405 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0096632-C3D02b | 600 | 768 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0097364-C3D02b | 600 | 801 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0098225-C3D02b | 600 | 615 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0099125-C3D02b | 600 | 610 | 0 |  | 2 |  |  |
| playthrough-20261107-044514/u0099937-C3D02b | 600 | 821 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0100080-C3D02b | 600 | 770 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0100980-C3D02b | 600 | 716 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0101796-C3D02b | 600 | 603 | 0 |  | 528 |  |  |
| playthrough-20261107-044514/u0102381-C3D02b | 600 | 586 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0103230-C3D02b | 600 | 539 | 0 |  | 2 |  |  |
| playthrough-20261107-044514/u0103958-C3D02b | 600 | 783 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0104830-C3D02b | 600 | 482 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0105730-C3D02b | 600 | 398 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0106630-C3D02b | 600 | 407 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0107286-C3D02b | 600 | 593 | 0 |  | 567 |  |  |
| playthrough-20261107-044514/u0107838-C3D02b | 600 | 640 | 0 |  | 458 |  |  |
| playthrough-20261107-044514/u0108416-C3D02b | 600 | 788 | 1 |  |  |  |  |
| playthrough-20261107-044514/u0109316-C3D02b | 600 | 609 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0110121-C3D02b | 600 | 706 | 0 |  | 3 |  |  |
| playthrough-20261107-044514/u0110964-C3D02b | 600 | 670 | 0 |  | 2 |  |  |
| playthrough-20261107-044514/u0111038-C3D02b | 600 | 641 | 0 |  | 2 |  |  |
| playthrough-20261107-044514/u0111851-C3D02b | 600 | 771 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0112749-C3D02b | 600 | 772 | 0 |  | 11 |  |  |
| playthrough-20261107-044514/u0113338-C3D02b | 600 | 681 | 0 |  | 598 |  |  |
| playthrough-20261107-044514/u0114090-C3D02b | 600 | 425 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0114359-C2D78a | 600 | 582 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0115258-C2D78a | 600 | 810 | 0 |  | 185 |  |  |
| playthrough-20261107-044514/u0115795-C2D78a | 600 | 797 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0116695-C2D78a | 600 | 749 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0117523-C2D78a | 600 | 796 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0118361-C2D78a | 600 | 580 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0119203-C2D78a | 600 | 564 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0120086-C2D78a | 600 | 815 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0120304-C2D78a | 600 | 772 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0121174-C2D78a | 600 | 664 | 2 |  |  |  |  |
| playthrough-20261107-044514/u0122074-C2D78a | 600 | 804 | 0 |  | 245 |  | step limit (update 122212) |
| playthrough-20261107-044514/u0122545-C2D78a | 600 | 718 | 0 |  |  |  | step limit (update 122554) |
| playthrough-20261107-044514/u0123444-C2D78a | 600 | 569 | 0 |  |  |  | step limit (update 123444) |
| playthrough-20261107-044514/u0124343-C2D78a | 600 | 815 | 1 |  |  |  |  |
| playthrough-20261107-044514/u0125232-C2D78a | 600 | 462 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0126132-C2D78a | 600 | 382 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0127032-C2D78a | 600 | 723 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0127886-C2D78a | 600 | 574 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0128785-C2D78a | 600 | 715 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0129659-C2D78a | 600 | 649 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0130557-C2D78a | 600 | 696 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0130862-C2D78a | 600 | 528 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0131367-C2D78a | 600 | 427 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0131404-C3D05a | 600 | 647 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0131575-C3D05a | 600 | 557 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0131741-C3D05a | 600 | 543 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0132641-C3D05a | 600 | 425 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0133541-C3D05a | 600 | 469 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0134413-C3D05a | 600 | 599 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0135290-C3D05a | 600 | 431 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0136190-C3D05a | 600 | 474 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0136525-C3D10a | 600 | 422 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0137425-C3D10a | 600 | 387 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0138325-C3D10a | 600 | 820 | 0 |  | 132 |  |  |
| playthrough-20261107-044514/u0138910-C3D10a | 600 | 770 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0139455-C3D10a | 600 | 734 | 0 |  | 442 |  |  |
| playthrough-20261107-044514/u0139959-C3D10a | 600 | 760 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0140789-C3D10a | 600 | 609 | 0 |  | 569 |  |  |
| playthrough-20261107-044514/u0141067-C3D10a | 600 | 643 | 0 |  | 260 |  |  |
| playthrough-20261107-044514/u0141409-C3D10a | 600 | 543 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0141468-C3D10a | 600 | 587 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0142368-C3D10a | 600 | 648 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0143268-C3D10a | 600 | 838 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0144168-C3D10a | 600 | 861 | 0 |  | 533 |  |  |
| playthrough-20261107-044514/u0144890-C3D10a | 600 | 669 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0145352-C3D11a | 600 | 601 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0146202-C3D11a | 600 | 428 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0147102-C3D11a | 600 | 392 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0147667-C3D11a | 600 | 585 | 0 |  | 596 |  |  |
| playthrough-20261107-044514/u0148200-C3D11a | 600 | 553 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0149049-C3D11a | 600 | 679 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0149936-C3D11a | 600 | 403 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0150585-C3D19a | 600 | 558 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0151473-C3D19a | 600 | 491 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0152372-C3D19a | 600 | 450 | 0 |  |  |  |  |
| playthrough-20261107-044514/u0153213-C3D19a | 600 | 865 | 0 |  | 593 |  |  |
| playthrough-20261107-044514/u0153831-C3D19a | 600 | 723 | 0 |  | 447 |  |  |
| playthrough-20261107-044514/u0154562-C3D19a | 600 | 763 | 0 |  | 1 |  |  |
| playthrough-20261107-044514/u0155276-C3D19a | 290 | 605 | 0 |  | 50 | step limit |  |
| playthrough-20261107-055957/u0156397-C3D19a | 600 | 690 | 0 |  | 3 |  |  |
| playthrough-20261107-055957/u0157135-C3D19a | 600 | 627 | 0 |  | 102 |  |  |
| playthrough-20261107-055957/u0157635-C3D19a | 600 | 606 | 0 |  | 599 |  |  |
| playthrough-20261107-055957/u0158463-C3D19a | 600 | 808 | 0 |  | 107 |  |  |
| playthrough-20261107-055957/u0158958-C3D19a | 600 | 858 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0159832-C3D19a | 600 | 783 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0160732-C3D19a | 600 | 818 | 0 |  | 118 |  |  |
| playthrough-20261107-055957/u0161477-C3D19a | 600 | 749 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0162327-C3D19a | 600 | 829 | 1 |  | 114 |  |  |
| playthrough-20261107-055957/u0162840-C3D19a | 600 | 733 | 3 |  |  |  |  |
| playthrough-20261107-055957/u0163700-C3D19a | 600 | 757 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0164599-C3D19a | 600 | 679 | 0 |  | 399 |  |  |
| playthrough-20261107-055957/u0165107-C3D19a | 600 | 905 | 1 |  | 304 |  |  |
| playthrough-20261107-055957/u0165415-C3D19a | 600 | 792 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0166314-C3D19a | 600 | 890 | 1 |  | 398 |  |  |
| playthrough-20261107-055957/u0167089-C3D19a | 600 | 796 | 0 |  | 136 |  |  |
| playthrough-20261107-055957/u0167500-C3D19a | 600 | 787 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0168167-C3D19a | 600 | 819 | 0 |  | 229 |  |  |
| playthrough-20261107-055957/u0168874-C3D19a | 600 | 855 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0169223-C3D19a | 600 | 755 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0170123-C3D19a | 600 | 818 | 0 |  | 306 |  |  |
| playthrough-20261107-055957/u0170882-C3D19a | 600 | 603 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0171306-C5D03c | 600 | 427 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0172139-C5D03c | 600 | 494 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0173039-C5D03c | 600 | 805 | 0 |  | 174 |  |  |
| playthrough-20261107-055957/u0173687-C5D03c | 600 | 729 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0174561-C5D03c | 600 | 726 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0175461-C5D03c | 600 | 797 | 0 |  | 514 |  |  |
| playthrough-20261107-055957/u0176297-C5D03c | 600 | 796 | 0 |  | 370 |  |  |
| playthrough-20261107-055957/u0177088-C5D03c | 600 | 835 | 0 |  | 11 |  |  |
| playthrough-20261107-055957/u0177841-C5D03c | 600 | 762 | 0 |  | 269 |  |  |
| playthrough-20261107-055957/u0178598-C5D03c | 600 | 716 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0179139-C5D03c | 600 | 570 | 0 |  | 523 |  |  |
| playthrough-20261107-055957/u0179647-C5D03c | 600 | 538 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0180181-C4D12_P | 600 | 413 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0180645-C4D12_P | 600 | 451 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0181545-C4D12_P | 600 | 827 | 0 |  | 51 |  |  |
| playthrough-20261107-055957/u0182268-C4D12_P | 600 | 607 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0183168-C4D12_P | 600 | 587 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0184039-C4D12_P | 600 | 792 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0184939-C4D12_P | 600 | 674 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0185812-C4D12_P | 600 | 716 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0186421-C4D12_P | 600 | 65 | 0 |  |  |  | step limit (update 186421) |
| playthrough-20261107-055957/u0187273-C4D12_P | 600 | 840 | 0 |  | 230 |  |  |
| playthrough-20261107-055957/u0187659-C4D12_P | 600 | 751 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0187880-C5D02b | 600 | 895 | 0 |  | 456 |  |  |
| playthrough-20261107-055957/u0187887-C5D02b | 600 | 888 | 0 |  | 456 |  |  |
| playthrough-20261107-055957/u0188672-C5D02b | 600 | 720 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0189406-C5D02b | 600 | 524 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0190289-C5D02b | 600 | 775 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0191139-C5D02b | 600 | 780 | 0 |  | 174 |  |  |
| playthrough-20261107-055957/u0191898-C5D02b | 600 | 754 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0192723-C5D02b | 600 | 756 | 0 |  | 376 |  |  |
| playthrough-20261107-055957/u0193377-C5D02b | 600 | 541 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0194262-C5D02b | 128 | 756 | 0 |  | 58 | step limit |  |
| playthrough-20261107-055957/u0194839-C5D02b | 600 | 755 | 0 |  |  |  | step limit (update 194854) |
| playthrough-20261107-055957/u0195677-C5D02b | 600 | 717 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0196496-C5D02b | 600 | 795 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0197304-C5D02b | 600 | 878 | 0 |  | 285 |  |  |
| playthrough-20261107-055957/u0198154-C5D02b | 600 | 790 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0199004-C5D02b | 600 | 798 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0199795-C5D02b | 600 | 445 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0199796-C5D04b | 600 | 491 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0200660-C5D04b | 600 | 405 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0201560-C5D04b | 600 | 426 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0202459-C5D04b | 600 | 392 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0203359-C5D04b | 600 | 392 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0204054-C5D04b | 600 | 609 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0204915-C5D04b | 600 | 417 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0205815-C5D04b | 600 | 618 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0206715-C5D04b | 600 | 405 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0207614-C5D04b | 600 | 386 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0208514-C5D04b | 600 | 408 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0209342-C5D04b | 600 | 503 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0209343-C5D04b | 600 | 827 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0210243-C5D04b | 600 | 780 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0211086-C5D04b | 600 | 672 | 0 |  | 285 |  |  |
| playthrough-20261107-055957/u0211482-C6D03d | 600 | 546 | 1 |  |  |  |  |
| playthrough-20261107-055957/u0212381-C6D03d | 600 | 558 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0213281-C6D03d | 600 | 457 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0213927-C6D03d | 600 | 638 | 0 |  | 583 |  |  |
| playthrough-20261107-055957/u0214735-C6D03d | 600 | 559 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0215606-C6D03d | 600 | 626 | 0 |  | 600 |  |  |
| playthrough-20261107-055957/u0216367-C6D03d | 600 | 813 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0216462-C6D03d | 600 | 802 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0217012-C6D03d | 600 | 663 | 0 |  | 445 |  |  |
| playthrough-20261107-055957/u0217706-C6D03d | 600 | 869 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0218589-C6D03d | 600 | 759 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0219423-C6D03d | 600 | 751 | 1 |  | 1 |  |  |
| playthrough-20261107-055957/u0219598-C6D03d | 600 | 745 | 0 |  | 49 |  | step limit (update 219626) |
| playthrough-20261107-055957/u0220112-C6D03d | 600 | 701 | 0 |  | 560 |  |  |
| playthrough-20261107-055957/u0220628-C6D03d | 600 | 595 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0221437-C6D03d | 600 | 807 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0222337-C6D03d | 600 | 837 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0223112-C6D03d | 600 | 864 | 4 |  |  |  |  |
| playthrough-20261107-055957/u0224012-C6D03d | 600 | 774 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0224829-C6D03d | 600 | 857 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0225143-C6D03d | 600 | 828 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0226019-C6D03d | 600 | 822 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0226867-C6D03d | 600 | 847 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0227750-C6D03d | 600 | 829 | 0 |  | 291 |  |  |
| playthrough-20261107-055957/u0228392-C6D03d | 600 | 868 | 0 |  | 16 |  | step limit (update 228593) |
| playthrough-20261107-055957/u0229172-C6D03d | 600 | 828 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0230072-C6D03d | 600 | 889 | 0 |  | 544 |  |  |
| playthrough-20261107-055957/u0230715-C6D03d | 600 | 725 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0231615-C6D03d | 600 | 684 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0232515-C6D03d | 600 | 516 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0233415-C6D03d | 600 | 521 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0233878-C6D03d | 600 | 648 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0234168-C6D05_V | 600 | 766 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0234813-C6D05_V | 600 | 785 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0235711-C6D05_V | 600 | 860 | 0 |  | 434 |  |  |
| playthrough-20261107-055957/u0236195-C6D05_V | 600 | 783 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0237095-C6D05_V | 600 | 722 | 1 |  | 1 |  |  |
| playthrough-20261107-055957/u0237978-C6D05_V | 600 | 782 | 0 |  | 459 |  |  |
| playthrough-20261107-055957/u0238632-C6D05_V | 600 | 802 | 0 |  | 2 |  |  |
| playthrough-20261107-055957/u0239439-C6D05_V | 600 | 625 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0240309-C6D05_V | 600 | 723 | 0 |  | 477 |  |  |
| playthrough-20261107-055957/u0241068-C6D05_V | 131 | 607 | 0 |  | 38 | step limit |  |
| playthrough-20261107-055957/u0241698-C6D05_V | 600 | 754 | 11 |  | 1 |  |  |
| playthrough-20261107-055957/u0242538-C6D05_V | 600 | 617 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0243420-C6D05_V | 600 | 671 | 0 |  | 8 |  |  |
| playthrough-20261107-055957/u0244224-C6D05_V | 600 | 612 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0245123-C6D05_V | 600 | 861 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0245780-C6D05_V | 600 | 727 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0246679-C6D05_V | 600 | 686 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0247579-C6D05_V | 600 | 466 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0248479-C6D05_V | 600 | 482 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0249223-C6D05_V | 600 | 663 | 0 |  | 558 |  |  |
| playthrough-20261107-055957/u0249267-C6D05_V | 600 | 601 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0250126-C6D05_V | 600 | 617 | 1 |  | 594 |  |  |
| playthrough-20261107-055957/u0250730-C6D05_V | 600 | 653 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0251630-C6D05_V | 600 | 848 | 4 |  | 168 |  |  |
| playthrough-20261107-055957/u0252417-C6D05_V | 600 | 561 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0253246-C6D05_V | 600 | 683 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0254146-C6D05_V | 600 | 805 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0255046-C6D05_V | 600 | 439 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0255677-C6D05_V | 600 | 898 | 0 |  | 351 |  |  |
| playthrough-20261107-055957/u0255996-C6D05_V | 600 | 809 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0256895-C6D05_V | 600 | 594 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0257428-C6D05_V | 600 | 651 | 0 |  | 1 |  |  |
| playthrough-20261107-055957/u0258271-C6D05_V | 600 | 741 | 0 |  |  |  | step limit (update 258369) |
| playthrough-20261107-055957/u0259171-C6D05_V | 600 | 856 | 0 |  | 182 |  |  |
| playthrough-20261107-055957/u0259883-C6D05_V | 600 | 825 | 0 |  | 526 |  | step limit (update 259893) |
| playthrough-20261107-055957/u0260648-C6D05_V | 600 | 841 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0261422-C6D05_V | 600 | 805 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0262322-C6D05_V | 600 | 792 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0262514-C6D05_V | 600 | 578 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0262517-C6D14b | 600 | 554 | 1 |  |  |  |  |
| playthrough-20261107-055957/u0263417-C6D14b | 600 | 453 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0264317-C6D14b | 600 | 398 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0265217-C6D14b | 600 | 414 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0266117-C6D14b | 600 | 421 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0267017-C6D14b | 600 | 454 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0267917-C6D14b | 600 | 414 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0268817-C6D14b | 600 | 375 | 0 |  |  |  |  |
| playthrough-20261107-055957/u0269717-C6D14b | 495 | 617 | 0 |  |  | address 0x11c8f8e0 outside RAM |  |
| playthrough-20261107-055957/u0270127-C7D05d | 600 | 564 | 0 |  |  |  |  |

## Reached, with the most left unrun

| Function | Bytes | Run | Branches both ways | Savestates |
|---|---|---|---|---|
| `camera_track` 0x111908 | 13940 | 1742/3485 | 69/228 | 383 |
| `script_run_actions` 0x1c8ab8 | 9276 | 1564/2319 | 56/173 | 347 |
| `creature_message` 0x1215d8 | 6300 | 928/1575 | 41/141 | 378 |
| `creature_on_hit` 0x11f6a8 | 7152 | 1168/1788 | 92/172 | 142 |
| `weapon_message` 0x1492e0 | 4728 | 632/1182 | 24/70 | 350 |
| `mem_report_usage` 0x1bbf98 | 2132 | 29/533 | 0/30 | 393 |
| `bsp_build_from_geometry` 0x188448 | 2004 | 35/501 | 0/6 | 377 |
| `creature_update` 0x123938 | 5700 | 999/1425 | 99/197 | 378 |
| `cnd_combine` 0x1c77c0 | 2036 | 100/509 | 11/168 | 81 |
| `card_list_save_dirs` 0x1af178 | 1672 | 31/418 | 0/18 | 16 |
| `npc_message` 0x132c78 | 5260 | 962/1315 | 42/145 | 359 |
| `explosion_update` 0x1d5f90 | 2268 | 215/567 | 8/21 | 30 |
| `ammo_message` 0x14eb30 | 2328 | 235/582 | 14/62 | 80 |
| `lightning_update` 0x1d3820 | 2760 | 364/690 | 12/32 | 100 |
| `weapon_shot_trail` 0x146230 | 1656 | 94/414 | 2/14 | 133 |
| `creature_sight` 0x118228 | 4324 | 766/1081 | 63/125 | 142 |
| `platform_update` 0x1ce150 | 2084 | 214/521 | 7/31 | 141 |
| `player_state_machine` 0x139e10 | 4656 | 858/1164 | 57/112 | 383 |
| `boss5c_update` 0x10fa50 | 1308 | 24/327 | 0/16 | 8 |
| `player_message` 0x13f878 | 3896 | 701/974 | 43/95 | 383 |
| `npc_state_oneshot` 0x135d8c | 1428 | 87/357 | 7/37 | 76 |
| `ammo_detonate` 0x14aa88 | 2752 | 426/688 | 11/31 | 57 |
| `actor_spawn_gib_burst` 0x18d850 | 1780 | 209/445 | 1/16 | 1 |
| `ammo_move_straight` 0x14d068 | 1776 | 210/444 | 5/21 | 47 |
| `creature_death_blast` 0x11f028 | 1660 | 188/415 | 4/19 | 12 |

## Cited by the port, never reached (the largest 40)

What the level-update replays can't test: called from outside the level update (the main loop, the camera, rendering, menus, loading), or by play the savestates don't hold (shooting, a fight, a door).

| Function | Bytes | Part | Note (the port's, mostly inferred) |
|---|---|---|---|
| `strings_table_init` 0x1d95b0 | 20056 | engine | Static constructor (5014 instructions, no calls) that fills the string pointer tables, the goal tables at 0x3b |
| `model_group_load` 0x1bec18 | 7640 |  |  |
| `creature_type_records_init` 0x125140 | 3580 |  |  |
| `water_grid_create` 0x1e32d0 | 3352 |  |  |
| `weapon_grip_table_init` 0x140850 | 2440 | gameplay | Static constructor that fills the weapon grip fallback table (0x2b85d0, 0x20 bytes per type 0x11f-0x131: angle |
| `level_world_load` 0x1eaa10 | 2292 |  |  |
| `player_fire_shot` 0x13c6b0 | 2252 |  |  |
| `level_data_load` 0x1ea250 | 1980 |  |  |
| `screen06_draw` 0x16dbb8 | 1900 |  |  |
| `water_init` 0x1e5260 | 1400 |  |  |
| `model_create_mesh_clump` 0x1c2000 | 1392 | gameplay | Builds a new clump with one geometry and material for runtime meshes (water sheets, door panels, iris doors),  |
| `sound_load_bank` 0x15f6e8 | 1060 |  |  |
| `ingame_menu_text_init` 0x16b700 | 1056 |  |  |
| `screen04_draw` 0x16cde8 | 984 |  |  |
| `mpps_load` 0x17ce20 | 952 |  |  |
| `sound_init` 0x15ead0 | 936 | gameplay | Initialises the sound system from a settings record: copies its limits, starts the IOP RPC, sends the setup co |
| `model_group_measure` 0x1be888 | 908 |  |  |
| `screen62_input` 0x173ea8 | 888 |  |  |
| `audio_sliders_draw` 0x16caa8 | 832 |  |  |
| `screen41_draw` 0x174f18 | 788 |  |  |
| `screen07_draw` 0x16e798 | 780 |  |  |
| `automap_build_rooms` 0x1660e8 | 772 |  |  |
| `screen39_draw` 0x174558 | 660 |  |  |
| `weapon_lob_for_creature` 0x14b888 | 656 | gameplay | Creates a lobbed projectile actor (type 0x7c) thrown by a creature, with a random spin and speed scaled from i |
| `screen40_input` 0x174c98 | 640 |  |  |
| `level_load` 0x1b69b8 | 640 |  |  |
| `screen40_draw` 0x174a20 | 632 |  |  |
| `platform_setup` 0x1cd7e0 | 612 |  |  |
| `trigger_init` 0x19df10 | 596 |  |  |
| `ingame_menu_models_init` 0x16b4b0 | 592 |  |  |
| `merge_items` 0x129c50 | 588 |  |  |
| `ingame_menu_goals_tab_draw` 0x16b0e8 | 588 | gameplay | Draws the goals page: fades its first two models to 0x40 and the third in full, places the frame and arrow mod |
| `video_slider_draw` 0x16c468 | 580 |  |  |
| `particle_pipeline_create` 0x152cf8 | 568 | engine | Builds a custom RenderWare PS2 pipeline from the PS2user1 to PS2user4 .csl microcode files and stores its hand |
| `door_spawn_update` 0x101550 | 564 |  |  |
| `card_save_entry_label` 0x1aed40 | 564 | engine | The save list's row text (vtable 0x3fa350 slot 0xc): the entry's name, then its date in the console's date ord |
| `screen39_input` 0x1747f0 | 556 |  |  |
| `screen58_input` 0x175538 | 552 |  |  |
| `controls_rows_draw` 0x16e590 | 520 |  |  |
| `movie_play` 0x158b00 | 516 |  |  |
