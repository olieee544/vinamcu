// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_edt.h for the primary calling header

#include "Vtb_edt__pch.h"

VlCoroutine Vtb_edt___024root___eval_initial__TOP__Vtiming__0(Vtb_edt___024root* vlSelf);
VlCoroutine Vtb_edt___024root___eval_initial__TOP__Vtiming__1(Vtb_edt___024root* vlSelf);
VlCoroutine Vtb_edt___024root___eval_initial__TOP__Vtiming__2(Vtb_edt___024root* vlSelf);

void Vtb_edt___024root___eval_initial(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_initial\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__gpio_in = 0U;
    vlSelfRef.tb_edt__DOT__edt_in = 0U;
    vlSelfRef.tb_edt__DOT__scan_in_rtc = 0U;
    vlSelfRef.tb_edt__DOT__scan_in_tck = 0U;
    vlSelfRef.tb_edt__DOT__pll_lock = 0U;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__n = 0U;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__t_last = -1.0;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__period = 0.0;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__half = 0.0;
    Vtb_edt___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtb_edt___024root___eval_initial__TOP__Vtiming__1(vlSelf);
    Vtb_edt___024root___eval_initial__TOP__Vtiming__2(vlSelf);
}

VlCoroutine Vtb_edt___024root___eval_initial__TOP__Vtiming__0(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    SData/*13:0*/ tb_edt__DOT__dm;
    tb_edt__DOT__dm = 0;
    IData/*31:0*/ tb_edt__DOT__p;
    tb_edt__DOT__p = 0;
    IData/*31:0*/ __Vtask_tb_edt__DOT__shift_cycle__0__pp;
    __Vtask_tb_edt__DOT__shift_cycle__0__pp = 0;
    IData/*31:0*/ __Vtask_tb_edt__DOT__shift_cycle__0__uu;
    __Vtask_tb_edt__DOT__shift_cycle__0__uu = 0;
    IData/*31:0*/ __Vtask_tb_edt__DOT__shift_cycle__0__cmp;
    __Vtask_tb_edt__DOT__shift_cycle__0__cmp = 0;
    IData/*31:0*/ __Vtask_tb_edt__DOT__apply_pi__2__pp;
    __Vtask_tb_edt__DOT__apply_pi__2__pp = 0;
    IData/*31:0*/ __Vtask_tb_edt__DOT__check_po__3__pp;
    __Vtask_tb_edt__DOT__check_po__3__pp = 0;
    // Body
    VL_READMEM_N(false, 28, 91, 0, "edt/toy/data/tb_x.mem"s
                 ,  &(vlSelfRef.tb_edt__DOT__x_m), 0U
                 , 0x0000005aU);
    VL_READMEM_N(false, 6, 91, 0, "edt/toy/data/tb_pi.mem"s
                 ,  &(vlSelfRef.tb_edt__DOT__pi_m), 0U
                 , 0x0000005aU);
    VL_READMEM_N(false, 14, 91, 0, "edt/toy/data/tb_dl.mem"s
                 ,  &(vlSelfRef.tb_edt__DOT__dl_m), 0U
                 , 0x0000005aU);
    VL_READMEM_N(false, 24, 91, 0, "edt/toy/data/tb_eo.mem"s
                 ,  &(vlSelfRef.tb_edt__DOT__eo_m), 0U
                 , 0x0000005aU);
    VL_READMEM_N(false, 14, 91, 0, "edt/toy/data/tb_do.mem"s
                 ,  &(vlSelfRef.tb_edt__DOT__do_m), 0U
                 , 0x0000005aU);
    VL_READMEM_N(false, 4, 91, 0, "edt/toy/data/tb_po.mem"s
                 ,  &(vlSelfRef.tb_edt__DOT__po_m), 0U
                 , 0x0000005aU);
    VL_READMEM_N(false, 14, 1, 0, "edt/toy/data/tb_dm.mem"s
                 ,  &(vlSelfRef.tb_edt__DOT__dm_m), 0
                 , ~0ULL);
    tb_edt__DOT__dm = vlSelfRef.tb_edt__DOT__dm_m[0U];
    co_await vlSelfRef.__VdlySched.delay(0x0000000000030d40ULL, 
                                         nullptr, "edt/toy/tb_edt.v", 
                                         89);
    while ((1U & (~ (IData)(vlSelfRef.tb_edt__DOT__pll_lock)))) {
        co_await vlSelfRef.__VtrigSched_h7ee32cf3__0.trigger(1U, 
                                                             nullptr, 
                                                             "@( tb_edt.pll_lock)", 
                                                             "edt/toy/tb_edt.v", 
                                                             90);
    }
    co_await vlSelfRef.__VdlySched.delay(0x0000000000030d40ULL, 
                                         nullptr, "edt/toy/tb_edt.v", 
                                         90);
    VL_WRITEF_NX("[edt] PLL locked at %0t ns; 91 patterns, T=14 shift cycles/pattern, EDT 2 in / 4 out\n",0,
                 64,VL_TIME_UNITED_Q(1000),-9);
    vlSelfRef.tb_edt__DOT__se = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x0000000000061a80ULL, 
                                         nullptr, "edt/toy/tb_edt.v", 
                                         92);
    vlSelfRef.tb_edt__DOT__tclk = 1U;
    co_await vlSelfRef.__VdlySched.delay(0x000000000000c350ULL, 
                                         nullptr, "edt/toy/tb_edt.v", 
                                         92);
    vlSelfRef.tb_edt__DOT__tclk = 0U;
    co_await vlSelfRef.__VdlySched.delay(0x000000000000c350ULL, 
                                         nullptr, "edt/toy/tb_edt.v", 
                                         92);
    tb_edt__DOT__p = 0U;
    while (VL_GTES_III(32, 0x0000005bU, tb_edt__DOT__p)) {
        vlSelfRef.tb_edt__DOT__se = 1U;
        co_await vlSelfRef.__VdlySched.delay(0x00000000000186a0ULL, 
                                             nullptr, 
                                             "edt/toy/tb_edt.v", 
                                             94);
        if (VL_LTS_III(32, 0U, tb_edt__DOT__p)) {
            if ((0x5aU >= (0x0000007fU & (tb_edt__DOT__p 
                                          - (IData)(1U))))) {
                vlSelfRef.tb_edt__DOT__eoc = vlSelfRef.tb_edt__DOT__eo_m
                    [(0x0000007fU & (tb_edt__DOT__p 
                                     - (IData)(1U)))];
                vlSelfRef.tb_edt__DOT__doc = vlSelfRef.tb_edt__DOT__do_m
                    [(0x0000007fU & (tb_edt__DOT__p 
                                     - (IData)(1U)))];
            } else {
                vlSelfRef.tb_edt__DOT__eoc = 0U;
                vlSelfRef.tb_edt__DOT__doc = 0U;
            }
        }
        vlSelfRef.tb_edt__DOT__u = 0U;
        if (VL_GTS_III(32, 0x0000005bU, tb_edt__DOT__p)) {
            if ((0x5aU >= (0x0000007fU & tb_edt__DOT__p))) {
                vlSelfRef.tb_edt__DOT__xc = vlSelfRef.tb_edt__DOT__x_m
                    [(0x0000007fU & tb_edt__DOT__p)];
                vlSelfRef.tb_edt__DOT__dlc = vlSelfRef.tb_edt__DOT__dl_m
                    [(0x0000007fU & tb_edt__DOT__p)];
            } else {
                vlSelfRef.tb_edt__DOT__xc = 0U;
                vlSelfRef.tb_edt__DOT__dlc = 0U;
            }
        } else {
            vlSelfRef.tb_edt__DOT__xc = 0U;
            vlSelfRef.tb_edt__DOT__dlc = 0U;
        }
        while (VL_GTS_III(32, 0x0000000eU, vlSelfRef.tb_edt__DOT__u)) {
            __Vtask_tb_edt__DOT__shift_cycle__0__cmp 
                = VL_LTS_III(32, 0U, tb_edt__DOT__p);
            __Vtask_tb_edt__DOT__shift_cycle__0__uu 
                = vlSelfRef.tb_edt__DOT__u;
            __Vtask_tb_edt__DOT__shift_cycle__0__pp 
                = tb_edt__DOT__p;
            vlSelfRef.tb_edt__DOT__edt_in = ((2U & (IData)(vlSelfRef.tb_edt__DOT__edt_in)) 
                                             | (VL_GTS_III(32, 0x0000005bU, __Vtask_tb_edt__DOT__shift_cycle__0__pp) 
                                                & ((0x1bU 
                                                    >= 
                                                    (0x0000001fU 
                                                     & __Vtask_tb_edt__DOT__shift_cycle__0__uu)) 
                                                   && (1U 
                                                       & (vlSelfRef.tb_edt__DOT__xc 
                                                          >> 
                                                          (0x0000001fU 
                                                           & __Vtask_tb_edt__DOT__shift_cycle__0__uu))))));
            vlSelfRef.tb_edt__DOT__edt_in = ((1U & (IData)(vlSelfRef.tb_edt__DOT__edt_in)) 
                                             | ((VL_GTS_III(32, 0x0000005bU, __Vtask_tb_edt__DOT__shift_cycle__0__pp) 
                                                 & ((0x1bU 
                                                     >= 
                                                     (0x0000001fU 
                                                      & ((IData)(0x0eU) 
                                                         + __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                                    && (1U 
                                                        & (vlSelfRef.tb_edt__DOT__xc 
                                                           >> 
                                                           (0x0000001fU 
                                                            & ((IData)(0x0eU) 
                                                               + __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))) 
                                                << 1U));
            vlSelfRef.tb_edt__DOT__scan_in_rtc = ((2U 
                                                   & (IData)(vlSelfRef.tb_edt__DOT__scan_in_rtc)) 
                                                  | ((VL_GTS_III(32, 0x0000005bU, __Vtask_tb_edt__DOT__shift_cycle__0__pp) 
                                                      & VL_GTS_III(32, 5U, 
                                                                   ((IData)(0x0000000dU) 
                                                                    - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                                     & ((0x0dU 
                                                         >= 
                                                         (0x0000000fU 
                                                          & ((IData)(0x0dU) 
                                                             - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                                        && (1U 
                                                            & ((IData)(vlSelfRef.tb_edt__DOT__dlc) 
                                                               >> 
                                                               (0x0000000fU 
                                                                & ((IData)(0x0dU) 
                                                                   - __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))));
            if ((((0U != __Vtask_tb_edt__DOT__shift_cycle__0__cmp) 
                  & VL_GTS_III(32, 5U, __Vtask_tb_edt__DOT__shift_cycle__0__uu)) 
                 & (~ ((0x0dU >= (0x0000000fU & ((IData)(4U) 
                                                 - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                       && (1U & ((IData)(tb_edt__DOT__dm) 
                                 >> (0x0000000fU & 
                                     ((IData)(4U) - __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))))) {
                vlSelfRef.tb_edt__DOT__chk_do = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__chk_do);
                if (((1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                            >> 4U)) != ((0x0dU >= (0x0000000fU 
                                                   & ((IData)(4U) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                        && (1U & ((IData)(vlSelfRef.tb_edt__DOT__doc) 
                                                  >> 
                                                  (0x0000000fU 
                                                   & ((IData)(4U) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))))))) {
                    vlSelfRef.tb_edt__DOT__err_do = 
                        ((IData)(1U) + vlSelfRef.tb_edt__DOT__err_do);
                    if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_do)))) {
                        VL_WRITEF_NX("[edt] pattern %0d chain rtc0 u=%0d: got %b exp %b\n",0,
                                     32,(__Vtask_tb_edt__DOT__shift_cycle__0__pp 
                                         - (IData)(1U)),
                                     32,__Vtask_tb_edt__DOT__shift_cycle__0__uu,
                                     1,(1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                                              >> 4U)),
                                     1,((0x0dU >= (0x0000000fU 
                                                   & ((IData)(4U) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                        && (1U & ((IData)(vlSelfRef.tb_edt__DOT__doc) 
                                                  >> 
                                                  (0x0000000fU 
                                                   & ((IData)(4U) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))))));
                    }
                }
            }
            vlSelfRef.tb_edt__DOT__scan_in_rtc = ((1U 
                                                   & (IData)(vlSelfRef.tb_edt__DOT__scan_in_rtc)) 
                                                  | (((VL_GTS_III(32, 0x0000005bU, __Vtask_tb_edt__DOT__shift_cycle__0__pp) 
                                                       & VL_GTS_III(32, 4U, 
                                                                    ((IData)(0x0000000dU) 
                                                                     - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                                      & ((0x0dU 
                                                          >= 
                                                          (0x0000000fU 
                                                           & ((IData)(2U) 
                                                              - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                                         && (1U 
                                                             & ((IData)(vlSelfRef.tb_edt__DOT__dlc) 
                                                                >> 
                                                                (0x0000000fU 
                                                                 & ((IData)(2U) 
                                                                    - __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))) 
                                                     << 1U));
            if ((((0U != __Vtask_tb_edt__DOT__shift_cycle__0__cmp) 
                  & VL_GTS_III(32, 4U, __Vtask_tb_edt__DOT__shift_cycle__0__uu)) 
                 & (~ ((0x0dU >= (0x0000000fU & ((IData)(8U) 
                                                 - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                       && (1U & ((IData)(tb_edt__DOT__dm) 
                                 >> (0x0000000fU & 
                                     ((IData)(8U) - __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))))) {
                vlSelfRef.tb_edt__DOT__chk_do = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__chk_do);
                if (((1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                            >> 3U)) != ((0x0dU >= (0x0000000fU 
                                                   & ((IData)(8U) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                        && (1U & ((IData)(vlSelfRef.tb_edt__DOT__doc) 
                                                  >> 
                                                  (0x0000000fU 
                                                   & ((IData)(8U) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))))))) {
                    vlSelfRef.tb_edt__DOT__err_do = 
                        ((IData)(1U) + vlSelfRef.tb_edt__DOT__err_do);
                    if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_do)))) {
                        VL_WRITEF_NX("[edt] pattern %0d chain rtc1 u=%0d: got %b exp %b\n",0,
                                     32,(__Vtask_tb_edt__DOT__shift_cycle__0__pp 
                                         - (IData)(1U)),
                                     32,__Vtask_tb_edt__DOT__shift_cycle__0__uu,
                                     1,(1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                                              >> 3U)),
                                     1,((0x0dU >= (0x0000000fU 
                                                   & ((IData)(8U) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                        && (1U & ((IData)(vlSelfRef.tb_edt__DOT__doc) 
                                                  >> 
                                                  (0x0000000fU 
                                                   & ((IData)(8U) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))))));
                    }
                }
            }
            vlSelfRef.tb_edt__DOT__scan_in_tck = ((
                                                   VL_GTS_III(32, 0x0000005bU, __Vtask_tb_edt__DOT__shift_cycle__0__pp) 
                                                   & VL_GTS_III(32, 5U, 
                                                                ((IData)(0x0000000dU) 
                                                                 - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                                  & ((0x0dU 
                                                      >= 
                                                      (0x0000000fU 
                                                       & ((IData)(6U) 
                                                          - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                                     && (1U 
                                                         & ((IData)(vlSelfRef.tb_edt__DOT__dlc) 
                                                            >> 
                                                            (0x0000000fU 
                                                             & ((IData)(6U) 
                                                                - __Vtask_tb_edt__DOT__shift_cycle__0__uu))))));
            if ((((0U != __Vtask_tb_edt__DOT__shift_cycle__0__cmp) 
                  & VL_GTS_III(32, 5U, __Vtask_tb_edt__DOT__shift_cycle__0__uu)) 
                 & (~ ((0x0dU >= (0x0000000fU & ((IData)(0x0dU) 
                                                 - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                       && (1U & ((IData)(tb_edt__DOT__dm) 
                                 >> (0x0000000fU & 
                                     ((IData)(0x0dU) 
                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))))) {
                vlSelfRef.tb_edt__DOT__chk_do = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__chk_do);
                if (((1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                            >> 4U)) != ((0x0dU >= (0x0000000fU 
                                                   & ((IData)(0x0dU) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                        && (1U & ((IData)(vlSelfRef.tb_edt__DOT__doc) 
                                                  >> 
                                                  (0x0000000fU 
                                                   & ((IData)(0x0dU) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))))))) {
                    vlSelfRef.tb_edt__DOT__err_do = 
                        ((IData)(1U) + vlSelfRef.tb_edt__DOT__err_do);
                    if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_do)))) {
                        VL_WRITEF_NX("[edt] pattern %0d chain tck0 u=%0d: got %b exp %b\n",0,
                                     32,(__Vtask_tb_edt__DOT__shift_cycle__0__pp 
                                         - (IData)(1U)),
                                     32,__Vtask_tb_edt__DOT__shift_cycle__0__uu,
                                     1,(1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                                              >> 4U)),
                                     1,((0x0dU >= (0x0000000fU 
                                                   & ((IData)(0x0dU) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                        && (1U & ((IData)(vlSelfRef.tb_edt__DOT__doc) 
                                                  >> 
                                                  (0x0000000fU 
                                                   & ((IData)(0x0dU) 
                                                      - __Vtask_tb_edt__DOT__shift_cycle__0__uu))))));
                    }
                }
            }
            if (((0U != __Vtask_tb_edt__DOT__shift_cycle__0__cmp) 
                 & VL_GTS_III(32, 6U, __Vtask_tb_edt__DOT__shift_cycle__0__uu))) {
                vlSelfRef.tb_edt__DOT__chk_eo = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__chk_eo);
                if (((1U & (IData)(vlSelfRef.tb_edt__DOT__edt_out)) 
                     != ((0x17U >= (0x0000001fU & VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                         && (1U & (vlSelfRef.tb_edt__DOT__eoc 
                                   >> (0x0000001fU 
                                       & VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu))))))) {
                    vlSelfRef.tb_edt__DOT__err_eo = 
                        ((IData)(1U) + vlSelfRef.tb_edt__DOT__err_eo);
                    if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_eo)))) {
                        VL_WRITEF_NX("[edt] pattern %0d EDT out u=%0d k=0: got %b exp %b\n",0,
                                     32,(__Vtask_tb_edt__DOT__shift_cycle__0__pp 
                                         - (IData)(1U)),
                                     32,__Vtask_tb_edt__DOT__shift_cycle__0__uu,
                                     1,(1U & (IData)(vlSelfRef.tb_edt__DOT__edt_out)),
                                     1,((0x17U >= (0x0000001fU 
                                                   & VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu))) 
                                        && (1U & (vlSelfRef.tb_edt__DOT__eoc 
                                                  >> 
                                                  (0x0000001fU 
                                                   & VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu))))));
                    }
                }
                vlSelfRef.tb_edt__DOT__chk_eo = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__chk_eo);
                if (((1U & ((IData)(vlSelfRef.tb_edt__DOT__edt_out) 
                            >> 1U)) != ((0x17U >= (0x0000001fU 
                                                   & ((IData)(1U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))) 
                                        && (1U & (vlSelfRef.tb_edt__DOT__eoc 
                                                  >> 
                                                  (0x0000001fU 
                                                   & ((IData)(1U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))))) {
                    vlSelfRef.tb_edt__DOT__err_eo = 
                        ((IData)(1U) + vlSelfRef.tb_edt__DOT__err_eo);
                    if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_eo)))) {
                        VL_WRITEF_NX("[edt] pattern %0d EDT out u=%0d k=1: got %b exp %b\n",0,
                                     32,(__Vtask_tb_edt__DOT__shift_cycle__0__pp 
                                         - (IData)(1U)),
                                     32,__Vtask_tb_edt__DOT__shift_cycle__0__uu,
                                     1,(1U & ((IData)(vlSelfRef.tb_edt__DOT__edt_out) 
                                              >> 1U)),
                                     1,((0x17U >= (0x0000001fU 
                                                   & ((IData)(1U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))) 
                                        && (1U & (vlSelfRef.tb_edt__DOT__eoc 
                                                  >> 
                                                  (0x0000001fU 
                                                   & ((IData)(1U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))));
                    }
                }
                vlSelfRef.tb_edt__DOT__chk_eo = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__chk_eo);
                if (((1U & ((IData)(vlSelfRef.tb_edt__DOT__edt_out) 
                            >> 2U)) != ((0x17U >= (0x0000001fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))) 
                                        && (1U & (vlSelfRef.tb_edt__DOT__eoc 
                                                  >> 
                                                  (0x0000001fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))))) {
                    vlSelfRef.tb_edt__DOT__err_eo = 
                        ((IData)(1U) + vlSelfRef.tb_edt__DOT__err_eo);
                    if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_eo)))) {
                        VL_WRITEF_NX("[edt] pattern %0d EDT out u=%0d k=2: got %b exp %b\n",0,
                                     32,(__Vtask_tb_edt__DOT__shift_cycle__0__pp 
                                         - (IData)(1U)),
                                     32,__Vtask_tb_edt__DOT__shift_cycle__0__uu,
                                     1,(1U & ((IData)(vlSelfRef.tb_edt__DOT__edt_out) 
                                              >> 2U)),
                                     1,((0x17U >= (0x0000001fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))) 
                                        && (1U & (vlSelfRef.tb_edt__DOT__eoc 
                                                  >> 
                                                  (0x0000001fU 
                                                   & ((IData)(2U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))));
                    }
                }
                vlSelfRef.tb_edt__DOT__chk_eo = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__chk_eo);
                if (((1U & ((IData)(vlSelfRef.tb_edt__DOT__edt_out) 
                            >> 3U)) != ((0x17U >= (0x0000001fU 
                                                   & ((IData)(3U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))) 
                                        && (1U & (vlSelfRef.tb_edt__DOT__eoc 
                                                  >> 
                                                  (0x0000001fU 
                                                   & ((IData)(3U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))))) {
                    vlSelfRef.tb_edt__DOT__err_eo = 
                        ((IData)(1U) + vlSelfRef.tb_edt__DOT__err_eo);
                    if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_eo)))) {
                        VL_WRITEF_NX("[edt] pattern %0d EDT out u=%0d k=3: got %b exp %b\n",0,
                                     32,(__Vtask_tb_edt__DOT__shift_cycle__0__pp 
                                         - (IData)(1U)),
                                     32,__Vtask_tb_edt__DOT__shift_cycle__0__uu,
                                     1,(1U & ((IData)(vlSelfRef.tb_edt__DOT__edt_out) 
                                              >> 3U)),
                                     1,((0x17U >= (0x0000001fU 
                                                   & ((IData)(3U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))) 
                                        && (1U & (vlSelfRef.tb_edt__DOT__eoc 
                                                  >> 
                                                  (0x0000001fU 
                                                   & ((IData)(3U) 
                                                      + 
                                                      VL_MULS_III(32, (IData)(4U), __Vtask_tb_edt__DOT__shift_cycle__0__uu)))))));
                    }
                }
            }
            co_await vlSelfRef.__VdlySched.delay(0x0000000000002710ULL, 
                                                 nullptr, 
                                                 "edt/toy/tb_edt.v", 
                                                 70);
            vlSelfRef.tb_edt__DOT__tclk = 1U;
            vlSelfRef.tb_edt__DOT__rclk = 1U;
            vlSelfRef.tb_edt__DOT__jclk = 1U;
            co_await vlSelfRef.__VdlySched.delay(0x0000000000009c40ULL, 
                                                 nullptr, 
                                                 "edt/toy/tb_edt.v", 
                                                 70);
            vlSelfRef.tb_edt__DOT__tclk = 0U;
            vlSelfRef.tb_edt__DOT__rclk = 0U;
            vlSelfRef.tb_edt__DOT__jclk = 0U;
            co_await vlSelfRef.__VdlySched.delay(0x000000000000c350ULL, 
                                                 nullptr, 
                                                 "edt/toy/tb_edt.v", 
                                                 70);
            vlSelfRef.tb_edt__DOT__u = ((IData)(1U) 
                                        + vlSelfRef.tb_edt__DOT__u);
        }
        if (VL_GTS_III(32, 0x0000005bU, tb_edt__DOT__p)) {
            vlSelfRef.tb_edt__DOT__se = 0U;
            __Vtask_tb_edt__DOT__apply_pi__2__pp = tb_edt__DOT__p;
            vlSelfRef.tb_edt__DOT__gpio_in = ((0xfffeU 
                                               & (IData)(vlSelfRef.tb_edt__DOT__gpio_in)) 
                                              | ((0x5aU 
                                                  >= 
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp))
                                                  ? 
                                                 (1U 
                                                  & vlSelfRef.tb_edt__DOT__pi_m
                                                  [
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp)])
                                                  : 0U));
            vlSelfRef.tb_edt__DOT__gpio_in = ((0xfffdU 
                                               & (IData)(vlSelfRef.tb_edt__DOT__gpio_in)) 
                                              | ((0x5aU 
                                                  >= 
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp))
                                                  ? 
                                                 (2U 
                                                  & vlSelfRef.tb_edt__DOT__pi_m
                                                  [
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp)])
                                                  : 0U));
            vlSelfRef.tb_edt__DOT__gpio_in = ((0xfffbU 
                                               & (IData)(vlSelfRef.tb_edt__DOT__gpio_in)) 
                                              | ((0x5aU 
                                                  >= 
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp))
                                                  ? 
                                                 (4U 
                                                  & vlSelfRef.tb_edt__DOT__pi_m
                                                  [
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp)])
                                                  : 0U));
            vlSelfRef.tb_edt__DOT__gpio_in = ((0xfff7U 
                                               & (IData)(vlSelfRef.tb_edt__DOT__gpio_in)) 
                                              | ((0x5aU 
                                                  >= 
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp))
                                                  ? 
                                                 (8U 
                                                  & vlSelfRef.tb_edt__DOT__pi_m
                                                  [
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp)])
                                                  : 0U));
            vlSelfRef.tb_edt__DOT__gpio_in = ((0xffefU 
                                               & (IData)(vlSelfRef.tb_edt__DOT__gpio_in)) 
                                              | ((0x5aU 
                                                  >= 
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp))
                                                  ? 
                                                 (0x00000010U 
                                                  & vlSelfRef.tb_edt__DOT__pi_m
                                                  [
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp)])
                                                  : 0U));
            vlSelfRef.tb_edt__DOT__gpio_in = ((0xffdfU 
                                               & (IData)(vlSelfRef.tb_edt__DOT__gpio_in)) 
                                              | ((0x5aU 
                                                  >= 
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp))
                                                  ? 
                                                 (0x00000020U 
                                                  & vlSelfRef.tb_edt__DOT__pi_m
                                                  [
                                                  (0x0000007fU 
                                                   & __Vtask_tb_edt__DOT__apply_pi__2__pp)])
                                                  : 0U));
            co_await vlSelfRef.__VdlySched.delay(0x0000000000061a80ULL, 
                                                 nullptr, 
                                                 "edt/toy/tb_edt.v", 
                                                 99);
            __Vtask_tb_edt__DOT__check_po__3__pp = tb_edt__DOT__p;
            vlSelfRef.tb_edt__DOT__chk_po = ((IData)(1U) 
                                             + vlSelfRef.tb_edt__DOT__chk_po);
            if (((1U & (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614)) 
                          << 3U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0)) 
                                    << 2U)) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                                                 ^ 
                                                 ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                                                  ^ 
                                                  ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280) 
                                                   ^ 
                                                   (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
                                                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219))))) 
                                                << 1U) 
                                               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638)))) 
                 != ((0x5aU >= (0x0000007fU & __Vtask_tb_edt__DOT__check_po__3__pp))
                      ? (1U & vlSelfRef.tb_edt__DOT__po_m
                         [(0x0000007fU & __Vtask_tb_edt__DOT__check_po__3__pp)])
                      : 0U))) {
                vlSelfRef.tb_edt__DOT__err_po = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__err_po);
                if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_po)))) {
                    VL_WRITEF_NX("[edt] pattern %0d PO gpio_out[0]: got %b exp %b\n",0,
                                 32,__Vtask_tb_edt__DOT__check_po__3__pp,
                                 1,(1U & (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                                             ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614)) 
                                            << 3U) 
                                           | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0)) 
                                              << 2U)) 
                                          | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                                               ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                                                  ^ 
                                                  ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280) 
                                                   ^ 
                                                   (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
                                                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219))))) 
                                              << 1U) 
                                             | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638)))),
                                 1,((0x5aU >= (0x0000007fU 
                                               & __Vtask_tb_edt__DOT__check_po__3__pp))
                                     ? (1U & vlSelfRef.tb_edt__DOT__po_m
                                        [(0x0000007fU 
                                          & __Vtask_tb_edt__DOT__check_po__3__pp)])
                                     : 0U));
                }
            }
            vlSelfRef.tb_edt__DOT__chk_po = ((IData)(1U) 
                                             + vlSelfRef.tb_edt__DOT__chk_po);
            if (((1U & ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614)) 
                           << 3U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0)) 
                                     << 2U)) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                                                  ^ 
                                                  ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280) 
                                                    ^ 
                                                    (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3) 
                                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
                                                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219))))) 
                                                 << 1U) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638))) 
                        >> 1U)) != (1U & (((0x5aU >= 
                                            (0x0000007fU 
                                             & __Vtask_tb_edt__DOT__check_po__3__pp))
                                            ? vlSelfRef.tb_edt__DOT__po_m
                                           [(0x0000007fU 
                                             & __Vtask_tb_edt__DOT__check_po__3__pp)]
                                            : 0U) >> 1U)))) {
                vlSelfRef.tb_edt__DOT__err_po = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__err_po);
                if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_po)))) {
                    VL_WRITEF_NX("[edt] pattern %0d PO gpio_out[1]: got %b exp %b\n",0,
                                 32,__Vtask_tb_edt__DOT__check_po__3__pp,
                                 1,(1U & ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                                              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614)) 
                                             << 3U) 
                                            | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0)) 
                                               << 2U)) 
                                           | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280) 
                                                    ^ 
                                                    (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3) 
                                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
                                                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219))))) 
                                               << 1U) 
                                              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638))) 
                                          >> 1U)),1,
                                 (1U & (((0x5aU >= 
                                          (0x0000007fU 
                                           & __Vtask_tb_edt__DOT__check_po__3__pp))
                                          ? vlSelfRef.tb_edt__DOT__po_m
                                         [(0x0000007fU 
                                           & __Vtask_tb_edt__DOT__check_po__3__pp)]
                                          : 0U) >> 1U)));
                }
            }
            vlSelfRef.tb_edt__DOT__chk_po = ((IData)(1U) 
                                             + vlSelfRef.tb_edt__DOT__chk_po);
            if (((1U & ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614)) 
                           << 3U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0)) 
                                     << 2U)) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                                                  ^ 
                                                  ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280) 
                                                    ^ 
                                                    (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3) 
                                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
                                                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219))))) 
                                                 << 1U) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638))) 
                        >> 2U)) != (1U & (((0x5aU >= 
                                            (0x0000007fU 
                                             & __Vtask_tb_edt__DOT__check_po__3__pp))
                                            ? vlSelfRef.tb_edt__DOT__po_m
                                           [(0x0000007fU 
                                             & __Vtask_tb_edt__DOT__check_po__3__pp)]
                                            : 0U) >> 2U)))) {
                vlSelfRef.tb_edt__DOT__err_po = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__err_po);
                if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_po)))) {
                    VL_WRITEF_NX("[edt] pattern %0d PO gpio_out[2]: got %b exp %b\n",0,
                                 32,__Vtask_tb_edt__DOT__check_po__3__pp,
                                 1,(1U & ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                                              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614)) 
                                             << 3U) 
                                            | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0)) 
                                               << 2U)) 
                                           | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280) 
                                                    ^ 
                                                    (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3) 
                                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
                                                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219))))) 
                                               << 1U) 
                                              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638))) 
                                          >> 2U)),1,
                                 (1U & (((0x5aU >= 
                                          (0x0000007fU 
                                           & __Vtask_tb_edt__DOT__check_po__3__pp))
                                          ? vlSelfRef.tb_edt__DOT__po_m
                                         [(0x0000007fU 
                                           & __Vtask_tb_edt__DOT__check_po__3__pp)]
                                          : 0U) >> 2U)));
                }
            }
            vlSelfRef.tb_edt__DOT__chk_po = ((IData)(1U) 
                                             + vlSelfRef.tb_edt__DOT__chk_po);
            if (((1U & ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614)) 
                           << 3U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0)) 
                                     << 2U)) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                                                  ^ 
                                                  ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280) 
                                                    ^ 
                                                    (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3) 
                                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
                                                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219))))) 
                                                 << 1U) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638))) 
                        >> 3U)) != (1U & (((0x5aU >= 
                                            (0x0000007fU 
                                             & __Vtask_tb_edt__DOT__check_po__3__pp))
                                            ? vlSelfRef.tb_edt__DOT__po_m
                                           [(0x0000007fU 
                                             & __Vtask_tb_edt__DOT__check_po__3__pp)]
                                            : 0U) >> 3U)))) {
                vlSelfRef.tb_edt__DOT__err_po = ((IData)(1U) 
                                                 + vlSelfRef.tb_edt__DOT__err_po);
                if (VL_UNLIKELY((VL_GTES_III(32, 8U, vlSelfRef.tb_edt__DOT__err_po)))) {
                    VL_WRITEF_NX("[edt] pattern %0d PO gpio_out[3]: got %b exp %b\n",0,
                                 32,__Vtask_tb_edt__DOT__check_po__3__pp,
                                 1,(1U & ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                                              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614)) 
                                             << 3U) 
                                            | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0)) 
                                               << 2U)) 
                                           | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280) 
                                                    ^ 
                                                    (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3) 
                                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
                                                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219))))) 
                                               << 1U) 
                                              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638))) 
                                          >> 3U)),1,
                                 (1U & (((0x5aU >= 
                                          (0x0000007fU 
                                           & __Vtask_tb_edt__DOT__check_po__3__pp))
                                          ? vlSelfRef.tb_edt__DOT__po_m
                                         [(0x0000007fU 
                                           & __Vtask_tb_edt__DOT__check_po__3__pp)]
                                          : 0U) >> 3U)));
                }
            }
            vlSelfRef.tb_edt__DOT__npulse = 0U;
            vlSelfRef.tb_edt__DOT__in_cap = 1U;
            vlSelfRef.tb_edt__DOT__tclk = 1U;
            vlSelfRef.tb_edt__DOT__rclk = 1U;
            vlSelfRef.tb_edt__DOT__jclk = 1U;
            co_await vlSelfRef.__VdlySched.delay(0x000000000003d090ULL, 
                                                 nullptr, 
                                                 "edt/toy/tb_edt.v", 
                                                 101);
            vlSelfRef.tb_edt__DOT__tclk = 0U;
            vlSelfRef.tb_edt__DOT__rclk = 0U;
            vlSelfRef.tb_edt__DOT__jclk = 0U;
            co_await vlSelfRef.__VdlySched.delay(0x000000000003d090ULL, 
                                                 nullptr, 
                                                 "edt/toy/tb_edt.v", 
                                                 101);
            vlSelfRef.tb_edt__DOT__in_cap = 0U;
            if ((1U != vlSelfRef.tb_edt__DOT__npulse)) {
                vlSelfRef.tb_edt__DOT__err_clk = ((IData)(1U) 
                                                  + vlSelfRef.tb_edt__DOT__err_clk);
                if (VL_UNLIKELY((VL_GTES_III(32, 5U, vlSelfRef.tb_edt__DOT__err_clk)))) {
                    VL_WRITEF_NX("[edt] pattern %0d: %0d core clock pulses in capture (exp 1)\n",0,
                                 32,tb_edt__DOT__p,
                                 32,vlSelfRef.tb_edt__DOT__npulse);
                }
            }
        }
        tb_edt__DOT__p = ((IData)(1U) + tb_edt__DOT__p);
    }
    VL_WRITEF_NX("[edt] patterns 91  EDT-out compares %0d (mismatch %0d)  direct-chain compares %0d (mismatch %0d)  PO compares %0d (mismatch %0d)  clock errors %0d\n",0,
                 32,vlSelfRef.tb_edt__DOT__chk_eo,32,
                 vlSelfRef.tb_edt__DOT__err_eo,32,vlSelfRef.tb_edt__DOT__chk_do,
                 32,vlSelfRef.tb_edt__DOT__err_do,32,
                 vlSelfRef.tb_edt__DOT__chk_po,32,vlSelfRef.tb_edt__DOT__err_po,
                 32,vlSelfRef.tb_edt__DOT__err_clk);
    if (((((0U == vlSelfRef.tb_edt__DOT__err_eo) & 
           (0U == vlSelfRef.tb_edt__DOT__err_do)) & 
          (0U == vlSelfRef.tb_edt__DOT__err_po)) & 
         (0U == vlSelfRef.tb_edt__DOT__err_clk))) {
        VL_WRITEF_NX("=== EDT PATTERN SIM (CHIP, OCC+EDT): PASSED ===\n",0);
    } else {
        VL_WRITEF_NX("=== EDT PATTERN SIM (CHIP, OCC+EDT): FAILED ===\n",0);
    }
    VL_FINISH_MT("edt/toy/tb_edt.v", 108, "");
    co_return;}

