# Compiler rules

The game was built with Nintendo's fork of LLVM, which isn't public. The build uses official LLVM releases instead,
and these files change them where the fork was measured to differ. Each clang rule is a byte patch to the official
binary for Linux x86-64, Windows x86-64 and macOS Arm64; the header rules are text edits to libc++ headers. Both
are checked by SHA-256 before and after. `xc2.project.json` names them, and zkit applies them in that order and
keeps the patched copy next to the download.

These are workarounds fitted to this game, not known facts about the fork. Each one was kept because it matched more
functions across the whole game and lost none. Three of them (`v1_width12_store_uops`, `v1_ldp_second_result_latency`,
`v1_mispredict_penalty_10`) use fitted values that no LLVM release has. Replace or drop a rule when better evidence
turns up, and gate the build as for any other change.

| File | Applies to | Change |
|---|---|---|
| `ctor_evaluation_stops_at_invariant_start.json` | optimiser, clang 19.1.7 | static constructors are evaluated at compile time, except in a file where one initialises a `const` object |
| `no_large_offset_merge.json` | code generator, clang 22.1.8 | a large constant offset stays a register offset (`ldr w0, [x8, x9]`), not an `add` plus the load's own offset |
| `licm_cheap_copies.json` | | a constant's `fmov` stays in the loop that uses it |
| `no_successor_update_merge.json` | | a pointer's increment folds into a load (`ldr x0, [x20], #8`) only when both are in one block |
| `no_ubfm_narrowing.json` | | a 64-bit bitfield extract whose value fits in 32 bits stays `ubfx x`, not `lsr w` |
| `no_mi_pl_conditions.json` | | a signed compare with zero uses `lt`/`ge`, not `mi`/`pl` |
| `v1_width12_store_uops.json` | | the Neoverse V1 scheduling model issues 12 micro-ops a cycle and counts each store one fewer |
| `no_vreg_use_remat.json` | | a value computed from another register is kept in a register, not computed again where it is used |
| `no_fpr_int_stores.json` | | a float converted to an integer only to be stored converts in a general register (`fcvtzs w8`, `strh w8`) |
| `ge_zero_for_gt_minus_one.json` | | `x > -1` compares with 0 and `ge`, not `cmn #1` and `gt` |
| `v1_ldp_second_result_latency.json` | | in the V1 model, the second register of an `ldp` of S or D registers gets the load's latency |
| `sticky_exit_cluster.json` | | the scheduler keeps a loop's fused compare and branch cluster at the bottom, as LLVM 20 did, so the counter copy stays (`add x8, x20, #1` ... `mov x20, x8`) |
| `and_only_imm_split.json` | | an `orr`, `eor` or `ands` constant no logical immediate encodes stays in a register (`mov`/`movk`), not split in two |
| `no_add_trunc_shift_fold.json` | | adding the low half of a shifted 64-bit value stays `lsr x8` + 32-bit `add`, not `add x0, x1, x0, lsr #n` |
| `copy_source_from_def.json` | | the peephole pass looks for a copy's better source from its destination, as LLVM 20 did (`ldxrb w8`, `mov w0, w8`) |
| `no_trunc_branch_fold.json` | | the pre-isel CFG tidy does not merge a branch on a `trunc` to i1 into its predecessor, as before LLVM 21 (`ldrb w8`, `cmp w8, #1`, `b.ne`) |
| `no_lsr_increment_hoist.json` | | loop strength reduction moves a pointer increment up to a post-indexable access only for an integer access in the loop header, as LLVM 19 and 20 did (`ldr x0, [x20]` ... `add x20, x20, #0x10`, not `ldr x0, [x20], #0x10`) |
| `wzr_lane_zero_insert.json` | | instruction selection writes a +0.0 vector lane from the zero register for every CPU, as LLVM 19 to 21 did (`mov v0.s[1], wzr`, not `movi d1, #0` and `mov v0.s[1], v1.s[0]`) |
| `no_mul_udiv_fold.json` | | scalar evolution keeps `(C1*D)/u C2` as written instead of folding it to `C1/C2*D`, as LLVM 19 to 21 did, so an erase count stays `neg; and ~7; add 8` (not a biased `neg`) |
| `select_opt_constant_selects.json` | | the select optimizer treats a select of two constants like any other select, grouping it with the selects on its condition, as LLVM 19 did (map-find loops keep `mov w11, #8` and `csel`) |
| `pow2_select_shift.json` | | a select of a power of two or zero on a compare becomes a shifted `cset` again, as LLVM 19 and 20 did (`cset w8, eq`, `lsl w8, w8, #3`, not `mov w9, #8` and `csel w8, w9, wzr, eq`); needs `select_opt_constant_selects` before it |
| `no_and_add_not_fold.json` | | the DAG combiner keeps `(and X, (add (not Y), Z))` as written instead of rewriting it to `(and X, (not (sub Y, Z)))`, as LLVM 21 and 22 do, so the game's `add; mvn; add; sub` stays (not `add; sub; sub; mvn`) |
| `v1_fp_moves_v01.json` | | the Neoverse V1 model issues an FP register move or zeroing (`fmov s8, s2`, `movi d0, #0`) on FP pipes 0 and 1 only, so of three float argument copies the third follows the other moves (`fmov s8, s2; fmov s9, s1; mov w19, w3; ...; fmov s10, s0`) |
| `fcvt_round_trip_multi_use.json` | | instruction selection keeps a float->int->float round trip (`(float)(int)x`) in FP registers when the integer is also used, as LLVM 19 did (`fcvtzu w0, s0`, `fcvtzu s0, s8`, `ucvtf s0, s0`, not `ucvtf s0, w19` from the shared integer) |
| `no_usubsat_one_lowering.json` | | `usub.sat(a, 1)` (`a ? a - 1 : 0`) lowers to `subs` and `csel wzr, lo` again, as LLVM 19 did, not `cmp; cset ne; sub` |
| `no_coalescer_terminal_rule.json` | | the register coalescer runs without its terminal rule, as LLVM 19 did (the option `terminal-rule` starts false): a loop's latch copy stays its own register (`sub x10, x9, #40`, `mov x9, x10`) |
| `shift_pair_mask_for_loads.json` | | `(x >> 5) << 2` before a 4-byte load folds to `lsr #3; and #0x1ffc` again, as LLVM 19 did, not `lsr #5` and a scaled `ldr [.., lsl #2]` |
| `no_rev16_any_extend.json` | | a byte-swapped 16-bit value under an any-extend lowers to `rev w8, w8; lsr w8, w8, #16` again, as LLVM 19 did, not `rev16 w8, w8` |
| `no_csel_one_csinc.json` | | early if-conversion keeps the constant 1 of a select in a register and a `csel` (`mov w8, #1`, `csel w0, w9, w8, ne`), as LLVM 19 did, not `csinc w0, w9, wzr, ne` |
| `pow2_switch_unreachable_default.json` | | a switch over powers of two whose default is reachable stays a switch on the value, as LLVM 19 left it, not a switch on `cttz(x)` behind a `ctpop(x) == 1` guard |
| `no_ctpop_pow2_unfold.json` | | a power-of-two test on a popcount stays a popcount, as LLVM 19 and 20 left it (unordered containers' bucket index: the scalar `0x5555...`/`0x0101...` count, `cmp #1; b.hi`), not `sub; tst` on `x & (x - 1)` |
| `v1_mispredict_penalty_10.json` | | the Neoverse V1 model costs a mispredicted branch 10 cycles, not 11, so a compare chain becomes `cmp` + `ccmp`/`fccmp` only when its second compare is at most 7 cycles deeper, not 8 (hash-table emplace keeps two `b.ne`) |
| `no_nsw_signed_cmn.json` | | a signed compare with a negated value stays `neg` + `cmp` unless the value is known not to be the minimum, as LLVM 19 and 20 did (`neg w8, w11` ... `cmp w9, w8`, not `cmn w9, w11` because the negation is nsw) |
| `no_cheaper_cmp_imm_adjust.json` | | a compare's constant moves by one only to become a legal `cmp` immediate, as LLVM 19 to 21 did, not also when it looks cheaper to load (`movk #0xaaab` and `hs` on `max_size() + 1`, not `hi` on `max_size()`) |
| `strict_call_attrs_sink.json` | | SimplifyCFG sinks two calls into one only when their attributes are equal, as LLVM 19 did, not when they merely intersect (a call on `data + ofs` and one on `nullptr` stay two calls: `nonnull` vs none) |
| `no_select_opt_add_sub.json` | | the select optimizer treats an `add` or `sub` of an extended bool as arithmetic, not as a select, as LLVM 19 did, so a binary search's step keeps `cset`/`csinc` (`csinc w9, w9, w12, hs`), not a branch around `add w9, w12, #1` and `sub w8, w8, #1` |
| `no_sub_borrow_sbc.json` | | `x - (a < b)` (unsigned) stays `cset w13, lo` and `sub w12, w8, w13`, as LLVM 19 to 21 did, not `sbc w12, w8, wzr` on the compare's flags |
| `no_uitofp_trunc_nuw_fold.json` | | an unsigned truncation of a 64-bit value whose high half is known zero converts to float from the 32-bit register, as LLVM 19 did (`lsr x8, x9, #33`, `ucvtf s0, w8, #31`), not from the 64-bit one (`ucvtf s0, x8, #31`): DAGCombiner's `(uint_to_fp (trunc nuw x)) -> (uint_to_fp x)` never happens |
| `no_setcc_or_and_not_fold.json` | | an equality compare of an `or` with one of its operands stays `orr w8, w0, #0x2`, `cmp w8, #2`, as LLVM 19 and 20 left it, not `tst w0, #0xfffffffd` (or `bics wzr`): LLVM 21's TargetLowering::foldSetCCWithOr `(X | Y) == Y -> (X & ~Y) == 0` never happens, so a two-case switch (`t == 0 \|\| t == 2`) keeps its `orr`/`cmp` and a store of the case value reuses `w8` |
| `vector_destruct_end_first.json` | libc++ 19.1.7 `vector` | the tail destruction loop compares `__soon_to_be_end != __new_last`, as the SDK's copy does |
| `piecewise_construct_inline.json` | libc++ 19.1.7 `__utility/piecewise_construct.h` | `std::piecewise_construct` is an inline variable before C++17 too, as the SDK's copy has it: one object reached through the GOT, not a local copy in every unit (map and unordered_map `operator[]`, `try_emplace`) |

The clang rules form a chain: each patch fits the binary the rules before it leave. A new rule goes at the end, with a
patch for each of the three binaries the full list produces. Taking a rule out of the middle means making the later
rules' patches again.
