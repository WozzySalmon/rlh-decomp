# Coverage map (2026-11-07)

Made by `scripts/coverage_map.py`: every usable savestate (none held out) and every playthrough snapshot (`RUN/NAME`, pressing the player's recorded input) replayed for 600 updates through the level update (`level_change` 0x1adc70), in 326 s. Per function: `coverage-map.tsv`. A function counts as reached when its first instruction ran in a whole update; the words after its last `jr ra` and delay slot are not counted.

## In short

- **1269 of 2701 game functions are reached** (53% of the game code's bytes); 396 of them completely (every instruction, every branch both ways).
- 98929 of 239427 game-code instructions run (41%).
- Reached functions: 98773 of 127936 instructions run (77%), 4122 of 9598 branches both ways (43%).

## By size

| Size | Functions | Reached | Fully covered | Instructions run, of the reached |
|---|---|---|---|---|
| under 256 B | 1758 | 782 | 356 | 90% |
| 256 B to 1 KB | 745 | 369 | 39 | 81% |
| over 1 KB | 198 | 118 | 1 | 70% |

## By part (the port's notes)

Cited: the port's Rust code names the function or its address.

| Part | Functions | Reached | Cited by the port | Cited and reached |
|---|---|---|---|---|
| (not in the notes) | 595 | 429 | 593 | 428 |
| engine | 559 | 96 | 17 | 5 |
| gameplay | 1547 | 744 | 194 | 144 |

## The savestates

A savestate taken with a menu, help box or thought up (the front-end mode 0x41045c = 2) replays nearly nothing: `level_change` skips the world while it is 2, and only the front-end, outside the level update, closes it. A playthrough's replay closes a menu its update opened where the PS2's trace shows it closed (Menus closed: `replay_trace.Input.follow`); a savestate's replay without recorded input ends where a menu opens (Stopped: paused).

| Savestate | Updates | Functions reached | Only this one reaches | Menu up | Menus closed | Stopped |
|---|---|---|---|---|---|---|
| c0d01a-26-arrival | 600 | 274 | 0 |  |  |  |
| c0d04a-28-door-11-closed | 600 | 347 | 0 |  |  |  |
| c0d04a-29-door-11-open | 600 | 362 | 0 |  |  |  |
| c0d04a-30-before-elevator-door | 600 | 384 | 0 |  |  |  |
| c0d06a-01-arrival-help-box | 600 | 50 | 0 | yes |  |  |
| c0d06a-02-arrival-play | 600 | 331 | 0 |  |  |  |
| c0d06a-03-after-sam-greeting | 600 | 298 | 0 |  |  |  |
| c0d06a-04-range-lesson-thought | 600 | 50 | 0 | yes |  |  |
| c0d06a-06-vr-room | 600 | 333 | 0 |  |  |  |
| c0d06a-07-vr-field-1-down | 600 | 287 | 0 |  |  |  |
| c0d06a-08-vr-past-field-1 | 600 | 284 | 0 |  |  |  |
| c0d06a-09-vr-droid-control | 600 | 284 | 0 |  |  |  |
| c0d06a-11-vr-ladder-corridor | 600 | 331 | 0 |  |  |  |
| c0d06a-12-vr-keypad-door-open | 600 | 295 | 0 |  |  |  |
| c0d06a-13-vr-ladder-top | 600 | 279 | 0 |  |  |  |
| c0d06a-14-vr-rifle-receipt | 600 | 42 | 0 | yes |  |  |
| c0d06a-15-vr-rifle | 600 | 42 | 0 | yes |  |  |
| c0d06a-17-vr-first-creature-down | 600 | 42 | 0 | yes |  |  |
| c0d06a-18-vr-second-wave-down | 600 | 42 | 0 | yes |  |  |
| c0d06a-19-vr-top-floor | 600 | 296 | 0 |  |  |  |
| c0d06a-21-vr-session-done | 600 | 312 | 0 |  |  |  |
| c0d06a-22-range-after-vr-thought | 600 | 51 | 0 | yes |  |  |
| c0d06a-23-after-range-movie | 600 | 298 | 0 |  |  |  |
| c0d06a-25-past-the-girl | 600 | 350 | 0 |  |  |  |
| c1d01a-27-chapter-1 | 600 | 296 | 0 |  |  |  |
| c1d01a-31-after-chase | 600 | 46 | 0 | yes |  |  |
| c1d01a-32-door-puzzle | 600 | 46 | 0 | yes |  |  |
| c1d01a-33-after-crowbar | 600 | 308 | 0 |  |  |  |
| c1d01a-34-after-struggle | 600 | 301 | 0 |  |  |  |
| c1d02a-35-robot-lure | 600 | 276 | 0 |  |  |  |
| c1d02a-36-after-grav-room | 600 | 303 | 0 |  |  |  |
| c2d03a-37-chapter-2 | 600 | 250 | 0 |  |  |  |
| playthrough-20261106-093447/u0000302-74 | 299 | 68 | 0 |  |  | address 0x10000500 outside RAM |
| playthrough-20261106-093447/u0000603-74 | 600 | 74 | 2 |  |  |  |
| playthrough-20261106-093447/u0000930-0 | 600 | 283 | 14 |  |  |  |
| playthrough-20261106-093447/u0001402-C0D04a | 600 | 290 | 0 |  |  |  |
| playthrough-20261106-093447/u0002288-C0D04a | 600 | 261 | 0 |  |  |  |
| playthrough-20261106-093447/u0003188-C0D04a | 600 | 261 | 0 |  |  |  |
| playthrough-20261106-093447/u0004088-C0D04a | 600 | 261 | 0 |  |  |  |
| playthrough-20261106-093447/u0004988-C0D04a | 600 | 400 | 1 |  | 83 |  |
| playthrough-20261106-093447/u0005644-C0D04a | 600 | 381 | 0 |  | 2 |  |
| playthrough-20261106-093447/u0006157-C0D04a | 600 | 525 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0006898-C0D04a | 600 | 279 | 0 |  |  |  |
| playthrough-20261106-093447/u0007798-C0D04a | 600 | 576 | 0 |  | 4 |  |
| playthrough-20261106-093447/u0008568-C0D04a | 600 | 464 | 0 |  |  |  |
| playthrough-20261106-093447/u0008970-C0D06a | 600 | 424 | 0 | yes | 1 |  |
| playthrough-20261106-093447/u0009769-C0D06a | 600 | 276 | 0 |  |  |  |
| playthrough-20261106-093447/u0010436-C0D06a | 600 | 445 | 0 |  | 2 |  |
| playthrough-20261106-093447/u0011134-C0D06a | 600 | 440 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0011895-C0D06a | 600 | 629 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0012695-C0D06a | 600 | 52 | 0 |  |  |  |
| playthrough-20261106-093447/u0013459-C0D06a | 600 | 509 | 2 |  |  |  |
| playthrough-20261106-093447/u0014275-C0D06a | 600 | 345 | 0 |  |  |  |
| playthrough-20261106-093447/u0015174-C0D06a | 600 | 448 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0015785-C0D06a | 600 | 423 | 0 |  |  |  |
| playthrough-20261106-093447/u0016010-C0D01a | 600 | 341 | 0 |  |  |  |
| playthrough-20261106-093447/u0016317-C0D01a | 600 | 58 | 0 |  |  |  |
| playthrough-20261106-093447/u0016318-C1D01a | 600 | 399 | 0 |  |  |  |
| playthrough-20261106-093447/u0017069-C1D01a | 493 | 439 | 10 |  |  | step limit |
| playthrough-20261106-093447/u0017854-C1D01a | 600 | 672 | 0 |  |  |  |
| playthrough-20261106-093447/u0018736-C1D01a | 600 | 396 | 0 |  |  |  |
| playthrough-20261106-093447/u0019522-C1D01a | 600 | 291 | 0 |  |  |  |
| playthrough-20261106-093447/u0020198-C1D01a | 600 | 588 | 0 |  |  |  |
| playthrough-20261106-093447/u0021098-C1D01a | 600 | 510 | 0 |  | 2 |  |
| playthrough-20261106-093447/u0021959-C1D01a | 600 | 572 | 0 |  | 164 |  |
| playthrough-20261106-093447/u0022397-C1D01a | 600 | 523 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0023282-C1D01a | 600 | 469 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0024166-C1D01a | 600 | 502 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0024485-C1D01a | 600 | 584 | 0 |  |  |  |
| playthrough-20261106-093447/u0025385-C1D01a | 600 | 448 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0025529-C1D01a | 594 | 431 | 0 |  |  | step limit |
| playthrough-20261106-093447/u0026429-C1D01a | 600 | 561 | 0 |  |  |  |
| playthrough-20261106-093447/u0027328-C1D01a | 600 | 419 | 4 |  |  |  |
| playthrough-20261106-093447/u0028228-C1D01a | 600 | 327 | 0 |  |  |  |
| playthrough-20261106-093447/u0028736-C1D01a | 143 | 413 | 0 |  | 100 | step limit |
| playthrough-20261106-093447/u0028781-C1D01a | 600 | 485 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0029656-C1D01a | 600 | 292 | 0 |  |  |  |
| playthrough-20261106-093447/u0030556-C1D01a | 600 | 415 | 0 |  |  |  |
| playthrough-20261106-093447/u0031456-C1D01a | 600 | 376 | 0 |  |  |  |
| playthrough-20261106-093447/u0031767-C1D02a | 600 | 636 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0032635-C1D02a | 600 | 673 | 0 |  | 352 |  |
| playthrough-20261106-093447/u0032997-C1D02a | 600 | 712 | 0 |  | 2 |  |
| playthrough-20261106-093447/u0033508-C1D02a | 600 | 550 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0034364-C1D02a | 600 | 515 | 0 |  | 306 |  |
| playthrough-20261106-093447/u0034670-C1D02a | 600 | 527 | 0 |  |  |  |
| playthrough-20261106-093447/u0035496-C1D02a | 600 | 572 | 0 |  |  |  |
| playthrough-20261106-093447/u0036394-C1D02a | 600 | 386 | 0 |  |  |  |
| playthrough-20261106-093447/u0037294-C1D02a | 600 | 569 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0038120-C1D02a | 600 | 618 | 1 |  |  |  |
| playthrough-20261106-093447/u0038984-C1D02a | 600 | 551 | 0 |  | 294 |  |
| playthrough-20261106-093447/u0039571-C1D02a | 600 | 548 | 0 |  | 453 |  |
| playthrough-20261106-093447/u0040270-C1D02a | 600 | 439 | 2 |  |  |  |
| playthrough-20261106-093447/u0041170-C1D02a | 600 | 545 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0042043-C1D02a | 600 | 400 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0042443-C1D02a | 600 | 578 | 0 |  |  |  |
| playthrough-20261106-093447/u0043326-C1D02a | 600 | 647 | 1 |  | 1 |  |
| playthrough-20261106-093447/u0044210-C1D02a | 600 | 572 | 0 |  | 314 |  |
| playthrough-20261106-093447/u0044505-C1D02a | 600 | 542 | 0 |  | 589 |  |
| playthrough-20261106-093447/u0044517-C1D02a | 149 | 413 | 0 |  | 69 | step limit |
| playthrough-20261106-093447/u0045890-C1D02a | 600 | 560 | 0 |  |  |  |
| playthrough-20261106-093447/u0046648-C1D02a | 499 | 478 | 0 |  | 356 | step limit |
| playthrough-20261106-093447/u0047363-C1D02a | 600 | 595 | 0 |  |  |  |
| playthrough-20261106-093447/u0048247-C1D02a | 600 | 619 | 0 |  |  |  |
| playthrough-20261106-093447/u0048946-C1D02a | 600 | 598 | 0 |  |  |  |
| playthrough-20261106-093447/u0049846-C1D02a | 600 | 296 | 0 |  |  |  |
| playthrough-20261106-093447/u0049991-C2D03a | 600 | 351 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0050874-C2D03a | 600 | 252 | 0 |  |  |  |
| playthrough-20261106-093447/u0051774-C2D03a | 600 | 342 | 0 |  |  |  |
| playthrough-20261106-093447/u0052674-C2D03a | 600 | 271 | 0 |  |  |  |
| playthrough-20261107-044514/u0066178-C2D03a | 600 | 48 | 0 |  |  |  |
| playthrough-20261107-044514/u0066436-C2D03a | 600 | 479 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0067164-C2D03a | 600 | 421 | 0 |  |  |  |
| playthrough-20261107-044514/u0067343-C2D03a | 600 | 422 | 0 |  |  |  |
| playthrough-20261107-044514/u0068003-C2D05a | 600 | 449 | 0 |  |  |  |
| playthrough-20261107-044514/u0068903-C2D05a | 600 | 619 | 0 |  |  |  |
| playthrough-20261107-044514/u0069802-C2D05a | 600 | 587 | 0 |  |  |  |
| playthrough-20261107-044514/u0070647-C2D05a | 600 | 582 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0071490-C2D05a | 600 | 642 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0072350-C2D05a | 600 | 520 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0073130-C2D05a | 600 | 436 | 0 |  |  |  |
| playthrough-20261107-044514/u0074029-C2D05a | 600 | 581 | 0 |  | 214 |  |
| playthrough-20261107-044514/u0074662-C2D05a | 600 | 564 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0075115-C2D05a | 600 | 654 | 0 |  | 2 |  |
| playthrough-20261107-044514/u0075954-C2D05a | 600 | 539 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0076684-C2D05a | 600 | 684 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0077553-C2D05a | 600 | 568 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0077817-C2D05a | 600 | 589 | 0 |  |  |  |
| playthrough-20261107-044514/u0078716-C2D05a | 307 | 400 | 0 |  | 244 | step limit |
| playthrough-20261107-044514/u0079023-C2D05a | 600 | 432 | 0 | yes | 454 |  |
| playthrough-20261107-044514/u0079255-C2D05a | 600 | 433 | 0 |  |  |  |
| playthrough-20261107-044514/u0080061-C2D05a | 600 | 510 | 0 |  |  |  |
| playthrough-20261107-044514/u0080958-C2D05a | 600 | 560 | 0 |  |  |  |
| playthrough-20261107-044514/u0081747-C2D05a | 600 | 574 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0082620-C2D05a | 600 | 635 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0083453-C2D05a | 600 | 624 | 0 |  |  |  |
| playthrough-20261107-044514/u0084286-C2D05a | 600 | 585 | 0 |  |  |  |
| playthrough-20261107-044514/u0085186-C2D05a | 600 | 446 | 2 |  |  |  |
| playthrough-20261107-044514/u0086053-C2D05a | 600 | 446 | 0 |  | 587 |  |
| playthrough-20261107-044514/u0086308-C2D05a | 600 | 557 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0087183-C2D05a | 600 | 673 | 0 |  | 119 |  |
| playthrough-20261107-044514/u0087969-C2D05a | 600 | 566 | 0 |  |  |  |
| playthrough-20261107-044514/u0088634-C2D06b | 600 | 533 | 0 |  |  |  |
| playthrough-20261107-044514/u0089533-C2D06b | 600 | 425 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0089728-C2D06b | 600 | 486 | 0 |  | 80 |  |
| playthrough-20261107-044514/u0090251-C2D06b | 600 | 500 | 0 |  | 148 |  |
| playthrough-20261107-044514/u0090706-C2D06b | 600 | 414 | 0 |  |  |  |
| playthrough-20261107-044514/u0091605-C2D06b | 600 | 529 | 0 |  |  |  |
| playthrough-20261107-044514/u0092505-C2D06b | 600 | 609 | 0 |  | 258 |  |
| playthrough-20261107-044514/u0092961-C2D06b | 600 | 411 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0093824-C2D06b | 600 | 229 | 0 |  |  |  |
| playthrough-20261107-044514/u0093959-C3D02b | 600 | 624 | 0 |  |  |  |
| playthrough-20261107-044514/u0094859-C3D02b | 600 | 250 | 0 |  |  |  |
| playthrough-20261107-044514/u0095759-C3D02b | 600 | 277 | 0 |  |  |  |
| playthrough-20261107-044514/u0096632-C3D02b | 600 | 587 | 0 |  |  |  |
| playthrough-20261107-044514/u0097364-C3D02b | 600 | 516 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0098225-C3D02b | 600 | 456 | 0 |  |  |  |
| playthrough-20261107-044514/u0099125-C3D02b | 600 | 452 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0099937-C3D02b | 600 | 681 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0100080-C3D02b | 600 | 617 | 0 |  |  |  |
| playthrough-20261107-044514/u0100980-C3D02b | 600 | 519 | 0 |  |  |  |
| playthrough-20261107-044514/u0101796-C3D02b | 600 | 442 | 0 |  | 528 |  |
| playthrough-20261107-044514/u0102381-C3D02b | 600 | 438 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0103230-C3D02b | 600 | 392 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0103958-C3D02b | 600 | 538 | 0 |  |  |  |
| playthrough-20261107-044514/u0104830-C3D02b | 600 | 354 | 0 |  |  |  |
| playthrough-20261107-044514/u0105730-C3D02b | 600 | 270 | 0 |  |  |  |
| playthrough-20261107-044514/u0106630-C3D02b | 600 | 279 | 0 |  |  |  |
| playthrough-20261107-044514/u0107286-C3D02b | 600 | 433 | 0 |  | 567 |  |
| playthrough-20261107-044514/u0107838-C3D02b | 600 | 488 | 0 |  | 458 |  |
| playthrough-20261107-044514/u0108416-C3D02b | 600 | 644 | 0 |  |  |  |
| playthrough-20261107-044514/u0109316-C3D02b | 600 | 374 | 0 |  |  |  |
| playthrough-20261107-044514/u0110121-C3D02b | 600 | 547 | 0 |  | 3 |  |
| playthrough-20261107-044514/u0110964-C3D02b | 600 | 454 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0111038-C3D02b | 600 | 486 | 0 |  | 2 |  |
| playthrough-20261107-044514/u0111851-C3D02b | 600 | 543 | 0 |  |  |  |
| playthrough-20261107-044514/u0112749-C3D02b | 600 | 556 | 0 |  | 11 |  |
| playthrough-20261107-044514/u0113338-C3D02b | 600 | 505 | 0 |  | 598 |  |
| playthrough-20261107-044514/u0114090-C3D02b | 600 | 284 | 0 |  |  |  |
| playthrough-20261107-044514/u0114359-C2D78a | 600 | 427 | 0 |  |  |  |
| playthrough-20261107-044514/u0115258-C2D78a | 600 | 599 | 0 |  | 186 |  |
| playthrough-20261107-044514/u0115795-C2D78a | 600 | 642 | 0 |  |  |  |
| playthrough-20261107-044514/u0116695-C2D78a | 600 | 655 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0117523-C2D78a | 600 | 645 | 0 |  |  |  |
| playthrough-20261107-044514/u0118361-C2D78a | 600 | 419 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0119203-C2D78a | 600 | 406 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0120086-C2D78a | 600 | 411 | 0 |  |  |  |
| playthrough-20261107-044514/u0120304-C2D78a | 600 | 48 | 0 |  |  |  |
| playthrough-20261107-044514/u0121174-C2D78a | 600 | 450 | 2 |  |  |  |
| playthrough-20261107-044514/u0122074-C2D78a | 600 | 615 | 0 |  | 245 |  |
| playthrough-20261107-044514/u0122545-C2D78a | 600 | 553 | 0 |  |  |  |
| playthrough-20261107-044514/u0123444-C2D78a | 600 | 564 | 2 |  |  |  |
| playthrough-20261107-044514/u0124343-C2D78a | 600 | 604 | 3 |  |  |  |
| playthrough-20261107-044514/u0125232-C2D78a | 600 | 51 | 0 |  |  |  |
| playthrough-20261107-044514/u0126132-C2D78a | 600 | 237 | 0 |  |  |  |
| playthrough-20261107-044514/u0127032-C2D78a | 600 | 541 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0127886-C2D78a | 600 | 423 | 0 |  |  |  |
| playthrough-20261107-044514/u0128785-C2D78a | 600 | 499 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0129659-C2D78a | 600 | 485 | 0 |  |  |  |
| playthrough-20261107-044514/u0130557-C2D78a | 600 | 470 | 0 |  |  |  |
| playthrough-20261107-044514/u0130862-C2D78a | 600 | 51 | 0 |  |  |  |
| playthrough-20261107-044514/u0131367-C2D78a | 600 | 275 | 0 |  |  |  |
| playthrough-20261107-044514/u0131404-C3D05a | 600 | 464 | 1 |  | 1 |  |
| playthrough-20261107-044514/u0131575-C3D05a | 600 | 360 | 0 |  |  |  |
| playthrough-20261107-044514/u0131741-C3D05a | 600 | 48 | 0 |  |  |  |
| playthrough-20261107-044514/u0132641-C3D05a | 600 | 296 | 0 |  |  |  |
| playthrough-20261107-044514/u0133541-C3D05a | 600 | 340 | 0 |  |  |  |
| playthrough-20261107-044514/u0134413-C3D05a | 600 | 458 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0135290-C3D05a | 600 | 302 | 0 |  |  |  |
| playthrough-20261107-044514/u0136190-C3D05a | 600 | 328 | 0 |  |  |  |
| playthrough-20261107-044514/u0136525-C3D10a | 600 | 291 | 0 |  |  |  |
| playthrough-20261107-044514/u0137425-C3D10a | 600 | 251 | 0 |  |  |  |
| playthrough-20261107-044514/u0138325-C3D10a | 600 | 540 | 0 |  | 131 |  |
| playthrough-20261107-044514/u0138910-C3D10a | 600 | 589 | 0 |  |  |  |
| playthrough-20261107-044514/u0139455-C3D10a | 600 | 561 | 0 |  | 442 |  |
| playthrough-20261107-044514/u0139959-C3D10a | 600 | 602 | 0 |  |  |  |
| playthrough-20261107-044514/u0140789-C3D10a | 600 | 427 | 0 |  | 569 |  |
| playthrough-20261107-044514/u0141067-C3D10a | 600 | 470 | 0 |  | 260 |  |
| playthrough-20261107-044514/u0141409-C3D10a | 600 | 382 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0141468-C3D10a | 600 | 413 | 0 |  |  |  |
| playthrough-20261107-044514/u0142368-C3D10a | 600 | 453 | 0 |  |  |  |
| playthrough-20261107-044514/u0143268-C3D10a | 600 | 607 | 0 |  |  |  |
| playthrough-20261107-044514/u0144168-C3D10a | 600 | 685 | 0 |  | 533 |  |
| playthrough-20261107-044514/u0144890-C3D10a | 600 | 503 | 0 |  |  |  |
| playthrough-20261107-044514/u0145352-C3D11a | 600 | 441 | 0 |  |  |  |
| playthrough-20261107-044514/u0146202-C3D11a | 600 | 51 | 0 |  |  |  |
| playthrough-20261107-044514/u0147102-C3D11a | 600 | 254 | 0 |  |  |  |
| playthrough-20261107-044514/u0147667-C3D11a | 600 | 425 | 0 |  | 596 |  |
| playthrough-20261107-044514/u0148200-C3D11a | 600 | 382 | 0 |  | 1 |  |
| playthrough-20261107-044514/u0149049-C3D11a | 382 | 453 | 0 |  |  | step limit |
| playthrough-20261107-044514/u0149936-C3D11a | 600 | 259 | 0 |  |  |  |
| playthrough-20261107-044514/u0150585-C3D19a | 600 | 303 | 0 |  |  |  |
| playthrough-20261107-044514/u0151473-C3D19a | 600 | 349 | 0 |  |  |  |
| playthrough-20261107-044514/u0152372-C3D19a | 600 | 307 | 0 |  |  |  |
| playthrough-20261107-044514/u0153213-C3D19a | 600 | 610 | 1 |  | 593 |  |
| playthrough-20261107-044514/u0153831-C3D19a | 600 | 542 | 0 |  | 447 |  |
| playthrough-20261107-044514/u0154562-C3D19a | 600 | 516 | 0 |  |  |  |
| playthrough-20261107-044514/u0155276-C3D19a | 290 | 442 | 0 |  | 50 | step limit |
| playthrough-20261107-055957/u0156397-C3D19a | 600 | 495 | 0 |  | 3 |  |
| playthrough-20261107-055957/u0157135-C3D19a | 600 | 470 | 0 |  | 102 |  |
| playthrough-20261107-055957/u0157635-C3D19a | 600 | 446 | 0 |  | 599 |  |
| playthrough-20261107-055957/u0158463-C3D19a | 600 | 630 | 0 |  | 107 |  |
| playthrough-20261107-055957/u0158958-C3D19a | 600 | 579 | 0 |  |  |  |
| playthrough-20261107-055957/u0159832-C3D19a | 600 | 562 | 0 |  |  |  |
| playthrough-20261107-055957/u0160732-C3D19a | 600 | 564 | 0 |  | 118 |  |
| playthrough-20261107-055957/u0161477-C3D19a | 600 | 487 | 0 |  |  |  |
| playthrough-20261107-055957/u0162327-C3D19a | 600 | 620 | 0 |  |  |  |
| playthrough-20261107-055957/u0162840-C3D19a | 600 | 544 | 3 |  |  |  |
| playthrough-20261107-055957/u0163700-C3D19a | 600 | 507 | 0 |  |  |  |
| playthrough-20261107-055957/u0164599-C3D19a | 600 | 512 | 0 |  | 399 |  |
| playthrough-20261107-055957/u0165107-C3D19a | 600 | 676 | 1 |  | 304 |  |
| playthrough-20261107-055957/u0165415-C3D19a | 600 | 616 | 0 |  |  |  |
| playthrough-20261107-055957/u0166314-C3D19a | 600 | 610 | 0 |  | 398 |  |
| playthrough-20261107-055957/u0167089-C3D19a | 600 | 638 | 0 |  | 541 |  |
| playthrough-20261107-055957/u0167500-C3D19a | 600 | 617 | 0 |  |  |  |
| playthrough-20261107-055957/u0168167-C3D19a | 600 | 641 | 0 |  | 229 |  |
| playthrough-20261107-055957/u0168874-C3D19a | 600 | 632 | 0 |  |  |  |
| playthrough-20261107-055957/u0169223-C3D19a | 600 | 621 | 0 |  |  |  |
| playthrough-20261107-055957/u0170123-C3D19a | 600 | 686 | 0 |  | 306 |  |
| playthrough-20261107-055957/u0170882-C3D19a | 600 | 461 | 0 |  |  |  |
| playthrough-20261107-055957/u0171306-C5D03c | 600 | 218 | 0 |  |  |  |
| playthrough-20261107-055957/u0172139-C5D03c | 600 | 352 | 0 |  |  |  |
| playthrough-20261107-055957/u0173039-C5D03c | 600 | 636 | 9 |  | 174 |  |
| playthrough-20261107-055957/u0173687-C5D03c | 600 | 573 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0174561-C5D03c | 600 | 585 | 0 |  |  |  |
| playthrough-20261107-055957/u0175461-C5D03c | 600 | 636 | 0 |  | 514 |  |
| playthrough-20261107-055957/u0176297-C5D03c | 600 | 599 | 0 |  | 370 |  |
| playthrough-20261107-055957/u0177088-C5D03c | 600 | 637 | 0 |  |  |  |
| playthrough-20261107-055957/u0177841-C5D03c | 600 | 568 | 0 |  | 269 |  |
| playthrough-20261107-055957/u0178598-C5D03c | 600 | 531 | 0 |  |  |  |
| playthrough-20261107-055957/u0179139-C5D03c | 600 | 403 | 0 |  | 523 |  |
| playthrough-20261107-055957/u0179647-C5D03c | 600 | 393 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0180181-C4D12_P | 600 | 286 | 0 |  |  |  |
| playthrough-20261107-055957/u0180645-C4D12_P | 600 | 312 | 0 |  |  |  |
| playthrough-20261107-055957/u0181545-C4D12_P | 600 | 537 | 0 |  | 51 |  |
| playthrough-20261107-055957/u0182268-C4D12_P | 600 | 456 | 0 |  |  |  |
| playthrough-20261107-055957/u0183168-C4D12_P | 600 | 412 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0184039-C4D12_P | 600 | 442 | 0 |  |  |  |
| playthrough-20261107-055957/u0184939-C4D12_P | 600 | 524 | 0 |  |  |  |
| playthrough-20261107-055957/u0185812-C4D12_P | 600 | 607 | 0 |  |  |  |
| playthrough-20261107-055957/u0186421-C4D12_P | 600 | 47 | 0 |  |  |  |
| playthrough-20261107-055957/u0187273-C4D12_P | 600 | 565 | 0 |  |  |  |
| playthrough-20261107-055957/u0187659-C4D12_P | 600 | 543 | 0 |  |  |  |
| playthrough-20261107-055957/u0187880-C5D02b | 600 | 46 | 0 |  |  |  |
| playthrough-20261107-055957/u0187887-C5D02b | 600 | 48 | 0 |  |  |  |
| playthrough-20261107-055957/u0188672-C5D02b | 600 | 568 | 0 |  |  |  |
| playthrough-20261107-055957/u0189406-C5D02b | 600 | 406 | 0 |  |  |  |
| playthrough-20261107-055957/u0190289-C5D02b | 600 | 569 | 0 |  |  |  |
| playthrough-20261107-055957/u0191139-C5D02b | 600 | 580 | 0 |  | 174 |  |
| playthrough-20261107-055957/u0191898-C5D02b | 600 | 628 | 0 |  |  |  |
| playthrough-20261107-055957/u0192723-C5D02b | 600 | 573 | 0 |  | 376 |  |
| playthrough-20261107-055957/u0193377-C5D02b | 600 | 380 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0194262-C5D02b | 128 | 576 | 0 |  | 58 | step limit |
| playthrough-20261107-055957/u0194839-C5D02b | 600 | 615 | 0 |  |  |  |
| playthrough-20261107-055957/u0195677-C5D02b | 600 | 54 | 0 |  |  |  |
| playthrough-20261107-055957/u0196496-C5D02b | 600 | 642 | 0 |  |  |  |
| playthrough-20261107-055957/u0197304-C5D02b | 600 | 690 | 0 |  | 285 |  |
| playthrough-20261107-055957/u0198154-C5D02b | 600 | 648 | 0 |  |  |  |
| playthrough-20261107-055957/u0199004-C5D02b | 600 | 557 | 0 |  |  |  |
| playthrough-20261107-055957/u0199795-C5D02b | 600 | 57 | 0 |  |  |  |
| playthrough-20261107-055957/u0199796-C5D04b | 600 | 343 | 0 |  |  |  |
| playthrough-20261107-055957/u0200660-C5D04b | 600 | 269 | 0 |  |  |  |
| playthrough-20261107-055957/u0201560-C5D04b | 600 | 291 | 0 |  |  |  |
| playthrough-20261107-055957/u0202459-C5D04b | 600 | 256 | 0 |  |  |  |
| playthrough-20261107-055957/u0203359-C5D04b | 600 | 256 | 0 |  |  |  |
| playthrough-20261107-055957/u0204054-C5D04b | 600 | 464 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0204915-C5D04b | 600 | 284 | 0 |  |  |  |
| playthrough-20261107-055957/u0205815-C5D04b | 600 | 454 | 0 |  |  |  |
| playthrough-20261107-055957/u0206715-C5D04b | 600 | 276 | 0 |  |  |  |
| playthrough-20261107-055957/u0207614-C5D04b | 600 | 253 | 0 |  |  |  |
| playthrough-20261107-055957/u0208514-C5D04b | 600 | 277 | 0 |  |  |  |
| playthrough-20261107-055957/u0209342-C5D04b | 600 | 67 | 0 |  |  |  |
| playthrough-20261107-055957/u0209343-C5D04b | 600 | 566 | 0 |  |  |  |
| playthrough-20261107-055957/u0210243-C5D04b | 600 | 624 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0211086-C5D04b | 600 | 502 | 0 |  | 285 |  |
| playthrough-20261107-055957/u0211482-C6D03d | 600 | 400 | 1 |  |  |  |
| playthrough-20261107-055957/u0212381-C6D03d | 600 | 411 | 0 |  |  |  |
| playthrough-20261107-055957/u0213281-C6D03d | 600 | 308 | 0 |  |  |  |
| playthrough-20261107-055957/u0213927-C6D03d | 600 | 460 | 0 |  | 583 |  |
| playthrough-20261107-055957/u0214735-C6D03d | 600 | 410 | 0 |  |  |  |
| playthrough-20261107-055957/u0215606-C6D03d | 600 | 456 | 0 |  | 600 |  |
| playthrough-20261107-055957/u0216367-C6D03d | 600 | 393 | 0 |  |  |  |
| playthrough-20261107-055957/u0216462-C6D03d | 600 | 635 | 0 |  |  |  |
| playthrough-20261107-055957/u0217012-C6D03d | 600 | 477 | 0 |  | 445 |  |
| playthrough-20261107-055957/u0217706-C6D03d | 600 | 645 | 0 |  |  |  |
| playthrough-20261107-055957/u0218589-C6D03d | 600 | 599 | 1 |  |  |  |
| playthrough-20261107-055957/u0219423-C6D03d | 600 | 593 | 1 |  | 1 |  |
| playthrough-20261107-055957/u0219598-C6D03d | 600 | 591 | 0 |  | 49 |  |
| playthrough-20261107-055957/u0220112-C6D03d | 600 | 528 | 0 |  | 560 |  |
| playthrough-20261107-055957/u0220628-C6D03d | 600 | 447 | 0 |  |  |  |
| playthrough-20261107-055957/u0221437-C6D03d | 600 | 628 | 0 |  |  |  |
| playthrough-20261107-055957/u0222337-C6D03d | 600 | 637 | 0 |  |  |  |
| playthrough-20261107-055957/u0223112-C6D03d | 600 | 474 | 0 |  |  |  |
| playthrough-20261107-055957/u0224012-C6D03d | 600 | 614 | 0 |  |  |  |
| playthrough-20261107-055957/u0224829-C6D03d | 600 | 627 | 0 |  |  |  |
| playthrough-20261107-055957/u0225143-C6D03d | 600 | 646 | 0 |  |  |  |
| playthrough-20261107-055957/u0226019-C6D03d | 600 | 618 | 0 |  |  |  |
| playthrough-20261107-055957/u0226867-C6D03d | 600 | 665 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0227750-C6D03d | 600 | 675 | 0 |  | 291 |  |
| playthrough-20261107-055957/u0228392-C6D03d | 600 | 711 | 0 |  | 16 |  |
| playthrough-20261107-055957/u0229172-C6D03d | 600 | 579 | 0 |  |  |  |
| playthrough-20261107-055957/u0230072-C6D03d | 600 | 683 | 0 |  | 544 |  |
| playthrough-20261107-055957/u0230715-C6D03d | 600 | 572 | 0 |  |  |  |
| playthrough-20261107-055957/u0231615-C6D03d | 600 | 447 | 0 |  |  |  |
| playthrough-20261107-055957/u0232515-C6D03d | 600 | 366 | 1 |  |  |  |
| playthrough-20261107-055957/u0233415-C6D03d | 600 | 373 | 0 |  |  |  |
| playthrough-20261107-055957/u0233878-C6D03d | 600 | 464 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0234168-C6D05_V | 600 | 597 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0234813-C6D05_V | 600 | 619 | 0 |  |  |  |
| playthrough-20261107-055957/u0235711-C6D05_V | 600 | 665 | 0 |  | 434 |  |
| playthrough-20261107-055957/u0236195-C6D05_V | 600 | 593 | 0 |  |  |  |
| playthrough-20261107-055957/u0237095-C6D05_V | 600 | 556 | 1 |  | 1 |  |
| playthrough-20261107-055957/u0237978-C6D05_V | 600 | 606 | 0 |  | 459 |  |
| playthrough-20261107-055957/u0238632-C6D05_V | 600 | 645 | 1 |  | 2 |  |
| playthrough-20261107-055957/u0239439-C6D05_V | 600 | 502 | 0 |  |  |  |
| playthrough-20261107-055957/u0240309-C6D05_V | 600 | 549 | 0 |  | 477 |  |
| playthrough-20261107-055957/u0241068-C6D05_V | 131 | 446 | 0 |  | 38 | step limit |
| playthrough-20261107-055957/u0241698-C6D05_V | 600 | 525 | 2 |  |  |  |
| playthrough-20261107-055957/u0242538-C6D05_V | 600 | 448 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0243420-C6D05_V | 600 | 511 | 0 |  | 8 |  |
| playthrough-20261107-055957/u0244224-C6D05_V | 600 | 481 | 0 |  |  |  |
| playthrough-20261107-055957/u0245123-C6D05_V | 600 | 669 | 0 |  |  |  |
| playthrough-20261107-055957/u0245780-C6D05_V | 600 | 609 | 0 |  |  |  |
| playthrough-20261107-055957/u0246679-C6D05_V | 600 | 532 | 0 |  |  |  |
| playthrough-20261107-055957/u0247579-C6D05_V | 600 | 325 | 0 |  |  |  |
| playthrough-20261107-055957/u0248479-C6D05_V | 600 | 339 | 0 |  |  |  |
| playthrough-20261107-055957/u0249223-C6D05_V | 600 | 501 | 0 |  | 558 |  |
| playthrough-20261107-055957/u0249267-C6D05_V | 600 | 464 | 0 |  |  |  |
| playthrough-20261107-055957/u0250126-C6D05_V | 600 | 438 | 1 |  | 594 |  |
| playthrough-20261107-055957/u0250730-C6D05_V | 600 | 511 | 0 |  |  |  |
| playthrough-20261107-055957/u0251630-C6D05_V | 600 | 683 | 5 |  |  |  |
| playthrough-20261107-055957/u0252417-C6D05_V | 600 | 427 | 0 |  |  |  |
| playthrough-20261107-055957/u0253246-C6D05_V | 600 | 548 | 0 |  |  |  |
| playthrough-20261107-055957/u0254146-C6D05_V | 600 | 501 | 0 |  |  |  |
| playthrough-20261107-055957/u0255046-C6D05_V | 600 | 298 | 0 |  |  |  |
| playthrough-20261107-055957/u0255677-C6D05_V | 600 | 614 | 0 |  | 351 |  |
| playthrough-20261107-055957/u0255996-C6D05_V | 600 | 594 | 1 |  |  |  |
| playthrough-20261107-055957/u0256895-C6D05_V | 600 | 447 | 0 |  |  |  |
| playthrough-20261107-055957/u0257428-C6D05_V | 600 | 497 | 0 |  | 1 |  |
| playthrough-20261107-055957/u0258271-C6D05_V | 600 | 576 | 0 |  |  |  |
| playthrough-20261107-055957/u0259171-C6D05_V | 600 | 637 | 0 |  | 333 |  |
| playthrough-20261107-055957/u0259883-C6D05_V | 600 | 686 | 0 |  | 526 |  |
| playthrough-20261107-055957/u0260648-C6D05_V | 600 | 390 | 0 |  |  |  |
| playthrough-20261107-055957/u0261422-C6D05_V | 600 | 59 | 0 |  |  |  |
| playthrough-20261107-055957/u0262322-C6D05_V | 600 | 602 | 0 |  |  |  |
| playthrough-20261107-055957/u0262514-C6D05_V | 600 | 75 | 0 |  |  |  |
| playthrough-20261107-055957/u0262517-C6D14b | 600 | 421 | 1 |  |  |  |
| playthrough-20261107-055957/u0263417-C6D14b | 600 | 324 | 0 |  |  |  |
| playthrough-20261107-055957/u0264317-C6D14b | 600 | 268 | 0 |  |  |  |
| playthrough-20261107-055957/u0265217-C6D14b | 600 | 285 | 0 |  |  |  |
| playthrough-20261107-055957/u0266117-C6D14b | 600 | 292 | 0 |  |  |  |
| playthrough-20261107-055957/u0267017-C6D14b | 600 | 324 | 0 |  |  |  |
| playthrough-20261107-055957/u0267917-C6D14b | 600 | 286 | 0 |  |  |  |
| playthrough-20261107-055957/u0268817-C6D14b | 600 | 247 | 0 |  |  |  |
| playthrough-20261107-055957/u0269717-C6D14b | 600 | 466 | 0 |  |  |  |
| playthrough-20261107-055957/u0270127-C7D05d | 0 | 0 | 0 |  |  | step limit |

## Reached, with the most left unrun

| Function | Bytes | Run | Branches both ways | Savestates |
|---|---|---|---|---|
| `camera_track` 0x111908 | 13940 | 1742/3485 | 69/228 | 367 |
| `script_run_actions` 0x1c8ab8 | 9276 | 1456/2319 | 48/173 | 330 |
| `creature_message` 0x1215d8 | 6300 | 920/1575 | 40/141 | 364 |
| `npc_message` 0x132c78 | 5260 | 729/1315 | 39/145 | 344 |
| `weapon_message` 0x1492e0 | 4728 | 632/1182 | 24/70 | 343 |
| `creature_on_hit` 0x11f6a8 | 7152 | 1258/1788 | 89/172 | 90 |
| `creature_update` 0x123938 | 5700 | 994/1425 | 96/197 | 363 |
| `cnd_combine` 0x1c77c0 | 2036 | 103/509 | 12/168 | 75 |
| `card_list_save_dirs` 0x1af178 | 1672 | 31/418 | 0/18 | 12 |
| `explosion_update` 0x1d5f90 | 2268 | 215/567 | 8/21 | 21 |
| `player_state_machine` 0x139e10 | 4656 | 820/1164 | 52/112 | 367 |
| `lightning_update` 0x1d3820 | 2760 | 362/690 | 11/32 | 97 |
| `weapon_shot_trail` 0x146230 | 1656 | 94/414 | 2/14 | 123 |
| `creature_sight` 0x118228 | 4324 | 772/1081 | 66/125 | 104 |
| `platform_update` 0x1ce150 | 2084 | 214/521 | 7/31 | 137 |
| `boss5c_update` 0x10fa50 | 1308 | 24/327 | 0/16 | 8 |
| `npc_state_oneshot` 0x135d8c | 1428 | 66/357 | 3/37 | 70 |
| `ammo_message` 0x14eb30 | 2328 | 294/582 | 15/62 | 65 |
| `boss57_melee_phase` 0x108558 | 2792 | 421/698 | 14/44 | 6 |
| `player_message` 0x13f878 | 3896 | 697/974 | 41/95 | 367 |
| `ammo_detonate` 0x14aa88 | 2752 | 414/688 | 10/31 | 40 |
| `actor_spawn_gib_burst` 0x18d850 | 1780 | 210/445 | 1/16 | 1 |
| `ammo_move_straight` 0x14d068 | 1776 | 210/444 | 5/21 | 28 |
| `creature_death_blast` 0x11f028 | 1660 | 188/415 | 6/19 | 7 |
| `water_ripple_step` 0x1e46d0 | 2596 | 425/649 | 12/27 | 339 |

## Cited by the port, never reached (the largest 40)

What the level-update replays can't test: called from outside the level update (the main loop, the camera, rendering, menus, loading), or by play the savestates don't hold (shooting, a fight, a door).

| Function | Bytes | Part | Note (the port's, mostly inferred) |
|---|---|---|---|
| `strings_table_init` 0x1d95b0 | 20056 | engine | Static constructor (5014 instructions, no calls) that fills the string pointer tables, the goal tables at 0x3b |
| `model_group_load` 0x1bec18 | 7640 |  |  |
| `beam_update_all` 0x1c5a28 | 4444 | engine | Per-tick update of the beam slots at 0x38c4c0 (800 bytes each): ages them, scrolls texture phase, fades alpha  |
| `fx_static_node_render` 0x181e10 | 3892 | engine | Pipeline node callback for growth materials: updates GS texture and blend state from the material's texture an |
| `creature_type_records_init` 0x125140 | 3580 |  |  |
| `actor_draw` 0x18eb30 | 3468 |  |  |
| `water_grid_create` 0x1e32d0 | 3352 |  |  |
| `emitter_spawn` 0x17e4f8 | 2696 |  |  |
| `weapon_grip_table_init` 0x140850 | 2440 | gameplay | Static constructor that fills the weapon grip fallback table (0x2b85d0, 0x20 bytes per type 0x11f-0x131: angle |
| `level_world_load` 0x1eaa10 | 2292 |  |  |
| `player_fire_shot` 0x13c6b0 | 2252 |  |  |
| `shadow_draw_projected` 0x153ca8 | 2088 |  |  |
| `level_data_load` 0x1ea250 | 1980 |  |  |
| `inv_weapons_draw` 0x176aa8 | 1936 |  |  |
| `screen06_draw` 0x16dbb8 | 1900 |  |  |
| `hud_minigame_draw` 0x16f5b8 | 1724 |  |  |
| `screen22_draw` 0x1667c0 | 1688 |  |  |
| `inv_info_draw` 0x178820 | 1652 |  |  |
| `inv_items_draw` 0x176210 | 1584 |  |  |
| `fx_static_node_instance` 0x1817e0 | 1584 | engine | Pipeline node callback for growth materials: advances the scroll offsets (wrapping at 4.0), applies world ligh |
| `water_init` 0x1e5260 | 1400 |  |  |
| `model_create_mesh_clump` 0x1c2000 | 1392 | gameplay | Builds a new clump with one geometry and material for runtime meshes (water sheets, door panels, iris doors),  |
| `flashes_draw` 0x1bdf30 | 1332 |  |  |
| `actor_select_lights` 0x129618 | 1208 |  |  |
| `fx_quads_update` 0x1dfe10 | 1192 |  |  |
| `shadow_draw_blob` 0x154530 | 1152 |  |  |
| `text_layout_lines` 0x1b1668 | 1096 |  |  |
| `shadow_project_onto_world` 0x154c20 | 1072 |  |  |
| `flash_quad_draw` 0x1bdb00 | 1068 |  |  |
| `sound_load_bank` 0x15f6e8 | 1060 |  |  |
| `ambience_for_actor` 0x128b28 | 1056 |  |  |
| `ingame_menu_text_init` 0x16b700 | 1056 |  |  |
| `item_draw_viewer` 0x126c48 | 1052 |  |  |
| `actor_light_slot_setup` 0x129218 | 1024 |  |  |
| `screen04_draw` 0x16cde8 | 984 |  |  |
| `mpps_load` 0x17ce20 | 952 |  |  |
| `sound_init` 0x15ead0 | 936 | gameplay | Initialises the sound system from a settings record: copies its limits, starts the IOP RPC, sends the setup co |
| `model_group_measure` 0x1be888 | 908 |  |  |
| `menu_draw` 0x16c0e8 | 896 |  |  |
| `screen62_input` 0x173ea8 | 888 |  |  |