VlCoroutine Vtb_edt___024root___eval_initial__TOP__Vtiming__1(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x000000000003d090ULL, 
                                             nullptr, 
                                             "edt/toy/tb_edt.v", 
                                             5);
        vlSelfRef.tb_edt__DOT__ref_clk = (1U & (~ (IData)(vlSelfRef.tb_edt__DOT__ref_clk)));
    }
    co_return;}

VlCoroutine Vtb_edt___024root___eval_initial__TOP__Vtiming__2(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_initial__TOP__Vtiming__2\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VtrigSched_h795a10df__0.trigger(0U, 
                                                             nullptr, 
                                                             "@([event] tb_edt.dut.u_pll.tick)", 
                                                             "/home/oliee/VinaMCU_DFT/rtl/chip/vinamcu_pll.v", 
                                                             31);
        vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__gen__DOT__i = 0U;
        while (VL_GTS_III(32, 5U, vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__gen__DOT__i)) {
            co_await vlSelfRef.__VdlySched.delay(VL_RTOIROUND_Q_D(
                                                                  (1.00000000000000000e+03 
                                                                   * vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__half)), 
                                                 nullptr, 
                                                 "/home/oliee/VinaMCU_DFT/rtl/chip/vinamcu_pll.v", 
                                                 34);
            if (VL_GTS_III(32, 4U, vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__gen__DOT__i)) {
                co_await vlSelfRef.__VdlySched.delay(
                                                     VL_RTOIROUND_Q_D(
                                                                      (1.00000000000000000e+03 
                                                                       * vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__half)), 
                                                     nullptr, 
                                                     "/home/oliee/VinaMCU_DFT/rtl/chip/vinamcu_pll.v", 
                                                     35);
            }
            vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__gen__DOT__i 
                = ((IData)(1U) + vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__gen__DOT__i);
        }
    }
    co_return;}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_edt___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

