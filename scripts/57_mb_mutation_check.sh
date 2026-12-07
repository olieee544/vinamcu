#!/usr/bin/env bash
# Phase 6B bench sensitivity: inject one deliberate bug at a time into a COPY of the 6B RTL and require the bench to FAIL.
#   bash scripts/57_mb_mutation_check.sh [mutation numbers...]      (each mutation = one full CXXRTL build, ~2 min)
cd "$(dirname "$0")/.."
ROOT=$(pwd); WORK=${WORK:-/tmp/mb_mut}; mkdir -p "$WORK"
declare -A DESC FILE FROM TO
DESC[1]="spare-row priority: lowest k wins instead of highest";          FILE[1]=rtl/mem/ahb_sram_mb.v
FROM[1]='if (rep_row_v[k] && l_a == rep_row_a[k*10 +: 10])';             TO[1]='if (!rhit && rep_row_v[k] && l_a == rep_row_a[k*10 +: 10])'
DESC[2]="column repair read index off by one bit";                      FILE[2]=rtl/mem/ahb_sram_mb.v
FROM[2]='q_m[rep_col_i[k*5 +: 5]] = cb[k];';                            TO[2]='q_m[rep_col_i[k*5 +: 5] ^ 5'"'"'d1] = cb[k];'
DESC[3]="BIRA cannot use the last free spare row";                      FILE[3]=rtl/mbist/mbist_bira.v
FROM[3]='(r_cnt <= free_rows)';                                         TO[3]='(r_cnt < free_rows)'
DESC[4]="START accepted without the 0xA5 key (APB)";                    FILE[4]=rtl/mbist/mbist_subsys.v
FROM[4]='PWDATA[0] & key_ok & ~busy & ~test_mode;';                     TO[4]='PWDATA[0] & ~busy & ~test_mode;'
DESC[5]="JTAG start accepted with any key";                             FILE[5]=rtl/mbist/mbist_tdr_aon.v
FROM[5]="if (ctl_sh[0] && ctl_sh[31:24] == 8'hA5)";                     TO[5]="if (ctl_sh[0])"
DESC[6]="REPAIRED flag never set";                                      FILE[6]=rtl/mbist/mbist_subsys.v
FROM[6]='repaired_r <= rep_applied;';                                   TO[6]="repaired_r <= 1'b0;"
LIST=${@:-1 2 3 4 5 6}; ALLOK=1
for m in $LIST; do
  D=$WORK/m$m; rm -rf $D; mkdir -p $D/build_mbist $D/reports; cp -r rtl scripts tb $D/
  python3 -c 'import sys; f,a,b=sys.argv[1:4]; t=open(f).read(); open(f,"w").write(t.replace(a,b,1))' "$D/${FILE[$m]}" "${FROM[$m]}" "${TO[$m]}"
  if cmp -s $ROOT/${FILE[$m]} $D/${FILE[$m]}; then echo "[57] M$m: mutation did not apply (pattern not found)"; ALLOK=0; continue; fi
  (cd $D && bash scripts/54_mb_build.sh > build.log 2>&1 && python3 scripts/61_mb_gen_vectors.py 12 7 build_mbist/rv.txt > /dev/null && ./build_mbist/mb_sim build_mbist/rv.txt > run.log 2>&1)
  if grep -q "SUBSYSTEM TEST: FAILED" $D/run.log; then echo "[57] M$m CAUGHT ($(grep -c 'FAIL\]' $D/run.log) failing checks): ${DESC[$m]}"
  else echo "[57] M$m NOT CAUGHT: ${DESC[$m]}"; ALLOK=0; fi
done
[ $ALLOK = 1 ] && echo "=== MBIST 6B MUTATION CHECK: PASSED (every injected bug was caught) ===" || { echo "=== MBIST 6B MUTATION CHECK: FAILED ==="; exit 1; }
