#!/usr/bin/env bash
# Phase 7A bench sensitivity: inject ONE deliberate RTL bug at a time into a COPY of the RTL; the RTL-vs-model bench must FAIL for each.
#   bash scripts/73_lbist_mutation_check.sh [numbers...]     (~1 min per mutation, cfg A only)
cd "$(dirname "$0")/.."; ROOT=$(pwd); WORK=${WORK:-/tmp/lb_mut}; mkdir -p "$WORK"
declare -A DESC FILE FROM TO
DESC[1]="MISR also absorbs during phase 0 (power-up garbage)";   FILE[1]=rtl/lbist/lbist_engine.v
FROM[1]=".en(shifting & (ph != {NPW{1'b0}}))";                     TO[1]=".en(shifting)"
DESC[2]="PRPG also advances during the capture cycle";            FILE[2]=rtl/lbist/lbist_engine.v
FROM[2]=".adv(shifting)";                                         TO[2]=".adv(shifting | (st == S_CAP))"
DESC[3]="MISR polynomial tap wrong";                              FILE[3]=rtl/lbist/lbist_misr.v
FROM[3]="32'h0040_0007";                                          TO[3]="32'h0040_0005"
DESC[4]="no final unload phase (off by one)";                     FILE[4]=rtl/lbist/lbist_engine.v
FROM[4]="st  <= (ph == npat_r) ? S_FIN : S_CAP;";                 TO[4]="st  <= (ph == npat_r - 1'b1) ? S_FIN : S_CAP;"
DESC[5]="MISR input order rotated";                               FILE[5]=rtl/lbist/lbist_engine.v
FROM[5]=".din(chain_out)";                                        TO[5]=".din({chain_out[0], chain_out[NCH-1:1]})"
DESC[6]="PRPG polynomial tap wrong (x^60 -> x^59)";               FILE[6]=rtl/lbist/lbist_prpg.v
FROM[6]="(64'd1 << 60)";                                          TO[6]="(64'd1 << 59)"
DESC[7]="phase-shifter tap changed (channel 5)";                  FILE[7]=rtl/lbist/lbist_phase_shifter.v
FROM[7]="assign ch[5] = ";                                        TO[7]="assign ch[5] = s[0] ^ "
DESC[8]="scan_en also high in the capture cycle";                 FILE[8]=rtl/lbist/lbist_engine.v
FROM[8]="assign scan_en   = shifting;";                           TO[8]="assign scan_en   = shifting | (st == S_CAP);"
DESC[9]="pass compare inverted";                                  FILE[9]=rtl/lbist/lbist_engine.v
FROM[9]="pass <= (signature == gold_r)";                          TO[9]="pass <= (signature != gold_r)"
DESC[10]="seed 0 accepted (lock-up not rejected)";                FILE[10]=rtl/lbist/lbist_engine.v
FROM[10]="wire bad    = (cfg_seed == 64'd0) |";                   TO[10]="wire bad    = "
LIST=${@:-1 2 3 4 5 6 7 8 9 10}; ALLOK=1
for m in $LIST; do
  D=$WORK/m$m; rm -rf $D; mkdir -p $D/build_lbist $D/reports; cp -r rtl scripts tb $D/; cp build_lbist/lbist_vec_*.txt $D/build_lbist/
  python3 -c 'import sys; f,a,b=sys.argv[1:4]; t=open(f).read(); assert a in t, "pattern not found"; open(f,"w").write(t.replace(a,b,1))' "$D/${FILE[$m]}" "${FROM[$m]}" "${TO[$m]}" 2> $D/mut.err
  if [ -s $D/mut.err ]; then echo "[73] M$m: mutation did not apply: $(tail -1 $D/mut.err)"; ALLOK=0; continue; fi
  (cd $D && SKIP_PRE=1 CFGS=A bash scripts/71_lbist_engine_sim.sh > run.log 2>&1)
  if grep -q "LBIST ENGINE SIM: FAILED" $D/run.log || grep -q "STAGE FAILED" $D/run.log; then echo "[73] M$m CAUGHT (harness printed $(grep -c "FAIL\]" $D/run.log) failures; it prints at most 12): ${DESC[$m]}"
  else echo "[73] M$m NOT CAUGHT: ${DESC[$m]}"; ALLOK=0; fi
done
[ $ALLOK = 1 ] && echo "=== LBIST MUTATION CHECK: PASSED (every injected bug was caught) ===" || { echo "=== LBIST MUTATION CHECK: FAILED ==="; exit 1; }