void Vtb_edt___024root___eval_triggers__act(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_triggers__act\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                    ((vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__tick.isFired() 
                                                      << 8U) 
                                                     | (((((((IData)(vlSelfRef.tb_edt__DOT__pll_lock) 
                                                             != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__pll_lock__0)) 
                                                            << 3U) 
                                                           | (vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                              << 2U)) 
                                                          | ((((IData)(vlSelfRef.tb_edt__DOT__jclk) 
                                                               ^ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__jclk__0)) 
                                                              << 1U) 
                                                             | ((IData)(vlSelfRef.tb_edt__DOT__jclk) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__jclk__0))))) 
                                                         << 4U) 
                                                        | (((((~ (IData)(vlSelfRef.tb_edt__DOT__jclk)) 
                                                              & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__jclk__0)) 
                                                             << 3U) 
                                                            | (((IData)(vlSelfRef.tb_edt__DOT__rclk) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__rclk__0))) 
                                                               << 2U)) 
                                                           | ((((IData)(vlSelfRef.tb_edt__DOT__ref_clk) 
                                                                & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__ref_clk__0))) 
                                                               << 1U) 
                                                              | ((IData)(vlSelfRef.tb_edt__DOT__tclk) 
                                                                 & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__tclk__0)))))))));
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__tclk__0 
        = vlSelfRef.tb_edt__DOT__tclk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__ref_clk__0 
        = vlSelfRef.tb_edt__DOT__ref_clk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__rclk__0 
        = vlSelfRef.tb_edt__DOT__rclk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__jclk__0 
        = vlSelfRef.tb_edt__DOT__jclk;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__pll_lock__0 
        = vlSelfRef.tb_edt__DOT__pll_lock;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__tick.clearFired();
    if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.__VactDidInit)))))) {
        vlSelfRef.__VactDidInit = 1U;
        vlSelfRef.__VactTriggered[0U] = (0x0000000000000080ULL 
                                         | vlSelfRef.__VactTriggered
                                         [0U]);
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_edt___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
}

