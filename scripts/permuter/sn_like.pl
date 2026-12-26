#!/usr/bin/perl
# sn_like.pl IN.s > OUT.s: the compiler's assembly rewritten so that a native GNU assembler (ee-gcc2.9-991111's
# `as`, 2 ms) gives the words SN Systems' ps2eeas (the game's assembler, 85 ms under Wine) gives. Only for the
# permuter's search (2026-11-13): permute.py checks it per function against ps2eeas on base.c and uses it only
# where the two agree, and every verdict (judge, match_check) is still ps2eeas's. Perl because it runs once a try
# (perl starts in 1 ms, python in 10).
#
# What ps2eeas does that GNU as doesn't (verified on the permuter's functions):
# - another file's global is not gp-relative, even when small: the compiler writes its `.extern NAME,SIZE` after
#   the code, and ps2eeas, a one-pass assembler, uses the gp form only for what it already knows is small. GNU as
#   reads the whole file first, so the size goes;
# - except in a branch's delay slot (`.set noreorder`, the line after a branch or jump): there a small one's load
#   or store is gp-relative (one word, where the absolute form would need two);
# - `li.s $fN,VALUE` is `lui $at,HI` (`ori $at,$at,LO` when LO isn't 0) and `mtc1 $at,$fN`, or `mtc1 $0,$fN` for
#   0.0; GNU loads it from .lit4 gp-relative.
use strict;
use warnings;

my @lines = <>;
my %small;
for (@lines) {
    $small{$1} = 1 if /^\s*\.extern\s+([\w.\$]+)\s*,\s*(\d+)/ && $2 > 0 && $2 <= 8;
}
my (%defined, %gp_alias);
for (@lines) { $defined{$1} = 1 if /^([\w.\$]+):/; }

my $noreorder = 0;
my $after_branch = 0;
for my $line (@lines) {
    if ($line =~ /^\s*\.extern\s+([\w.\$]+)\s*,/) { print "\t.extern\t$1\n"; next; }
    if ($line =~ /^\s*\.set\s+noreorder/) { $noreorder = 1; print $line; next; }
    if ($line =~ /^\s*\.set\s+reorder/) { $noreorder = 0; $after_branch = 0; print $line; next; }
    if ($line =~ /^\s*(\.|#|$)/ || $line =~ /^[\w.\$]+:/) { print $line; next; }   # directive, comment, label
    my ($op, $args) = $line =~ /^\s*([\w.]+)\s*(.*?)\s*(?:#.*)?$/;
    $op //= "";
    my $slot = $noreorder && $after_branch;
    $after_branch = $op =~ /^(b\w*|j|jal|jr|jalr)$/ ? 1 : 0;
    if ($slot && $op =~ /^(lb|lbu|lh|lhu|lw|lwu|ld|lq|sb|sh|sw|sd|sq|lwc1|swc1|l\.s|s\.s)$/
            && $args =~ /^(\$\w+),\s*([A-Za-z_][\w.\$]*)([+-]\d+)?$/ && $small{$2} && !$defined{$2}) {
        my ($reg, $sym, $off) = ($1, $2, $3 // "");
        # this old `as` has no %gp_rel(): a second name, declared small, gives the same word (only the
        # relocation's symbol differs, and the permuter's target has no relocations)
        print "\t.extern\t${sym}__gp,4\n" unless $gp_alias{$sym}++;
        print "\t$op\t$reg,${sym}__gp$off\n";
        next;
    }
    if ($op eq "li.s" && $args =~ /^(\$f\d+),\s*(\S+)$/) {
        my ($reg, $bits) = ($1, unpack("N", pack("f>", $2 + 0)));
        if ($bits == 0) {
            print "\tmtc1\t\$0,$reg\n";
        } else {
            printf "\tlui\t\$1,0x%x\n", $bits >> 16;
            printf "\tori\t\$1,\$1,0x%x\n", $bits & 0xffff if $bits & 0xffff;
            print "\tmtc1\t\$1,$reg\n";
        }
        next;
    }
    print $line;
}
