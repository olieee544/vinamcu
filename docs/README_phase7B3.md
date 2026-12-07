# Phase 7B-3 -- LBIST engine integrated into the chip

7A gave the engine, 7B-1 measured pseudo-random coverage, 7B-2 added 128 observation points. 7B-3 puts the engine **in the chip** around the 32-chain core and proves,
on the gate-level netlist, that a tester using only chip pins gets the signature the independent model predicts.
Everything below was run in the AI sandbox (Yosys 0.71, Verilator 5.49, Python); iverilog and the real liberty are NOT available there, so the user flow (4-state, PDK models) is a separate script.

## 1. Architecture (`rtl/chip/vinamcu_chip_lbist.v`, `rtl/lbist/lbist_chip_ctrl.v`)
```
 ref_clk -> PLL -> OCC <- test_clk          lb_cfg_en / lb_si / lb_start (3 pins)         lb_so / lb_busy / lb_done / lb_pass (4 pins)
                    | clk_core                        |                                              ^
                    v                                 v                                              |
   +--------------------------------------  lbist_chip_ctrl  (OUTSIDE the core, like the EDT logic) ---------------------------+
   |  152-bit configuration / result shift register [seed 64 | npat 24 | golden 32 | signature 32]                             |
   |  lbist_engine: PRPG(64, x^64+x^63+x^61+x^60+1) -> phase shifter -> 32 chain inputs ; 32 chain outputs -> MISR(32) ; sequencer |
   +--------------- scan_en ----------------- chain_in[31:0] -------------- chain_out[31:0] ---------------------------------------+
                      |                              |                            ^
                      v                              v                            |
                 vinamcu_top (core netlist syn/vinamcu_top.dft32tp.v): 32 sys chains of 132/133 cells, rtc (2) and tck (1) chains unused
```
* **The engine is outside the core** so its flops are never on the chains it drives (nothing overwrites the PRPG / MISR while shifting). 342 flops, all with asynchronous reset/set.
* **Clock**: clk_core = test_clk through the existing OCC (atspeed_en tied 0, so the OCC passes test_clk in test mode); the engine drives scan_en itself (core + OCC). Stuck-at LBIST only.
* **Pins**: 7, the same count as the EDT variant (scan_en + edt_in + edt_out). **Session** = (npat+1) x 133 + npat + 2 test_clk cycles, exactly.
* **Test protocol** (test_mode = 1): pulse por_n and trst_n low (all 317 rtc / tck flops have an asynchronous reset or set), then por_n = trst_n = 1, hold rtc_clk = tck = 0 and the quiet inputs
  (wkup 0, uart_rx 1, i2c 1); shift the 152-bit word in with lb_cfg_en; lb_start for one cycle; wait for lb_done; lb_pass = (signature == golden). The same shift reads out seed | npat | golden | measured signature.
* Mission mode (test_mode = 0): lb_start and lb_cfg_en are ignored (checked).

## 2. A real bug found by the full-chip test (fixed)
The 7A bench cannot see the controller (it has no configuration register). The first full-chip run failed 3 of 17 checks. Cause, traced with hierarchical peeks: the first version loaded the signature
into the register one clock AFTER `lb_done` rose, and gave that load priority over the shift. A tester that starts shifting in the very next clock after `lb_done` lost its first shift edge, the
configuration came out shifted by one bit and the next session ran with the wrong seed / npat. Proof that it was the controller and not the engine: the measured signature was **exactly the model's signature
shifted right by one bit** (0x3bbc0956 = 0x777812ad >> 1), i.e. engine, chains and model agreed; only the read-back was off.
Fix: the signature is captured in the engine's FIN state (the clock edge on which `lb_done` rises; busy = 1 there, so no shift can collide). After the fix 19/19 pass. The same bug is re-injected by
`92_lbist_chip_mutation.sh` (mutation 4) and the bench catches it.

## 3. Verification (sandbox)
| Check | Result |
|---|---|
| Independent golden signature: ATPG bench of the SAME netlist (`atpg32tp`, built by `18_atpg_model.sh`) as capture function + python PRPG / shifting / MISR (`89_lbist_chip_model.py`) | seed A: 0x777812ad, seed B: 0xe67a0081 (16 patterns); 0x64132d8d, 0xc62e4bcb (64 patterns) |
| Gate-level full-chip simulation (`90_lbist_chip_vl.sh`, Verilator, 2-state, chip pins only): 32-chain core netlist + RTL wrapper | **signatures identical to the model for both seeds, 16 and 64 patterns; 19/19 checks**; session length exactly 2279 / 8711 clocks |
| Same with the SYNTHESISED wrapper netlist (87_lbist_chip_synth.sh output) | 19/19, identical signatures |
| Power-up independence: every flip-flop without reset starts at 0 (INIT=0) or at 1 (INIT=1) | identical signatures. **Not a proof of X-freedom** (2-state): the 4-state proof is the iverilog run on your machine (section 5) |
| Structural X-freedom argument | every sys scan cell is loaded by the PRPG before the first capture (phase 0 is masked in the MISR); all 317 rtc / tck flops and all 342 engine flops have an asynchronous reset or set; the 5 macros are bypassed by the X-bound muxes in test mode (X-source DRC: macros=5, 0 violations); primary inputs are held |
| Session B after session A (no reset, garbage in every flop) == session B on a freshly reset chip | equal |
| Behaviour | seed 0 / npat 0 -> done at once, nothing runs; configuration shifting and start pulses while busy are ignored; golden = signature -> pass, one flipped bit -> fail |
| Mutation (`92_lbist_chip_mutation.sh`) | see `docs/sandbox_reference/p7b3_mutation.log` |

## 4. Limits (stated)
* The behavioural PLL (`rtl/chip/vinamcu_pll.v`) is simulated as is; in test mode its output is not used (clk_core = test_clk), so the PLL is not exercised by LBIST.
* Not verified: iverilog + PDK cell models, 4-state X behaviour, LEC of the final DFT netlist against the pre-scan netlist (`17_lec_dft.sh`, 35+ min on your machine), timing of the LBIST paths.
* Stuck-at only: no at-speed LBIST (would need the OCC pulse train as capture and a launch-capture protocol).
* rtc / tck / PO / macro faults are not observed by LBIST (the class-A limit of 7B-1 stays).
* LBIST overwrites every flop of the 32 sys chains: reset the chip (por_n) after a session before returning to mission mode.

## 5. User flow
`scripts/91_lbist_chip_sim.sh` runs the SAME testbench `tb/tb_chip_lbist.v` with iverilog, the PDK cell models and **no initialisation of the flip-flops** (unlike `10_gl_sim.sh`), compares the signatures with the
bench model, and checks that they contain no X. See `run_phase7c.sh` stage `sig`.