bool Vtb_edt___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___trigger_anySet__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

void Vtb_edt___024root___act_comb__TOP__0(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___act_comb__TOP__0\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g31;
    tb_edt__DOT__dut__DOT__u_core__DOT__g31 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g32;
    tb_edt__DOT__dut__DOT__u_core__DOT__g32 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g102;
    tb_edt__DOT__dut__DOT__u_core__DOT__g102 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g131;
    tb_edt__DOT__dut__DOT__u_core__DOT__g131 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g224;
    tb_edt__DOT__dut__DOT__u_core__DOT__g224 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g244;
    tb_edt__DOT__dut__DOT__u_core__DOT__g244 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g609;
    tb_edt__DOT__dut__DOT__u_core__DOT__g609 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g623;
    tb_edt__DOT__dut__DOT__u_core__DOT__g623 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g678;
    tb_edt__DOT__dut__DOT__u_core__DOT__g678 = 0;
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
                 | ((~ ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                        >> 1U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g25))));
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0 
        = (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                  >> 0x0000001fU) ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g244 = (1U 
                                                & ((~ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                     >> 1U)) 
                                                   ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_2)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                  >> 2U) ^ ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                            >> 4U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g31 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                 >> 4U) 
                                                & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                                                    >> 2U) 
                                                   | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                                      >> 5U))));
    tb_edt__DOT__dut__DOT__u_core__DOT__g32 = (1U & 
                                               ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__nxt 
        = ((((((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                        >> 0x0000001dU)) | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                   >> 0x0000001dU) 
                                                  ^ 
                                                  ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                   >> 1U)))) 
                << 6U) | (((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                  >> 0x0000001bU)) 
                           | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                     >> 0x0000001bU) 
                                    ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                       >> 1U)))) << 4U)) 
              | ((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                          >> 0x00000019U)) | (1U & 
                                              ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                >> 0x00000019U) 
                                               ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                  >> 1U)))) 
                  << 2U) | ((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                   >> 0x00000017U)) 
                            | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                      >> 0x00000017U) 
                                     ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                        >> 1U)))))) 
             << 0x00000018U) | ((((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                           >> 0x00000015U)) 
                                    | (1U & (VL_REDXOR_32(
                                                          (0x80200000U 
                                                           & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                             ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                >> 1U)))) 
                                   << 6U) | (((2U & 
                                               (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                >> 0x00000013U)) 
                                              | (1U 
                                                 & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                     >> 0x00000013U) 
                                                    ^ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                     >> 1U)))) 
                                             << 4U)) 
                                 | ((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                             >> 0x00000011U)) 
                                      | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                >> 0x00000011U) 
                                               ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                  >> 1U)))) 
                                     << 2U) | ((2U 
                                                & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                   >> 0x0000000fU)) 
                                               | (1U 
                                                  & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                      >> 0x0000000fU) 
                                                     ^ 
                                                     ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                      >> 1U)))))) 
                                << 0x00000010U)) | 
           (((((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                        >> 0x0000000dU)) | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                   >> 0x0000000dU) 
                                                  ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                << 6U) | (((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                  >> 0x0000000bU)) 
                           | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                     >> 0x0000000bU) 
                                    ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                          << 4U)) | ((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                              >> 9U)) 
                                       | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                 >> 9U) 
                                                ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                                      << 2U) | ((2U 
                                                 & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                    >> 7U)) 
                                                | (1U 
                                                   & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                       >> 7U) 
                                                      ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))))) 
             << 8U) | (((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                 >> 5U)) | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                   >> 5U) 
                                                  ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                         << 6U) | (((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                           >> 3U)) 
                                    | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                              >> 3U) 
                                             ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                                   << 4U)) | ((((2U 
                                                 & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                    >> 1U)) 
                                                | (1U 
                                                   & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                       >> 1U) 
                                                      ^ (IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0)))) 
                                               << 2U) 
                                              | ((2U 
                                                  & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                      << 1U) 
                                                     ^ 
                                                     (2U 
                                                      & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                         >> 0x0000001eU)))) 
                                                 | (IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0))))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_3 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2)) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g244));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g244));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
            >> 4U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4));
    tb_edt__DOT__dut__DOT__u_core__DOT__g102 = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g31) 
                                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                                                   >> 5U));
    tb_edt__DOT__dut__DOT__u_core__DOT__g131 = (1U 
                                                & ((~ 
                                                    ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g31) 
                                                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                                                        >> 2U))) 
                                                   | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g156 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4) 
           | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g32));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_4) 
           | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g32));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g32) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
              >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g180 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                     >> 1U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g263 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g241 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g102) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g340 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g102) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g284));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g131) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g188));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g131));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g156) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_5))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g585 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g446))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g379 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
            | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                 >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                           >> 5U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5))) 
           & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g63)) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g252 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g28));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_4 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g180)) 
                 ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                     ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                        >> 5U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g218 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g180));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g263) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g177));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g456 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_2 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g528 
        = (1U & (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190)) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3)) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g426 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g509 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g522 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g318) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g252));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g202) 
           ^ ((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g23)) 
                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                   >> 3U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4)) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g224 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
                                                ^ (
                                                   (~ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                                                     >> 5U)) 
                                                   & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g367 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g308) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g218));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657 
        = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_4) 
              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g623 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389) 
                                                & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g528));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4 
        = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0) 
                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g426))));
    tb_edt__DOT__dut__DOT__u_core__DOT__g678 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g522) 
                                                | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213)) 
                                                   & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432) 
                                                       ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_3)) 
                                                      & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g570))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_1 
        = (1U & (~ ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g224) 
                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g224) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g530 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g367) 
            & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g812 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g450)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_5 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2) 
            ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_4 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_2 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_5) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g450) 
              & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g678)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_5 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
                    | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g678))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g543 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g575 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_1) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g265));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_4) 
                 | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_1)) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_0))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g626));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_5) 
           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_0) 
              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g616) 
           & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
               >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_1) 
                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g575))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248) 
                  | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                        >> 1U))) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g682 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g463) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g604 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g536) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g436) 
           | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5)) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_1 
        = (1U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321) 
                      | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_1) 
                          & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23)) 
                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g207)))) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3)) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g531)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_0 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g682) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g635 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g604) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g584)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g511) 
           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3) 
              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g471)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g597 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g631 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g428) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_0));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g672 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g543) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g497 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262));
    tb_edt__DOT__dut__DOT__u_core__DOT__g609 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g597));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g508 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g497) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4) 
           ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g609));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_2 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g672)) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g609));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g725 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g508) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638));
}

void Vtb_edt___024root___eval_act(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_act\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((0x00000000000000c0ULL & vlSelfRef.__VactTriggered
         [0U])) {
        Vtb_edt___024root___act_comb__TOP__0(vlSelf);
    }
}

void Vtb_edt___024root___nba_sequent__TOP__0(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__0\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_1;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_1 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_2;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_2 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_3;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_3 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g30;
    tb_edt__DOT__dut__DOT__u_core__DOT__g30 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g35;
    tb_edt__DOT__dut__DOT__u_core__DOT__g35 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g51;
    tb_edt__DOT__dut__DOT__u_core__DOT__g51 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g66;
    tb_edt__DOT__dut__DOT__u_core__DOT__g66 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g71;
    tb_edt__DOT__dut__DOT__u_core__DOT__g71 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g85;
    tb_edt__DOT__dut__DOT__u_core__DOT__g85 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g256;
    tb_edt__DOT__dut__DOT__u_core__DOT__g256 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s1;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s1 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s2;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s2 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s5;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s5 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s7;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s7 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s10;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s10 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s11;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s11 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s13;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s13 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s17;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s17 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s21;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s21 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s22;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s22 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s23;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s23 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s24;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s24 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s25;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s25 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s27;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s27 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s29;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s29 = 0;
    CData/*5:0*/ __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s30;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s30 = 0;
    // Body
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s2 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s1 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s27 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s21 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s10 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s13 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s5 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s7 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s22 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s17 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s11 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s24 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s29 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s25 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s23 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23;
    __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s30 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30;
    vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s20 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20;
    if (vlSelfRef.tb_edt__DOT__in_cap) {
        vlSelfRef.tb_edt__DOT__npulse = ((IData)(1U) 
                                         + vlSelfRef.tb_edt__DOT__npulse);
    }
    if (vlSelfRef.tb_edt__DOT__se) {
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s2 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 2U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s4 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s4) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 4U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s1 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 1U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x13U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 9U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s27 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x1bU)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 6U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s21 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x15U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x0eU)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s10 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x0aU)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s13 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x0dU)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s5 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 5U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s7 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 7U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s22 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x16U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s17 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x11U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s11 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x0bU)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s24 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x18U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s29 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x1dU)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0) 
                               << 1U)) | (1U & vlSelfRef.tb_edt__DOT__dut__DOT__chain_in));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 3U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s25 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x19U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x1cU)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 8U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s23 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x17U)));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s30 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x1eU)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                               << 1U)) | (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                          >> 0x1fU));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x0fU)));
        vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s20 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x14U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x0cU)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x1aU)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x10U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18 
            = ((0x0000003eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                               << 1U)) | (1U & (vlSelfRef.tb_edt__DOT__dut__DOT__chain_in 
                                                >> 0x12U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
            = vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__nxt;
    } else {
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s2 
            = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_1) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327)) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_3) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_2) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_1) 
                                                      << 1U) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_0))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s4 
            = ((((4U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22)) 
                        << 2U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_4) 
                                    << 1U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3))) 
                << 3U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2) 
                           << 2U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
                                      << 1U) | (1U 
                                                & (~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165))))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s1 
            = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g585) 
                  & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_1)) 
                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g508) 
                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g635)))) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3) 
                                      << 3U))) | ((
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1) 
                                                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_4)) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_1) 
                                                      << 1U) 
                                                     | (1U 
                                                        ^ 
                                                        ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220) 
                                                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g397))))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19 
            = (((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g570)) 
                   ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_1)) 
                  & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638) 
                     ^ ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g509)) 
                        & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0)))) 
                 << 5U) | ((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0)) 
                             & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0)) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_3) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_2) 
                                                   << 2U) 
                                                  | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g437) 
                                                       ^ 
                                                       ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0) 
                                                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g436))) 
                                                      << 1U) 
                                                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g626) 
                                                        & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
                                                           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g437))))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_5) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4) 
                            << 4U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g585) 
                                       ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3) 
                                          ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_1) 
                                             | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_5)))) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_2) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_1) 
                                                      << 1U) 
                                                     | (1U 
                                                        & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620)) 
                                                           ^ 
                                                           ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)) 
                                                            | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g509) 
                                                               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3))))))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s27 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_5) 
                 << 5U) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g511) 
                             & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g626) 
                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g528) 
                                   | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213) 
                                       & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g162)) 
                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323))))) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_3) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_2) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_1) 
                                                      << 1U) 
                                                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g552) 
                                                        & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617)))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_5) 
                 << 5U) | (((2U & (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g185)) 
                                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432)) 
                                   << 1U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g613) 
                                              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638))) 
                           << 3U)) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645) 
                                        & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
                                           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g263) 
                                              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339)))) 
                                       << 2U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_1) 
                                                  << 1U) 
                                                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0) 
                                                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_3)))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s21 
            = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g340) 
                  ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g471) 
                     ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339) 
                        ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_0) 
                            & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g530)) 
                           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g379))))) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4) 
                            << 4U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_5) 
                                       | (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399)) 
                                           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_5) 
                                              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g252))) 
                                          & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_2) 
                                             & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g509)))) 
                                      << 3U))) | ((
                                                   (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409) 
                                                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g386)) 
                                                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g530)) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_1) 
                                                      << 1U) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_0))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_3) 
                                      << 3U))) | ((
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2) 
                                                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_4)) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_1) 
                                                      << 1U) 
                                                     | (1U 
                                                        ^ 
                                                        ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g456) 
                                                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_3))))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s10 
            = ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_5) 
                   & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g362)) 
                  | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g284))) 
                 << 5U) | (((2U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638)) 
                                   << 1U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_3)) 
                           << 3U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_2) 
                                       << 2U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
                                                  << 1U) 
                                                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_0))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s13 
            = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g218)) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_3) 
                                      << 3U))) | ((
                                                   ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g344)) 
                                                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495)) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_1) 
                                                      << 1U) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_0))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s5 
            = ((((4U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3)) 
                        << 2U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4) 
                                    << 1U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_3))) 
                << 3U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_2) 
                           << 2U) | ((2U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                                                >> 5U)) 
                                            << 1U)) 
                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_0))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s7 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_5) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_4) 
                            << 4U) | (8U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638)) 
                                            << 3U)))) 
               | (((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280)) 
                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g426)) 
                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444)) 
                   << 2U) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g631) 
                               | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313) 
                                   & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516) 
                                      & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g497))) 
                                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g531))) 
                              << 1U) | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g467)) 
                                        & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g552)))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s22 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_4) 
                            << 4U) | (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301) 
                                         | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g428)) 
                                        & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_2)) 
                                       | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g682)) 
                                      << 3U))) | ((
                                                   (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_0) 
                                                     | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)) 
                                                        ^ 
                                                        ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g584) 
                                                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g725)))) 
                                                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g812)) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_1) 
                                                      << 1U) 
                                                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g522) 
                                                        & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_2) 
                                                           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g635))))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s17 
            = ((((4U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220)) 
                        << 2U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_4) 
                                    << 1U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_3))) 
                << 3U) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_3) 
                            & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313)) 
                           << 2U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1) 
                                      << 1U) | (1U 
                                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620) 
                                                   ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614))))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s11 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_4) 
                            << 4U) | (8U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350)) 
                                            << 3U)))) 
               | ((4U & (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_0)) 
                          | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_1) 
                             | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500) 
                                & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g530)))) 
                         << 2U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_1) 
                                     << 1U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g616) 
                                               & (~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485))))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s24 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_4) 
                            << 4U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g575) 
                                       | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g728)) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_2) 
                                                   << 2U) 
                                                  | ((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339)) 
                                                       & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_1)) 
                                                      << 1U) 
                                                     | (1U 
                                                        & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21) 
                                                            >> 3U) 
                                                           ^ 
                                                           ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1) 
                                                            >> 4U))))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s29 
            = ((((4U & (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
                         & (~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158))) 
                        << 2U)) | (((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g436)) 
                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495)) 
                                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g812)) 
                                    << 1U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3))) 
                << 3U) | ((4U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
                                 << 2U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_1) 
                                             << 1U) 
                                            | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267)) 
                                               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g364)))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0 
            = ((((4U & (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_0)) 
                         ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g536) 
                            & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158)) 
                               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407)))) 
                        << 2U)) | ((2U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
                                              >> 5U)) 
                                          << 1U)) | 
                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_3) 
                                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g124)))) 
                << 3U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_2) 
                           << 2U) | ((2U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399)) 
                                            << 1U)) 
                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_0))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_5) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3) 
                                      << 3U))) | ((4U 
                                                   & ((~ 
                                                       ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                        >> 1U)) 
                                                      << 2U)) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_1) 
                                                      << 1U) 
                                                     | (1U 
                                                        & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_4) 
                                                            | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                                                               >> 4U)) 
                                                           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323))))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s25 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_5) 
                 << 5U) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g463) 
                             | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g453)) 
                            << 4U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_1) 
                                       & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170)) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_2) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_1) 
                                                      << 1U) 
                                                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g597) 
                                                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_1)))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28 
            = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g340)) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_3) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_2) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_1) 
                                                      << 1U) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_0))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8 
            = ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79) 
                   & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288)) 
                  ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g207)) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_3) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_2) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1) 
                                                      << 1U) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_0))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s23 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_5) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_4) 
                            << 4U) | (8U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                                 >> 4U)) 
                                             | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g28)) 
                                            << 3U)))) 
               | ((4U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
                         << 2U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_1) 
                                     << 1U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0))));
        __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s30 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
                 << 5U) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g589) 
                             & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_4)) 
                            << 4U) | (8U & (((~ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g456) 
                                                  ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_0)) 
                                                 & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_2) 
                                                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432)))) 
                                             ^ ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g436)) 
                                                ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g589))) 
                                            << 3U)))) 
               | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2) 
                   << 2U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_1) 
                              << 1U) | (1U & (~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_3))))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31 
            = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312)) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4) 
                            << 4U) | ((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327)) 
                                        | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
                                           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g110) 
                                              & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2) 
                                                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21)) 
                                                 >> 5U)))) 
                                       & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g477)) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_2) 
                                                   << 2U) 
                                                  | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g536) 
                                                       | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g156) 
                                                          | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_0))) 
                                                      << 1U) 
                                                     | (1U 
                                                        & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g120) 
                                                           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                                                              >> 5U))))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15 
            = (((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339)) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_1)) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_3) 
                                      << 3U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_2) 
                                                   << 2U) 
                                                  | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_1) 
                                                      << 1U) 
                                                     | (1U 
                                                        & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                                                            >> 5U) 
                                                           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
                                                              >> 3U))))));
        vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s20 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_5) 
                 << 5U) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g672) 
                             & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g530) 
                                & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g446))) 
                            << 4U) | (8U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7) 
                                                 >> 3U)) 
                                             & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                                                   >> 5U))) 
                                            << 3U)))) 
               | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_4) 
                    & (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444) 
                          ^ ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301)) 
                             & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g439))) 
                         | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g543) 
                            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495))) 
                        ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_2)) 
                       & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g467)) 
                          & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g543)))) 
                   << 2U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1) 
                              << 1U) | (1U & (~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248))))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_5) 
                 << 5U) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g467) 
                             ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g241) 
                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3))) 
                            << 4U) | (8U & ((~ (1U 
                                                & ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
                                                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3)) 
                                                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g284)) 
                                                   ^ 
                                                   ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                                                      & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g24)) 
                                                     ^ 
                                                     ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                                      >> 1U)) 
                                                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23))))) 
                                            << 3U)))) 
               | ((4U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_5)) 
                         << 2U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_1) 
                                     << 1U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_5) 
                 << 5U) | (((2U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                                       >> 4U)) << 1U)) 
                            | (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27) 
                                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                                        >> 4U)))) << 3U)) 
               | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_2) 
                   << 2U) | (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29)) 
                               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307)) 
                              << 1U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645) 
                                        | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g536) 
                                           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409) 
                                              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350)))))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_5) 
                 << 5U) | (((2U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                                   & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                                      << 1U))) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_3)) 
                           << 3U)) | ((((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0) 
                                          ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g180)) 
                                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g318)) 
                                        ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g528)) 
                                       << 2U) | ((2U 
                                                  & (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g467)) 
                                                      | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_5) 
                                                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g379))) 
                                                     << 1U)) 
                                                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18 
            = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
                  & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g364) 
                     & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2) 
                        ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g367)))) 
                 << 5U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_4) 
                            << 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_3) 
                                      << 3U))) | ((
                                                   ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_0)) 
                                                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g725)) 
                                                   << 2U) 
                                                  | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g728) 
                                                       & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_3)) 
                                                          & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_5))) 
                                                      << 1U) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s = 0U;
    }
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s1;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s11;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s22;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s2;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s21;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s17;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s7;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s25;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s13;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s23;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s30;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s27;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s24;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s29;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s5;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10 
        = __Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s10;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_4 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0) 
                  >> 1U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1) 
                            >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                  >> 5U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                    >> 5U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g28 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                  >> 4U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                            >> 3U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g30 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
                                                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15)) 
                                                >> 2U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_4 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7) 
                  >> 2U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19) 
                  >> 1U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                            >> 2U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g25 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
                  >> 5U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                            >> 2U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g108 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                    >> 3U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g85 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
                                                 >> 4U) 
                                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                                                   >> 1U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g51 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1) 
                                                 >> 1U) 
                                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                                                   >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_1 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23)) 
                 >> 4U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g77 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                  >> 2U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7) 
                            >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_1 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                  >> 1U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                            >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g63 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                  >> 1U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                            >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_1 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22)) 
                 | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                     >> 5U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_2 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                    >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g185 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                     >> 4U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27) 
                                >> 1U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g86 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27) 
                  >> 2U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                            >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g202 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27)) 
                 >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g201 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                     >> 4U)) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                                >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g111 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                  >> 1U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                            >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1 
        = (1U & (~ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                     >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                               >> 2U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                  >> 1U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                            >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g9 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                  >> 3U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g66 = (1U & 
                                               ((~ 
                                                 ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                                                  >> 5U)) 
                                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                                                   >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_3 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9)) 
                 >> 3U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g120 
        = (IData)((9U == (9U & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                    >> 2U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g23 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                  >> 5U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                            >> 2U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g35 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                                                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16)) 
                                                >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18)) 
                 >> 3U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g7 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
              >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                     >> 3U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                                >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                    >> 5U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                              >> 4U)));
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_2 
        = (1U & VL_REDXOR_32((0x08002000U & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)));
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_3 
        = (1U & VL_REDXOR_32((0x90000000U & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)));
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_1 
        = (1U & VL_REDXOR_8((0x00000042U & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
              >> 2U));
    tb_edt__DOT__dut__DOT__u_core__DOT__g71 = (1U & 
                                               ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g30) 
                                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                                   >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_4) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g85));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g162 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g85) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
              & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                 >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g52 
        = (1U ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                  >> 5U) ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g51)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g133 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
               >> 3U)) & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g51));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_1));
    tb_edt__DOT__dut__DOT__u_core__DOT__g256 = (1U 
                                                & ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                                                     >> 2U) 
                                                    & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                                                       >> 3U)) 
                                                   | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g185)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_4 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g86)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g86));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g24 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2) 
              >> 3U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g362 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1) 
                 | (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                       >> 3U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_5 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g9));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g9) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                    >> 1U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_5 
        = (1U ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                  >> 5U) ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g66)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g207 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                    >> 5U) ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g66)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
               >> 2U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g110 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g63) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
               >> 1U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g23));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g124 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g51) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22) 
                 ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                     >> 1U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g25))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g250 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g7) 
                    | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                       >> 4U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_1 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                  >> 4U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_5 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g35) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79));
    vlSelfRef.tb_edt__DOT__dut__DOT__chain_in = (((
                                                   (((((2U 
                                                        & (VL_REDXOR_16(
                                                                        (0x00004820U 
                                                                         & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                           << 1U)) 
                                                       | (1U 
                                                          & VL_REDXOR_32(
                                                                         (0x20200002U 
                                                                          & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                      << 6U) 
                                                     | (((2U 
                                                          & (VL_REDXOR_32(
                                                                          (0x04400001U 
                                                                           & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                             << 1U)) 
                                                         | (1U 
                                                            & VL_REDXOR_32(
                                                                           (0x84001000U 
                                                                            & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                        << 4U)) 
                                                    | ((((2U 
                                                          & (VL_REDXOR_32(
                                                                          (0x40800008U 
                                                                           & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                             << 1U)) 
                                                         | (1U 
                                                            & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                                >> 8U) 
                                                               ^ (IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_2)))) 
                                                        << 2U) 
                                                       | ((2U 
                                                           & (VL_REDXOR_32(
                                                                           (0x01020001U 
                                                                            & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                              << 1U)) 
                                                          | (1U 
                                                             & VL_REDXOR_32(
                                                                            (0x22400000U 
                                                                             & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))))) 
                                                   << 0x00000018U) 
                                                  | ((((((2U 
                                                          & (VL_REDXOR_16(
                                                                          (0x00005001U 
                                                                           & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                             << 1U)) 
                                                         | (1U 
                                                            & VL_REDXOR_32(
                                                                           (0x02004400U 
                                                                            & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                        << 6U) 
                                                       | (((2U 
                                                            & (VL_REDXOR_32(
                                                                            (0x40080004U 
                                                                             & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & VL_REDXOR_32(
                                                                             (0x80800002U 
                                                                              & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                          << 4U)) 
                                                      | ((((2U 
                                                            & (VL_REDXOR_32(
                                                                            (0x02000440U 
                                                                             & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & VL_REDXOR_32(
                                                                             (0x10800020U 
                                                                              & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                          << 2U) 
                                                         | ((2U 
                                                             & (VL_REDXOR_32(
                                                                             (0x04800800U 
                                                                              & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                                << 1U)) 
                                                            | (1U 
                                                               & VL_REDXOR_32(
                                                                              (0x42008000U 
                                                                               & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))))) 
                                                     << 0x00000010U)) 
                                                 | (((((((2U 
                                                          & (VL_REDXOR_32(
                                                                          (0x82000004U 
                                                                           & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                             << 1U)) 
                                                         | (1U 
                                                            & VL_REDXOR_32(
                                                                           (0x000c1000U 
                                                                            & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                        << 6U) 
                                                       | (((2U 
                                                            & (VL_REDXOR_32(
                                                                            (0x08200080U 
                                                                             & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & VL_REDXOR_32(
                                                                             (0x00040840U 
                                                                              & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                          << 4U)) 
                                                      | ((((2U 
                                                            & (VL_REDXOR_32(
                                                                            (0x04040002U 
                                                                             & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                               << 1U)) 
                                                           | (1U 
                                                              & VL_REDXOR_32(
                                                                             (0x20404000U 
                                                                              & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                          << 2U) 
                                                         | ((2U 
                                                             & ((0x0007fffeU 
                                                                 & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                                    >> 0x0000000dU)) 
                                                                ^ 
                                                                ((IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_3) 
                                                                 << 1U))) 
                                                            | (1U 
                                                               & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                                   >> 1U) 
                                                                  ^ (IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_2)))))) 
                                                     << 8U) 
                                                    | (((((2U 
                                                           & (VL_REDXOR_32(
                                                                           (0x01000003U 
                                                                            & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                              << 1U)) 
                                                          | (1U 
                                                             & ((IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_1) 
                                                                ^ 
                                                                (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                                 >> 0x00000014U)))) 
                                                         << 6U) 
                                                        | (((2U 
                                                             & (VL_REDXOR_32(
                                                                             (0x10024000U 
                                                                              & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                                                << 1U)) 
                                                            | (1U 
                                                               & VL_REDXOR_32(
                                                                              (0x09000001U 
                                                                               & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                           << 4U)) 
                                                       | ((((((IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_1) 
                                                              << 1U) 
                                                             ^ 
                                                             (2U 
                                                              & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                                 >> 0x0000001eU))) 
                                                            | (1U 
                                                               & VL_REDXOR_32(
                                                                              (0x41002000U 
                                                                               & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)))) 
                                                           << 2U) 
                                                          | ((2U 
                                                              & ((0x03fffffeU 
                                                                  & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                                     >> 6U)) 
                                                                 ^ 
                                                                 ((IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_3) 
                                                                  << 1U))) 
                                                             | (1U 
                                                                & VL_REDXOR_32(
                                                                               (0x00010110U 
                                                                                & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s))))))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g284 
        = (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                >> 3U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                    >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g297 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                     >> 1U)) ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g71)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
            >> 4U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                      & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g71)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g28) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g52));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1) 
           | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g256));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21) 
                  >> 3U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g98 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g35) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g24));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_5) 
              & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                 >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158 
        = (1U ^ ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g30) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_5) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g217 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
               >> 5U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g222 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g51) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g98)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                    >> 5U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_2)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g265 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
               >> 4U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g217) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g85));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g256));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g308 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_5) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g380 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g265));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g308));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g202));
}

void Vtb_edt___024root___nba_sequent__TOP__1(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__1\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (vlSelfRef.tb_edt__DOT__se) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0 
            = ((0x0000001eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                               << 1U)) | (1U & (IData)(vlSelfRef.tb_edt__DOT__scan_in_rtc)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1 
            = ((0x0000000eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                               << 1U)) | (1U & ((IData)(vlSelfRef.tb_edt__DOT__scan_in_rtc) 
                                                >> 1U)));
    } else {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0 
            = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4)) 
                 << 4U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3) 
                            << 3U) | (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5)) 
                                       & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g241)) 
                                      << 2U))) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1) 
                                                   << 1U) 
                                                  | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
                                                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3) 
                 << 3U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2) 
                           << 2U)) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_2) 
                                        & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_0) 
                                           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472) 
                                              ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0) 
                                                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262)) 
                                                 & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2))))) 
                                       << 1U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_0)));
    }
}

void Vtb_edt___024root___nba_sequent__TOP__2(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__2\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0 
        = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0;
}

void Vtb_edt___024root___nba_sequent__TOP__3(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__3\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__t_last 
         >= 0.0)) {
        if ((VL_LTS_III(32, 0U, vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__n) 
             & (((VL_TIME_UNITED_D(1000) - vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__t_last) 
                 > (1.01000000000000001e+00 * vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__period)) 
                | ((VL_TIME_UNITED_D(1000) - vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__t_last) 
                   < (9.89999999999999991e-01 * vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__period))))) {
            vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__n = 0U;
            vlSelfRef.tb_edt__DOT__pll_lock = 0U;
        }
        vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__period 
            = (VL_TIME_UNITED_D(1000) - vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__t_last);
        vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__n 
            = ((IData)(1U) + vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__n);
    }
    vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__t_last 
        = VL_TIME_UNITED_D(1000);
    if (VL_LTES_III(32, 0x00000010U, vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__n)) {
        vlSelfRef.tb_edt__DOT__pll_lock = 1U;
    }
    if (VL_LTES_III(32, 2U, vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__n)) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__half 
            = (vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__period 
               / 10.0);
        vlSymsp->fireEvent(vlSelfRef.tb_edt__DOT__dut__DOT__u_pll__DOT__tick);
    }
}

void Vtb_edt___024root___nba_comb__TOP__0(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__0\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g32;
    tb_edt__DOT__dut__DOT__u_core__DOT__g32 = 0;
    // Body
    tb_edt__DOT__dut__DOT__u_core__DOT__g32 = (1U & 
                                               ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8)));
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0 
        = (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                  >> 0x0000001fU) ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
                 | ((~ ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                        >> 1U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g25))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                  >> 2U) ^ ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                            >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_4) 
           | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g32));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g32) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
              >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__nxt 
        = ((((((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                        >> 0x0000001dU)) | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                   >> 0x0000001dU) 
                                                  ^ 
                                                  ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                   >> 1U)))) 
                << 6U) | (((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                  >> 0x0000001bU)) 
                           | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                     >> 0x0000001bU) 
                                    ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                       >> 1U)))) << 4U)) 
              | ((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                          >> 0x00000019U)) | (1U & 
                                              ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                >> 0x00000019U) 
                                               ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                  >> 1U)))) 
                  << 2U) | ((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                   >> 0x00000017U)) 
                            | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                      >> 0x00000017U) 
                                     ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                        >> 1U)))))) 
             << 0x00000018U) | ((((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                           >> 0x00000015U)) 
                                    | (1U & (VL_REDXOR_32(
                                                          (0x80200000U 
                                                           & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)) 
                                             ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                >> 1U)))) 
                                   << 6U) | (((2U & 
                                               (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                >> 0x00000013U)) 
                                              | (1U 
                                                 & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                     >> 0x00000013U) 
                                                    ^ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                     >> 1U)))) 
                                             << 4U)) 
                                 | ((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                             >> 0x00000011U)) 
                                      | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                >> 0x00000011U) 
                                               ^ ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                  >> 1U)))) 
                                     << 2U) | ((2U 
                                                & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                   >> 0x0000000fU)) 
                                               | (1U 
                                                  & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                      >> 0x0000000fU) 
                                                     ^ 
                                                     ((IData)(vlSelfRef.tb_edt__DOT__edt_in) 
                                                      >> 1U)))))) 
                                << 0x00000010U)) | 
           (((((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                        >> 0x0000000dU)) | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                   >> 0x0000000dU) 
                                                  ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                << 6U) | (((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                  >> 0x0000000bU)) 
                           | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                     >> 0x0000000bU) 
                                    ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                          << 4U)) | ((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                              >> 9U)) 
                                       | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                 >> 9U) 
                                                ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                                      << 2U) | ((2U 
                                                 & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                    >> 7U)) 
                                                | (1U 
                                                   & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                       >> 7U) 
                                                      ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))))) 
             << 8U) | (((((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                 >> 5U)) | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                   >> 5U) 
                                                  ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                         << 6U) | (((2U & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                           >> 3U)) 
                                    | (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                              >> 3U) 
                                             ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)))) 
                                   << 4U)) | ((((2U 
                                                 & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                    >> 1U)) 
                                                | (1U 
                                                   & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                       >> 1U) 
                                                      ^ (IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0)))) 
                                               << 2U) 
                                              | ((2U 
                                                  & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                      << 1U) 
                                                     ^ 
                                                     (2U 
                                                      & (vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                                                         >> 0x0000001eU)))) 
                                                 | (IData)(tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0))))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g156 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4) 
           | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g32));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
            >> 4U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g252 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g28));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g379 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
            | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                 >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                           >> 5U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5))) 
           & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g63)) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g180 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                     >> 1U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g263 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_4 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g180)) 
                 ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                     ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                        >> 5U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g218 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g180));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g367 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g308) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g218));
}

void Vtb_edt___024root___nba_sequent__TOP__4(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__4\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_1) 
                 ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                     >> 3U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17)) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
              >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                     >> 5U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112) 
                 ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                     >> 1U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g386 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_4))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g439 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301));
}

void Vtb_edt___024root___nba_comb__TOP__1(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__1\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g6;
    tb_edt__DOT__dut__DOT__u_core__DOT__g6 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g168;
    tb_edt__DOT__dut__DOT__u_core__DOT__g168 = 0;
    // Body
    tb_edt__DOT__dut__DOT__u_core__DOT__g168 = (1U 
                                                & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                                    >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                     >> 1U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                                 >> 3U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g108))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_1 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                     >> 1U)) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2) 
                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                                   >> 4U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g77) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
              >> 2U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                  >> 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                            >> 2U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g6 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                                              & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6) 
                                                 >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5)) 
                 & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                    | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                       >> 3U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g344 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g108) 
              & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                  >> 1U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                            >> 2U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170)) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g168));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262) 
           | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g168));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
            & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g362)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_4 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_1) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g133)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g222));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_2 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
               >> 3U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g302 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231) 
                 | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6) 
                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11)) 
                    >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g222));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g177 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g120) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g7) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
            >> 4U) & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g6));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g6) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
              >> 3U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g433 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g344) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g111));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g450 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g344));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g463 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_4) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g86) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g428 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g302) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g386));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_5 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g177)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g446 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g217) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g207) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g380) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g433));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_0) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g380) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_1) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_4)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g511 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g217));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_3) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g77));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g436 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_1) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g110) 
           & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
               >> 5U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_4)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g626 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g511) 
                    ^ ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
                       & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301)))));
}

void Vtb_edt___024root___nba_sequent__TOP__5(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__5\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0 
        = ((3U & (IData)(vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0)) 
           | (0x0000001cU & (((IData)(vlSelfRef.tb_edt__DOT__se)
                               ? ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                                  >> 1U) : ((4U & (
                                                   ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_3)) 
                                                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g728)) 
                                                   << 2U)) 
                                            | (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g604) 
                                                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_1)) 
                                                 & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g631)) 
                                                << 1U) 
                                               | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g249) 
                                                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g184))))) 
                             << 2U)));
}

void Vtb_edt___024root___nba_sequent__TOP__6(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__6\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0 
        = ((0x1cU & (IData)(vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0)) 
           | ((IData)(vlSelfRef.tb_edt__DOT__se) ? 
              ((2U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                      << 1U)) | (IData)(vlSelfRef.tb_edt__DOT__scan_in_tck))
               : ((2U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                              >> 4U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g10)) 
                         << 1U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495)))));
}

void Vtb_edt___024root___nba_comb__TOP__2(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__2\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g585 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g446))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g156) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_5))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g509 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g522 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5));
}

void Vtb_edt___024root___nba_sequent__TOP__7(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__7\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g10 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                    >> 2U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                              >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20 
        = vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s20;
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_4) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g10));
    vlSelfRef.tb_edt__DOT__edt_out = ((((2U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2) 
                                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s4) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                                                    ^ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                                                     ^ 
                                                     ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                                                      ^ 
                                                      ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
                                                       ^ 
                                                       ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                                                        ^ 
                                                        ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                                                         ^ 
                                                         ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
                                                          ^ 
                                                          ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                                           ^ 
                                                           ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                                                            ^ 
                                                            ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                                                             ^ 
                                                             ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                                                              ^ 
                                                              ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                                                               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29))))))))))))))) 
                                               >> 4U)) 
                                        | (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1) 
                                                  ^ 
                                                  ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                                                    ^ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7) 
                                                     ^ 
                                                     ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
                                                      ^ 
                                                      ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
                                                       ^ 
                                                       ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                                                        ^ 
                                                        ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                                                         ^ 
                                                         ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
                                                          ^ 
                                                          ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19) 
                                                           ^ 
                                                           ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21) 
                                                            ^ 
                                                            ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                                                             ^ 
                                                             ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                                                              ^ 
                                                              ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27) 
                                                               ^ 
                                                               ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                                                                ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31)))))))))))))))) 
                                                 >> 5U))) 
                                       << 2U) | ((2U 
                                                  & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0) 
                                                      ^ 
                                                      ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                                                       ^ 
                                                       ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s4) 
                                                        ^ 
                                                        ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6) 
                                                         ^ 
                                                         ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
                                                          ^ 
                                                          ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                                                           ^ 
                                                           ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                                                            ^ 
                                                            ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                                                             ^ 
                                                             ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                                                              ^ 
                                                              ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                                                               ^ 
                                                               ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21) 
                                                                ^ 
                                                                ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                                                                 ^ 
                                                                 ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                                                                  ^ 
                                                                  ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27) 
                                                                   ^ 
                                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                                                                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30)))))))))))))))) 
                                                     >> 4U)) 
                                                 | (1U 
                                                    & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0) 
                                                        ^ 
                                                        ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1) 
                                                         ^ 
                                                         ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2) 
                                                          ^ 
                                                          ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6) 
                                                           ^ 
                                                           ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7) 
                                                            ^ 
                                                            ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                                                             ^ 
                                                             ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                                                              ^ 
                                                              ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                                                               ^ 
                                                               ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                                                                ^ 
                                                                ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                                                                 ^ 
                                                                 ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19) 
                                                                  ^ 
                                                                  ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                                                   ^ 
                                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                                                                    ^ 
                                                                    ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                                                                     ^ 
                                                                     ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                                                                      ^ 
                                                                      ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                                                       ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31))))))))))))))))) 
                                                       >> 5U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_0 
        = (1U & ((~ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21) 
                      >> 1U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                                >> 2U))) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                            >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g249 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                     >> 4U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                                 >> 5U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                                           >> 2U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
            & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
               >> 5U)) & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                           >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                     >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_0 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                     >> 4U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
                                 >> 2U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g9))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
            >> 5U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_2 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_5)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g383 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g52) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g110)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g249));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g364 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g124));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g184 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g188 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g98) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_3 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
               >> 5U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g296 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_2) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g531 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)) 
                 | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g201) 
                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342)) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g439))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g584 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_2)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g570 
        = (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158)) 
            | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g372 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g184) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g133));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g188) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g297) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g250) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g296));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g613 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g531)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g437 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g372) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g552 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g380));
}

void Vtb_edt___024root___nba_sequent__TOP__8(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_sequent__TOP__8\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0 
        = vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0;
}

void Vtb_edt___024root___nba_comb__TOP__3(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__3\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g31;
    tb_edt__DOT__dut__DOT__u_core__DOT__g31 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g102;
    tb_edt__DOT__dut__DOT__u_core__DOT__g102 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g131;
    tb_edt__DOT__dut__DOT__u_core__DOT__g131 = 0;
    // Body
    tb_edt__DOT__dut__DOT__u_core__DOT__g31 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                 >> 4U) 
                                                & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                                                    >> 2U) 
                                                   | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                                      >> 5U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g263) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g177));
    tb_edt__DOT__dut__DOT__u_core__DOT__g102 = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g31) 
                                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                                                   >> 5U));
    tb_edt__DOT__dut__DOT__u_core__DOT__g131 = (1U 
                                                & ((~ 
                                                    ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g31) 
                                                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                                                        >> 2U))) 
                                                   | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657 
        = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g241 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g102) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g340 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g102) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g284));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g131) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g188));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g131));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g456 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_2 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g426 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_2));
}

void Vtb_edt___024root___nba_comb__TOP__4(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__4\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313 
        = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
             >> 2U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_0)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g111));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_0) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g302) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g477 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g433) 
           & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_5)) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g383)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_5) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g296));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_1 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g437));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g477));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g589 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0)) 
                 & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213)) 
                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_2 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g372) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_2)));
}

void Vtb_edt___024root___nba_comb__TOP__5(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__5\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g224;
    tb_edt__DOT__dut__DOT__u_core__DOT__g224 = 0;
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117));
    tb_edt__DOT__dut__DOT__u_core__DOT__g224 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
                                                ^ (
                                                   (~ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                                                     >> 5U)) 
                                                   & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_1 
        = (1U & (~ ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g224) 
                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g224) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_1) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g265));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_0 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)));
}

void Vtb_edt___024root___nba_comb__TOP__6(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__6\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g99;
    tb_edt__DOT__dut__DOT__u_core__DOT__g99 = 0;
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_2 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19) 
                  >> 4U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                            >> 2U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g99 = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                                                >> 3U) 
                                               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3)) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
            >> 4U) & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                       >> 1U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                     >> 4U)) | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g99)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g467 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g201) 
                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g297))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_1 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g318 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g250) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_1) 
              ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g99)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g397 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_1 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g397));
}

void Vtb_edt___024root___nba_comb__TOP__7(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__7\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                    >> 3U)));
}

void Vtb_edt___024root___nba_comb__TOP__8(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__8\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g530 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g367) 
            & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4 
        = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0) 
                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g426))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g202) 
           ^ ((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g23)) 
                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                   >> 3U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4)) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248) 
                  | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                        >> 1U))) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g436) 
           | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5)) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g631 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g428) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_0));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_1 
        = (1U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321) 
                      | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_1) 
                          & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23)) 
                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g207)))) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3)) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g531)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g497 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485));
}

void Vtb_edt___024root___nba_comb__TOP__9(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__9\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g244;
    tb_edt__DOT__dut__DOT__u_core__DOT__g244 = 0;
    // Body
    tb_edt__DOT__dut__DOT__u_core__DOT__g244 = (1U 
                                                & ((~ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                     >> 1U)) 
                                                   ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_2)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g318) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g252));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_3 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2)) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g244));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g244));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g543 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4));
}

void Vtb_edt___024root___nba_comb__TOP__10(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__10\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VdfgRegularize_he50b618e_0_0;
    __VdfgRegularize_he50b618e_0_0 = 0;
    // Body
    __VdfgRegularize_he50b618e_0_0 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210) 
                                      & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_2) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g162) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g453 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           & (IData)(__VdfgRegularize_he50b618e_0_0));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496 
        = ((IData)(__VdfgRegularize_he50b618e_0_0) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g471 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g453) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g728 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g613));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_0 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g383))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g616 
        = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_5 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g536 
        = (1U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                      >> 3U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_1)) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)));
}

void Vtb_edt___024root___nba_comb__TOP__11(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___nba_comb__TOP__11\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g609;
    tb_edt__DOT__dut__DOT__u_core__DOT__g609 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g623;
    tb_edt__DOT__dut__DOT__u_core__DOT__g623 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g678;
    tb_edt__DOT__dut__DOT__u_core__DOT__g678 = 0;
    // Body
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_4) 
              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g528 
        = (1U & (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190)) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3)) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g597 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g508 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g497) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g672 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g543) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_2));
    tb_edt__DOT__dut__DOT__u_core__DOT__g678 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g522) 
                                                | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213)) 
                                                   & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432) 
                                                       ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_3)) 
                                                      & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g570))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g511) 
           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3) 
              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g471)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g604 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g536) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g623 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389) 
                                                & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g812 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g450)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g528));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g575 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g609 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g597));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g725 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g508) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_5) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g450) 
              & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g678)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_5 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
                    | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g678))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g635 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g604) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g584)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_5 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2) 
            ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_4 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_2 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g682 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g463) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g616) 
           & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
               >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_1) 
                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g575))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4) 
           ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g609));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_2 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g672)) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g609));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g626));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_5) 
           | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_0) 
              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_4) 
                 | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_1)) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_0))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g682) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567));
}

void Vtb_edt___024root___eval_nba(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_nba\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g31;
    __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g31 = 0;
    CData/*0:0*/ __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g102;
    __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g102 = 0;
    CData/*0:0*/ __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g131;
    __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g131 = 0;
    CData/*0:0*/ __Vinline__nba_comb__TOP__5_tb_edt__DOT__dut__DOT__u_core__DOT__g224;
    __Vinline__nba_comb__TOP__5_tb_edt__DOT__dut__DOT__u_core__DOT__g224 = 0;
    CData/*0:0*/ __Vinline__nba_comb__TOP__6_tb_edt__DOT__dut__DOT__u_core__DOT__g99;
    __Vinline__nba_comb__TOP__6_tb_edt__DOT__dut__DOT__u_core__DOT__g99 = 0;
    CData/*0:0*/ __Vinline__nba_comb__TOP__9_tb_edt__DOT__dut__DOT__u_core__DOT__g244;
    __Vinline__nba_comb__TOP__9_tb_edt__DOT__dut__DOT__u_core__DOT__g244 = 0;
    CData/*0:0*/ __Vinline__nba_comb__TOP__10___VdfgRegularize_he50b618e_0_0;
    __Vinline__nba_comb__TOP__10___VdfgRegularize_he50b618e_0_0 = 0;
    // Body
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtb_edt___024root___nba_sequent__TOP__0(vlSelf);
    }
    if ((4ULL & vlSelfRef.__VnbaTriggered[0U])) {
        if (vlSelfRef.tb_edt__DOT__se) {
            vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0 
                = ((0x0000001eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                                   << 1U)) | (1U & (IData)(vlSelfRef.tb_edt__DOT__scan_in_rtc)));
            vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1 
                = ((0x0000000eU & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                                   << 1U)) | (1U & 
                                              ((IData)(vlSelfRef.tb_edt__DOT__scan_in_rtc) 
                                               >> 1U)));
        } else {
            vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0 
                = (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47) 
                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4)) 
                     << 4U) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3) 
                                << 3U) | (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5)) 
                                           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g241)) 
                                          << 2U))) 
                   | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1) 
                       << 1U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
                                 & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170))));
            vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1 
                = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3) 
                     << 3U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2) 
                               << 2U)) | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_2) 
                                            & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_0) 
                                               | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472) 
                                                  ^ 
                                                  (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0) 
                                                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262)) 
                                                   & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2))))) 
                                           << 1U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_0)));
        }
    }
    if ((0x0000000000000030ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0 
            = vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0;
    }
    if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtb_edt___024root___nba_sequent__TOP__3(vlSelf);
    }
    if ((0x00000000000000c1ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        Vtb_edt___024root___nba_comb__TOP__0(vlSelf);
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5 
            = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_1) 
                     ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                         >> 3U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170 
            = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17)) 
               & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                  >> 5U));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1 
            = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                         >> 5U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                    >> 3U)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262 
            = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_1)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2 
            = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112) 
                     ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                         >> 1U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170)) 
                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g386 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101)) 
                     ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2) 
                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_4))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g439 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301));
    }
    if ((5ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtb_edt___024root___nba_comb__TOP__1(vlSelf);
    }
    if ((0x0000000000000010ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0 
            = ((3U & (IData)(vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0)) 
               | (0x0000001cU & (((IData)(vlSelfRef.tb_edt__DOT__se)
                                   ? ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                                      >> 1U) : ((4U 
                                                 & (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_3)) 
                                                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g728)) 
                                                    << 2U)) 
                                                | (((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g604) 
                                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_1)) 
                                                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g631)) 
                                                    << 1U) 
                                                   | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g249) 
                                                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g184))))) 
                                 << 2U)));
    }
    if ((8ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0 
            = ((0x1cU & (IData)(vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0)) 
               | ((IData)(vlSelfRef.tb_edt__DOT__se)
                   ? ((2U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                             << 1U)) | (IData)(vlSelfRef.tb_edt__DOT__scan_in_tck))
                   : ((2U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                  >> 4U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g10)) 
                             << 1U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716) 
                                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495)))));
    }
    if ((0x00000000000000c5ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g585 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113)) 
                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g446))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220)) 
                     ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g156) 
                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_5))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g509 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g522 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5));
    }
    if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
        Vtb_edt___024root___nba_sequent__TOP__7(vlSelf);
    }
    if ((0x0000000000000030ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0 
            = vlSelfRef.__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0;
    }
    if ((0x00000000000000c5ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g31 
            = (1U & (((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                      >> 4U) & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                                 >> 2U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                           >> 5U))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4 
            = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g263) 
                ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117)) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g177));
        __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g102 
            = (__Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g31 
               ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                  >> 5U));
        __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g131 
            = (1U & ((~ (__Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g31 
                         | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                            >> 2U))) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657 
            = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4) 
                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g241 
            = (__Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g102 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g340 
            = (__Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g102 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g284));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278 
            = (__Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g131 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g188));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
               ^ __Vinline__nba_comb__TOP__3_tb_edt__DOT__dut__DOT__u_core__DOT__g131);
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g456 
            = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_2 
            = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g426 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_2));
    }
    if ((5ULL & vlSelfRef.__VnbaTriggered[0U])) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313 
            = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                 >> 2U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_0)) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g111));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_4 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_0) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g302) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g477 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g433) 
               & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_5)) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g383)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_5) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g296));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_1 
            = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399)) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_3));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g437));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g477));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g589 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0)) 
                     & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213)) 
                        ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_2 
            = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350)) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g372) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4)) 
                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_2)));
    }
    if ((0x00000000000000c1ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117));
        __Vinline__nba_comb__TOP__5_tb_edt__DOT__dut__DOT__u_core__DOT__g224 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1) 
               ^ ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                      >> 5U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_1 
            = (1U & (~ (__Vinline__nba_comb__TOP__5_tb_edt__DOT__dut__DOT__u_core__DOT__g224 
                        ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267 
            = (__Vinline__nba_comb__TOP__5_tb_edt__DOT__dut__DOT__u_core__DOT__g224 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_1) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g265));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267)) 
                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0 
            = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_3)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_0 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_2));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_0 
            = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)));
    }
    if ((0x0000000000000031ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_2 
            = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19) 
                      >> 4U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                                >> 2U)));
        __Vinline__nba_comb__TOP__6_tb_edt__DOT__dut__DOT__u_core__DOT__g99 
            = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                >> 3U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210 
            = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165) 
                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3)) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190 
            = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                >> 4U) & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                           >> 1U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307 
            = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                         >> 4U)) | __Vinline__nba_comb__TOP__6_tb_edt__DOT__dut__DOT__u_core__DOT__g99));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g467 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190)) 
                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g201) 
                        & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g297))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_4 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_1 
            = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g318 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)) 
                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g250) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_4));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266) 
               & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_1) 
                  ^ __Vinline__nba_comb__TOP__6_tb_edt__DOT__dut__DOT__u_core__DOT__g99));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g397 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_1 
            = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22)) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g397));
    }
    if ((0x0000000000000034ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3 
            = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                        >> 3U)));
    }
    if ((0x00000000000000c5ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g530 
            = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g367) 
                & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4 
            = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0) 
                        & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g426))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g202) 
               ^ ((((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g23)) 
                    | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                       >> 3U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4)) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267)) 
                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3 
            = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248) 
                      | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                         | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                            >> 1U))) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_3 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_0) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_2 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g436) 
               | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5)) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480 
            = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g631 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g428) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_0));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_1 
            = (1U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g321) 
                          | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_1) 
                              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23)) 
                             ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g207)))) 
                      | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3)) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g531)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g497 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485));
    }
    if ((0x00000000000000f1ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        __Vinline__nba_comb__TOP__9_tb_edt__DOT__dut__DOT__u_core__DOT__g244 
            = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                         >> 1U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_2)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g318) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g252));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_3 
            = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2)) 
               & __Vinline__nba_comb__TOP__9_tb_edt__DOT__dut__DOT__u_core__DOT__g244);
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234) 
               & __Vinline__nba_comb__TOP__9_tb_edt__DOT__dut__DOT__u_core__DOT__g244);
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g543 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4));
    }
    if ((0x0000000000000035ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        __Vinline__nba_comb__TOP__10___VdfgRegularize_he50b618e_0_0 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_3 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_2) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_1 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_3 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g162) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g453 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
               & __Vinline__nba_comb__TOP__10___VdfgRegularize_he50b618e_0_0);
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496 
            = (__Vinline__nba_comb__TOP__10___VdfgRegularize_he50b618e_0_0 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g471 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g453) 
               ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_2));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g728 
            = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g613));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_0 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)) 
                     ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336) 
                        | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g383))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g616 
            = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
                        & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342))));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_5 
            = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103)) 
                     | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)));
        vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g536 
            = (1U & (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                          >> 3U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_1)) 
                     ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)));
    }
    if ((0x00000000000000f5ULL & vlSelfRef.__VnbaTriggered
         [0U])) {
        Vtb_edt___024root___nba_comb__TOP__11(vlSelf);
    }
}

void Vtb_edt___024root___timing_commit(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___timing_commit\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((! (0x0000000000000080ULL & vlSelfRef.__VactTriggered
            [0U]))) {
        vlSelfRef.__VtrigSched_h7ee32cf3__0.commit(
                                                   "@( tb_edt.pll_lock)");
    }
    if ((! (0x0000000000000100ULL & vlSelfRef.__VactTriggered
            [0U]))) {
        vlSelfRef.__VtrigSched_h795a10df__0.commit(
                                                   "@([event] tb_edt.dut.u_pll.tick)");
    }
}

void Vtb_edt___024root___timing_resume(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___timing_resume\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((0x0000000000000080ULL & vlSelfRef.__VactTriggered
         [0U])) {
        vlSelfRef.__VtrigSched_h7ee32cf3__0.resume(
                                                   "@( tb_edt.pll_lock)");
    }
    if ((0x0000000000000100ULL & vlSelfRef.__VactTriggered
         [0U])) {
        vlSelfRef.__VtrigSched_h795a10df__0.resume(
                                                   "@([event] tb_edt.dut.u_pll.tick)");
    }
    if ((0x0000000000000040ULL & vlSelfRef.__VactTriggered
         [0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtb_edt___024root___trigger_orInto__act(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___trigger_orInto__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

bool Vtb_edt___024root___eval_phase__act(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_phase__act\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    Vtb_edt___024root___eval_triggers__act(vlSelf);
    Vtb_edt___024root___timing_commit(vlSelf);
    Vtb_edt___024root___trigger_orInto__act(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtb_edt___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        Vtb_edt___024root___timing_resume(vlSelf);
        Vtb_edt___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

void Vtb_edt___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

bool Vtb_edt___024root___eval_phase__nba(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_phase__nba\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtb_edt___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        Vtb_edt___024root___eval_nba(vlSelf);
        Vtb_edt___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

void Vtb_edt___024root___eval(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00000064U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtb_edt___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("edt/toy/tb_edt.v", 3, "", "NBA region did not converge after 100 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00000064U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                Vtb_edt___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                VL_FATAL_MT("edt/toy/tb_edt.v", 3, "", "Active region did not converge after 100 tries");
            }
            vlSelfRef.__VactIterCount = ((IData)(1U) 
                                         + vlSelfRef.__VactIterCount);
        } while (Vtb_edt___024root___eval_phase__act(vlSelf));
    } while (Vtb_edt___024root___eval_phase__nba(vlSelf));
}

#ifdef VL_DEBUG
void Vtb_edt___024root___eval_debug_assertions(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_debug_assertions\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
