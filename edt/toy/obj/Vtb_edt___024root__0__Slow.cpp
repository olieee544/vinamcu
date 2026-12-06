// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_edt.h for the primary calling header

#include "Vtb_edt__pch.h"

VL_ATTR_COLD void Vtb_edt___024root___eval_static(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_static\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__ref_clk = 0U;
    vlSelfRef.tb_edt__DOT__tclk = 0U;
    vlSelfRef.tb_edt__DOT__rclk = 0U;
    vlSelfRef.tb_edt__DOT__jclk = 0U;
    vlSelfRef.tb_edt__DOT__se = 0U;
    vlSelfRef.tb_edt__DOT__err_eo = 0U;
    vlSelfRef.tb_edt__DOT__err_do = 0U;
    vlSelfRef.tb_edt__DOT__err_po = 0U;
    vlSelfRef.tb_edt__DOT__err_clk = 0U;
    vlSelfRef.tb_edt__DOT__chk_eo = 0U;
    vlSelfRef.tb_edt__DOT__chk_do = 0U;
    vlSelfRef.tb_edt__DOT__chk_po = 0U;
    vlSelfRef.tb_edt__DOT__npulse = 0U;
    vlSelfRef.tb_edt__DOT__in_cap = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__tclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__ref_clk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__rclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__jclk__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__tb_edt__DOT__pll_lock__0 
        = vlSelfRef.tb_edt__DOT__pll_lock;
}

VL_ATTR_COLD void Vtb_edt___024root___eval_static__TOP(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_static__TOP\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.tb_edt__DOT__ref_clk = 0U;
    vlSelfRef.tb_edt__DOT__tclk = 0U;
    vlSelfRef.tb_edt__DOT__rclk = 0U;
    vlSelfRef.tb_edt__DOT__jclk = 0U;
    vlSelfRef.tb_edt__DOT__se = 0U;
    vlSelfRef.tb_edt__DOT__err_eo = 0U;
    vlSelfRef.tb_edt__DOT__err_do = 0U;
    vlSelfRef.tb_edt__DOT__err_po = 0U;
    vlSelfRef.tb_edt__DOT__err_clk = 0U;
    vlSelfRef.tb_edt__DOT__chk_eo = 0U;
    vlSelfRef.tb_edt__DOT__chk_do = 0U;
    vlSelfRef.tb_edt__DOT__chk_po = 0U;
    vlSelfRef.tb_edt__DOT__npulse = 0U;
    vlSelfRef.tb_edt__DOT__in_cap = 0U;
}

VL_ATTR_COLD void Vtb_edt___024root___eval_initial__TOP(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_initial__TOP\n"); );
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
}

VL_ATTR_COLD void Vtb_edt___024root___eval_final(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_final\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_edt___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtb_edt___024root___eval_phase__stl(Vtb_edt___024root* vlSelf);

VL_ATTR_COLD void Vtb_edt___024root___eval_settle(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_settle\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VstlIterCount;
    // Body
    __VstlIterCount = 0U;
    vlSelfRef.__VstlFirstIteration = 1U;
    do {
        if (VL_UNLIKELY(((0x00000064U < __VstlIterCount)))) {
#ifdef VL_DEBUG
            Vtb_edt___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
            VL_FATAL_MT("edt/toy/tb_edt.v", 3, "", "Settle region did not converge after 100 tries");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
    } while (Vtb_edt___024root___eval_phase__stl(vlSelf));
}

VL_ATTR_COLD void Vtb_edt___024root___eval_triggers__stl(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_triggers__stl\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered
                                      [0U]) | (IData)((IData)(vlSelfRef.__VstlFirstIteration)));
    vlSelfRef.__VstlFirstIteration = 0U;
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtb_edt___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
}

VL_ATTR_COLD bool Vtb_edt___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_edt___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_edt___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vtb_edt___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vtb_edt___024root___stl_sequent__TOP__0(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___stl_sequent__TOP__0\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_1;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_1 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_2;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_2 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_3;
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_3 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g6;
    tb_edt__DOT__dut__DOT__u_core__DOT__g6 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g30;
    tb_edt__DOT__dut__DOT__u_core__DOT__g30 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g31;
    tb_edt__DOT__dut__DOT__u_core__DOT__g31 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g32;
    tb_edt__DOT__dut__DOT__u_core__DOT__g32 = 0;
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
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g99;
    tb_edt__DOT__dut__DOT__u_core__DOT__g99 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g102;
    tb_edt__DOT__dut__DOT__u_core__DOT__g102 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g131;
    tb_edt__DOT__dut__DOT__u_core__DOT__g131 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g168;
    tb_edt__DOT__dut__DOT__u_core__DOT__g168 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g224;
    tb_edt__DOT__dut__DOT__u_core__DOT__g224 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g244;
    tb_edt__DOT__dut__DOT__u_core__DOT__g244 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g256;
    tb_edt__DOT__dut__DOT__u_core__DOT__g256 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g609;
    tb_edt__DOT__dut__DOT__u_core__DOT__g609 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g623;
    tb_edt__DOT__dut__DOT__u_core__DOT__g623 = 0;
    CData/*0:0*/ tb_edt__DOT__dut__DOT__u_core__DOT__g678;
    tb_edt__DOT__dut__DOT__u_core__DOT__g678 = 0;
    CData/*0:0*/ __VdfgRegularize_he50b618e_0_0;
    __VdfgRegularize_he50b618e_0_0 = 0;
    // Body
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_0 
        = (1U & ((vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s 
                  >> 0x0000001fU) ^ (IData)(vlSelfRef.tb_edt__DOT__edt_in)));
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_2 
        = (1U & VL_REDXOR_32((0x08002000U & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)));
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_3 
        = (1U & VL_REDXOR_32((0x90000000U & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)));
    tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT____VdfgRegularize_h3367002c_0_1 
        = (1U & VL_REDXOR_8((0x00000042U & vlSelfRef.tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_1 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23)) 
                 >> 4U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g201 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                     >> 4U)) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                                >> 5U)));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g185 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                     >> 4U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27) 
                                >> 1U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_2 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19) 
                  >> 4U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                            >> 2U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_4 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0) 
                  >> 1U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1) 
                            >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g111 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                  >> 1U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                            >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g249 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                     >> 4U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                                 >> 5U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                                           >> 2U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_3 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9)) 
                 >> 3U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g28 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                  >> 4U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                            >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                    >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g25 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
                  >> 5U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                            >> 2U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g120 
        = (IData)((9U == (9U & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g202 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                  & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27)) 
                 >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18)) 
                 >> 3U));
    tb_edt__DOT__dut__DOT__u_core__DOT__g66 = (1U & 
                                               ((~ 
                                                 ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
                                                  >> 5U)) 
                                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                                                   >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g108 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                    >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_1 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                  >> 1U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                            >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                    >> 2U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g63 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                  >> 1U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                            >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                    >> 5U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_1 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22)) 
                 | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                     >> 5U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_2 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                    >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                  >> 2U) ^ ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                            >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1 
        = (1U & (~ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                     >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                               >> 2U))));
    tb_edt__DOT__dut__DOT__u_core__DOT__g31 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                 >> 4U) 
                                                & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                                                    >> 2U) 
                                                   | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                                      >> 5U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g10 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                    >> 2U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                              >> 5U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g168 = (1U 
                                                & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                                                   ^ 
                                                   ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                                    >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g23 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
                  >> 5U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                            >> 2U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g77 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                  >> 2U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7) 
                            >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17)) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
              >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_4 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7) 
                  >> 2U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_1 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                     >> 5U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                  >> 4U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                            >> 2U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s19) 
                  >> 1U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                            >> 2U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g85 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
                                                 >> 4U) 
                                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                                                   >> 1U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s7)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g51 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s1) 
                                                 >> 1U) 
                                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                                                   >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                  >> 1U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                            >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g86 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s27) 
                  >> 2U) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                            >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g7 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
              >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
            & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
               >> 5U)) & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                           >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                                     >> 5U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g6 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                                              & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6) 
                                                 >> 5U));
    tb_edt__DOT__dut__DOT__u_core__DOT__g35 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                                                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16)) 
                                                >> 5U));
    tb_edt__DOT__dut__DOT__u_core__DOT__g32 = (1U & 
                                               ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                     >> 3U)) | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                                >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g9 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                  >> 3U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g30 = (1U & 
                                               (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
                                                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15)) 
                                                >> 2U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                  >> 5U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s0)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                    >> 5U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s16) 
                              >> 4U)));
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
    tb_edt__DOT__dut__DOT__u_core__DOT__g256 = (1U 
                                                & ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                                                     >> 2U) 
                                                    & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
                                                       >> 3U)) 
                                                   | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g185)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g244 = (1U 
                                                & ((~ 
                                                    ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                                                     >> 1U)) 
                                                   ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_2)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313 
        = ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
             >> 2U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_0)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g111));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s26) 
               >> 2U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22) 
                 ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                     >> 1U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g25))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_5 
        = (1U ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                  >> 5U) ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g66)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g207 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                    >> 5U) ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g66)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                     >> 1U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                                 >> 3U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g108))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g110 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g63) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5)) 
                 & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                    | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                       >> 3U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s9) 
            >> 4U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g362 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1) 
                 | (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
                       >> 3U))));
    tb_edt__DOT__dut__DOT__u_core__DOT__g102 = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g31) 
                                                ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22) 
                                                   >> 5U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
               >> 1U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g23));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g77) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
              >> 2U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170)) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g168));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_4) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g10));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g177 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g120) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47));
    tb_edt__DOT__dut__DOT__u_core__DOT__g99 = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                                                >> 3U) 
                                               & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_4) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g85));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g162 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g85) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
              & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                 >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g24 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s2) 
              >> 3U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g124 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g51) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g52 
        = (1U ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                  >> 5U) ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g51)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g133 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
               >> 3U)) & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g51));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_1 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r0) 
                     >> 1U)) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2) 
                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                                   >> 4U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_4 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s13) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g86)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g7) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s10) 
            >> 4U) & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g6));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g6) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
              >> 3U));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112) 
                 ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s25) 
                     >> 1U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g170))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_1 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
                  >> 4U) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_0 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
                     >> 4U)) | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17) 
                                 >> 2U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g9))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_5 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s17)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g9));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g9) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                    >> 1U)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g71 = (1U & 
                                               ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g30) 
                                                | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                                                   >> 3U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
              >> 2U));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g250 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g7) 
                    | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                       >> 4U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g86));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_5 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g35) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s20) 
            >> 5U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1) 
           | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g256));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_3 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2)) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g244));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262) 
           | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g168));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g180 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                     >> 1U)) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g263 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d29_3)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
            & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g362)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_2 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28) 
               >> 3U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g302 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231) 
                 | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s6) 
                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11)) 
                    >> 5U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_2 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_2) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_5)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_5 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s22)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g177)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                     >> 4U)) | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g99)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g162) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g98 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g35) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g24));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g28) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g52));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g383 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g52) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g110)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g249));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g439 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_0) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g207) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g42));
    tb_edt__DOT__dut__DOT__u_core__DOT__g131 = (1U 
                                                & ((~ 
                                                    ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g31) 
                                                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                                                        >> 2U))) 
                                                   | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g59)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g252 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g28));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_1) 
                 ^ (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                     >> 3U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s28))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158 
        = (1U ^ ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g30) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_5) 
              & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s30) 
                 >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g112) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g297 
        = (1U & ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s15) 
                     >> 1U)) ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g71)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
            >> 4U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s14) 
                      & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g71)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g284 
        = (((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s3) 
                >> 3U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                    >> 4U)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s21) 
                  >> 3U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_5) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g364 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g124));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g184 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165) 
                  | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3)) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s29) 
            >> 4U) & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__k0) 
                       >> 1U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g86) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g302) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_3 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s11) 
               >> 5U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g296 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_2) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g318 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g188 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g98) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g222 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g51) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_4) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g98)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d10_3) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g77));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g110) 
           & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s23) 
               >> 5U) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_4)));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_1 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g307)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g117) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_3) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_2)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1 
        = (IData)((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                    >> 5U) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g386 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_2) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_4))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g217 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g101));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g340 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g102) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g284));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g241 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g102) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
               >> 5U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g244));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g344 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g108) 
              & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
                  >> 1U) & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__r1) 
                            >> 2U))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g265 
        = ((~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s5) 
               >> 4U)) & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g372 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g184) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g133));
    __VdfgRegularize_he50b618e_0_0 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210) 
                                      & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g467 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g201) 
                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g297))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g79) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g190));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g297) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_5) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g296));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g250) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g296));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g318) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g252));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g188) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g280));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g131) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g188));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_4 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_1) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g133)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g222));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g222));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_1 
        = (1U & (~ ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g224) 
                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g224) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g105));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g531 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165)) 
                 | (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g201) 
                     & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342)) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g439))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g379 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
            | ((((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s18) 
                 >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s12) 
                           >> 5U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_5))) 
           & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g91) 
               | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g63)) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g428 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g302) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g386));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g156) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_5))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_4 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g220) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g217));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g217) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g85));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g256));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g308 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_5) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g433 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g315 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g131));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g323) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g450 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g344));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g344) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g111));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g380 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_4) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g265));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g437 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g372) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g453 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g260) 
           & (IData)(__VdfgRegularize_he50b618e_0_0));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g250) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g589 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0)) 
                 & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213)) 
                    ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496 
        = ((IData)(__VdfgRegularize_he50b618e_0_0) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g407) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_1 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g456 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g463 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_4) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g234));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g436 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_1) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d25_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g309) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_1));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g613 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g531)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g509 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g399) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g522 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d24_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
                 | ((~ ((IData)(vlSelfRef.tb_edt__DOT__gpio_in) 
                        >> 1U)) | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g25))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g584 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_2)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g47) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d20_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d27_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g308));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g367 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g308) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g218));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g477 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g433) 
           & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d26_5)) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g383)));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_0) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_2 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g350)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_0));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g552 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g444) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g380));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g380) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g433));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g380) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_1) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_4)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g231) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g437));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g471 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g453) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d8_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d19_2) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d4_1) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g266) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_1) 
              ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g99)));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g543 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d17_1) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g511 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g327) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3 
        = (1U & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g248) 
                  | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s24) 
                     | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s8) 
                        >> 1U))) ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g310) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g165));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g728 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g613));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g446 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g217) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g267)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g288)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_0 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g383))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g570 
        = (((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g158)) 
            | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g342));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g336) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g202));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g530 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g367) 
            & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g192)) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g313));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g477));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g614 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d22_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d31_2));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_2)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g372) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g528));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_5) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g339));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d6_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g278));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g368) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g219));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g626 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d13_4)) 
                 ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g511) 
                    ^ ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g167)) 
                       & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g301)))));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480 
        = (1U ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g103) 
                 ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g585 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g113)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_4) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g446))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g604 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g536) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d1_3));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g657 
        = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432))));
    tb_edt__DOT__dut__DOT__u_core__DOT__g678 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g522) 
                                                | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g213)) 
                                                   & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g432) 
                                                       ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d5_3)) 
                                                      & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g570))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4 
        = (1U & (~ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d16_0) 
                    & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g426))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d15_2 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645) 
            ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g500));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g682 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g463) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g495) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g645)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d2_2 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_4));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g575 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g472)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g716 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g400)) 
                 | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516)));
    tb_edt__DOT__dut__DOT__u_core__DOT__g623 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g389) 
                                                & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g516));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_4) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d11_4) 
              ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g397 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g390) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g210));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g497 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g480) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g262));
    tb_edt__DOT__dut__DOT__u_core__DOT__g609 = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g409) 
                                                | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g597));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d23_1 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d12_5) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g450) 
              & (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g678)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d9_5 
        = (1U & ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g496)) 
                 | ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g312) 
                    | (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g678))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_4) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d18_3 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g682) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g567));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d0_0 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g616) 
           & (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__s31) 
               >> 4U) ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d30_1) 
                         ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g575))));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g635 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623) 
           ^ ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g604) 
              | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g584)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g812 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617) 
           & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g481) 
              & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g450)));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_5 
        = (((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2) 
            ^ (IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623)) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g617));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_1 
        = ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g22)) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g397));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g508 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g497) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_3));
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
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g620) 
           | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g485));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_4 
        = ((IData)(tb_edt__DOT__dut__DOT__u_core__DOT__g623) 
           & (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d3_1));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g725 
        = ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g508) 
           ^ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__g638));
    vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d14_3 
        = (1U & ((IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d7_4) 
                 | ((~ (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d21_1)) 
                    | (IData)(vlSelfRef.tb_edt__DOT__dut__DOT__u_core__DOT__d28_0))));
}

VL_ATTR_COLD void Vtb_edt___024root___eval_stl(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_stl\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
        Vtb_edt___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD bool Vtb_edt___024root___eval_phase__stl(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___eval_phase__stl\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtb_edt___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = Vtb_edt___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        Vtb_edt___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

bool Vtb_edt___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtb_edt___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtb_edt___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge tb_edt.tclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge tb_edt.ref_clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(posedge tb_edt.rclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(negedge tb_edt.jclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @(posedge tb_edt.jclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @(edge tb_edt.jclk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
    if ((1U & (IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @( tb_edt.pll_lock)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 8U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 8 is active: @([event] tb_edt.dut.u_pll.tick)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtb_edt___024root___ctor_var_reset(Vtb_edt___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtb_edt___024root___ctor_var_reset\n"); );
    Vtb_edt__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->tb_edt__DOT__ref_clk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11113973463821108215ull);
    vlSelf->tb_edt__DOT__tclk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16754204622147175799ull);
    vlSelf->tb_edt__DOT__rclk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8868825243281845396ull);
    vlSelf->tb_edt__DOT__jclk = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3587077539430414660ull);
    vlSelf->tb_edt__DOT__se = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8135809683876200753ull);
    vlSelf->tb_edt__DOT__gpio_in = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 5807792035605525617ull);
    vlSelf->tb_edt__DOT__pll_lock = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4306737796385293383ull);
    vlSelf->tb_edt__DOT__edt_in = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 1771833617722383423ull);
    vlSelf->tb_edt__DOT__edt_out = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 9753781725481780714ull);
    vlSelf->tb_edt__DOT__scan_in_rtc = VL_SCOPED_RAND_RESET_I(2, __VscopeHash, 16891262722646532322ull);
    vlSelf->tb_edt__DOT__scan_in_tck = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16622481830000856271ull);
    for (int __Vi0 = 0; __Vi0 < 91; ++__Vi0) {
        vlSelf->tb_edt__DOT__x_m[__Vi0] = VL_SCOPED_RAND_RESET_I(28, __VscopeHash, 8060107225759181957ull);
    }
    for (int __Vi0 = 0; __Vi0 < 91; ++__Vi0) {
        vlSelf->tb_edt__DOT__pi_m[__Vi0] = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 14679709717926767435ull);
    }
    for (int __Vi0 = 0; __Vi0 < 91; ++__Vi0) {
        vlSelf->tb_edt__DOT__dl_m[__Vi0] = VL_SCOPED_RAND_RESET_I(14, __VscopeHash, 3274852404481867775ull);
    }
    for (int __Vi0 = 0; __Vi0 < 91; ++__Vi0) {
        vlSelf->tb_edt__DOT__do_m[__Vi0] = VL_SCOPED_RAND_RESET_I(14, __VscopeHash, 1128251517236252789ull);
    }
    for (int __Vi0 = 0; __Vi0 < 91; ++__Vi0) {
        vlSelf->tb_edt__DOT__eo_m[__Vi0] = VL_SCOPED_RAND_RESET_I(24, __VscopeHash, 17087452881482247488ull);
    }
    for (int __Vi0 = 0; __Vi0 < 91; ++__Vi0) {
        vlSelf->tb_edt__DOT__po_m[__Vi0] = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 1794971314906347678ull);
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->tb_edt__DOT__dm_m[__Vi0] = VL_SCOPED_RAND_RESET_I(14, __VscopeHash, 520521943755018956ull);
    }
    vlSelf->tb_edt__DOT__u = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13089264153782295855ull);
    vlSelf->tb_edt__DOT__err_eo = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7905755494901948898ull);
    vlSelf->tb_edt__DOT__err_do = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 13239039955696324738ull);
    vlSelf->tb_edt__DOT__err_po = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6354642116257118394ull);
    vlSelf->tb_edt__DOT__err_clk = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6215802004385822160ull);
    vlSelf->tb_edt__DOT__chk_eo = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 11197535411524774815ull);
    vlSelf->tb_edt__DOT__chk_do = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3639520957939988741ull);
    vlSelf->tb_edt__DOT__chk_po = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2185929937702412262ull);
    vlSelf->tb_edt__DOT__xc = VL_SCOPED_RAND_RESET_I(28, __VscopeHash, 2570875960483611164ull);
    vlSelf->tb_edt__DOT__dlc = VL_SCOPED_RAND_RESET_I(14, __VscopeHash, 16268055410796333030ull);
    vlSelf->tb_edt__DOT__doc = VL_SCOPED_RAND_RESET_I(14, __VscopeHash, 6047045996452234185ull);
    vlSelf->tb_edt__DOT__eoc = VL_SCOPED_RAND_RESET_I(24, __VscopeHash, 16767107069617920803ull);
    vlSelf->tb_edt__DOT__npulse = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 7107878093751543486ull);
    vlSelf->tb_edt__DOT__in_cap = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7316510636313774027ull);
    vlSelf->tb_edt__DOT__dut__DOT__chain_in = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 16303506801857303790ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_pll__DOT__t_last = 0;
    vlSelf->tb_edt__DOT__dut__DOT__u_pll__DOT__period = 0;
    vlSelf->tb_edt__DOT__dut__DOT__u_pll__DOT__half = 0;
    vlSelf->tb_edt__DOT__dut__DOT__u_pll__DOT__n = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 3343593537921664522ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_pll__DOT__gen__DOT__i = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10850499669479618300ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__s = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 2908653497366019421ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_edt__DOT__u_dec__DOT__nxt = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 6178832796441668351ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s0 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 3371118985996930906ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s1 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 8527493831327860940ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s2 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 8157259509956903859ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s3 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 4094927117354004464ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s4 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 14954749855046562019ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s5 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 2948760758361961264ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s6 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 12358778948061303059ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s7 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 18245763222069109798ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s8 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 5302103323875662309ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s9 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 11298922899814058495ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s10 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 7817318587294096946ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s11 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 2101675080768677882ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s12 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 4115813583522313496ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s13 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 17711813986056514290ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s14 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 7747934003043166864ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s15 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 9493103219767258620ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s16 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 4811706694852334905ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s17 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 5357875977070268045ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s18 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 10865061610279016262ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s19 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 11688858312965347796ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s20 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 13806079966325746022ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s21 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 16783750829420790799ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s22 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 13444691252807166246ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s23 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 683262905618644998ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s24 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 6734625415437820872ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s25 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 5464872476560935763ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s26 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 15958273713870898143ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s27 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 15692905783981471109ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s28 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 93729125220115847ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s29 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 7432510932375374057ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s30 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 10892069534037274988ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__s31 = VL_SCOPED_RAND_RESET_I(6, __VscopeHash, 9284364655846264209ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__r0 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 12457043989867691672ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__r1 = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 2185448757247935576ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__k0 = VL_SCOPED_RAND_RESET_I(5, __VscopeHash, 17045008336549500264ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g7 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2419409189391874068ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g9 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1174532621579212240ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g10 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11039174761847777183ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g22 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7610225440084113411ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g23 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10389641638418794288ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g24 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2520123971484410944ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g25 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16285471520278873061ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g28 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11087527155356378961ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g42 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17874172812348904712ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g47 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9628735622195539496ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g52 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1198416187405906047ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g59 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12124335011763877718ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g63 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10930126125113433175ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g77 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11762199800259784130ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g79 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14964572838465339022ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g86 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 817986021343902468ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g91 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5130962767902234605ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g98 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6832767486445902271ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g101 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2823424364893402769ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g103 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17177180267028784641ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g105 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11325732167825146309ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g108 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14881604085131313154ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g110 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11216551136235578219ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g111 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3270296103611002204ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g112 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7123562964661261208ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g113 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16332038515045453072ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g117 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18098913095785821569ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g120 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13908283311558267560ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g124 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2556379279352477424ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g133 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16263862091382550372ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g156 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2293936973690785864ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g158 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1954205243381453186ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g162 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6278421212678065545ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g165 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15446152054996179967ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g167 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15298151848154108094ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g170 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10484181023813681759ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g177 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1938572905413453199ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g180 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 353536633878209015ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g184 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18348927828653821635ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g185 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1451591917318480928ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g188 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11708193629257580274ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g190 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13322478922359905670ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g192 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7126717561838892463ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g201 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11839017936590706429ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g202 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14851840067033412803ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g207 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 561823467045904066ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g210 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3629629800218444143ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g213 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14782665170546279355ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g217 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8667762593773525477ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g218 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9310523935597444460ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g219 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 72255412272214839ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g220 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15772108580819888654ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g222 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11835427328619040385ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g231 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6980711796212175112ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g234 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10949540868569438721ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g241 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11438386665980621235ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g248 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15614789228705494126ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g249 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15319968225084446940ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g250 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14087212896315143109ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g252 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5941981261233025844ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g260 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1057727543177148870ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g262 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17138243950370533069ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g263 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12210762913505036840ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g265 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6015001552983783955ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g266 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5279040832590316391ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g267 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16392070067815656286ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g278 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8578153823175714168ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g280 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5165598217891377759ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g284 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5899003330882648729ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g288 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2277043127245250734ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g296 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7696306629516731792ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g297 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1476812101950376641ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g301 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12862398475244731537ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g302 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2401915569262283833ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g307 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18153015485855945358ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g308 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9157023880456657915ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g309 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9932990735952730752ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g310 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2996787514821762991ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g312 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13413754224176469265ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g313 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12057262858364039462ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g315 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3912031223281913528ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g318 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1723602599580450633ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g321 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17727762894343327647ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g323 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13634774722768969722ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g327 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7519872145996326322ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g336 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9611888507671904270ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g339 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6801445100632389281ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g340 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11984242566613415463ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g342 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5788481206092176909ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g344 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14591561877961301758ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g350 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9183481318981734454ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g362 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12568612472193167906ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g364 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12305157994623969296ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g367 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11488338490482186723ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g368 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 878460847597258330ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g372 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9652396953834355424ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g379 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16237256029060844954ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g380 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6528273622666015786ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g383 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11455754659531595855ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g386 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13475113457327855451ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g389 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9936145333130162348ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g390 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5683131870682829577ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g397 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7473631677888743611ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g399 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3231248769412190826ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g400 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5614716528167052441ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g407 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4615301330204476150ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g409 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17638084880266722709ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g426 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8360385632489243864ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g428 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16637634681734619897ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g432 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6352710721954371038ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g433 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3769124577651769501ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g436 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11491931267809547607ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g437 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10205977583004573542ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g439 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6847471856936355313ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g444 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9400587178832056168ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g446 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15948121999658890503ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g450 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13859588305375575122ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g453 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1632338759232333699ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g456 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 632923561269682172ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g463 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14161467587716679051ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g467 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17466672129738016667ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g471 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13423473393929409236ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g472 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3773750186192981839ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g477 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10573769224075612495ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g480 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3668400850783624656ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g481 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1084814706481030249ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g485 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13153093785269135702ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g495 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4648884645275826584ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g496 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5817477609723344464ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g497 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8214963861711665108ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g500 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8592762108346616472ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g508 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7538223021534111743ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g509 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16746698571918440484ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g511 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17133889086530610424ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g516 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6189929677210557038ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g522 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3358229850837547560ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g528 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16931006365311320358ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g530 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11393523355978271904ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g531 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 533735436160632746ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g536 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6922299789632333081ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g543 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7411145587043430826ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g552 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10059971817377952690ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g567 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14731056655394428142ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g570 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5055566807219154173ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g575 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7338380082584608256ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g584 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4237989918461526541ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g585 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16465239464604623068ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g589 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5038542317577945510ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g597 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 962142624850755546ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g604 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11117970671672904054ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g613 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6263255139266226810ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g614 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6703323386555601570ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g616 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10232084211623606066ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g617 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12734811572177731466ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g620 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4650259634025192837ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g626 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12701106617443333634ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g631 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9943753625859850073ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g635 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8762391891848597826ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g638 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10403496962152136016ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g645 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5560999373607067518ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g657 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4452403144054643445ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g672 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3205420593782714701ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g682 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9313505980044017512ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g716 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 800933709611254879ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g725 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14763908489162735541ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g728 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 641459244440246336ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__g812 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17177540825544449128ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d0_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18163613261742858809ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d0_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15797385595226594452ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d1_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13807944003437913158ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d1_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4011507939502109240ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d1_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10964299639480025931ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d2_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14353799904070682451ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d2_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9238312525260559739ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d2_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8158038543549493050ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d2_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5145324353686362568ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d2_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8238897327297936413ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d3_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16153147298220861333ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d3_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10301699199017203058ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d3_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12240199213064958809ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d3_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7124711834254993789ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d4_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15976464285021797828ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d4_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15230290402466895959ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d4_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4077255032139152355ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d4_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15082290195625090389ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d5_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4077289850014024810ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d5_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7643369066449912995ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d5_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2527881687639824968ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d5_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14190903887276563780ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d6_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5653927474661170673ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d6_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6274458120080013769ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d7_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2874795803689778206ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d7_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12271277696018327839ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d8_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13547955027261266452ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d8_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4268833855290087220ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d8_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3522659972735154260ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d8_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16748675559068876595ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d8_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 240431499407077020ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d9_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1533218380946497702ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d9_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17401256706186414545ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d9_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11434354336255788181ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d9_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9814300552294629933ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d10_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9836566904845682589ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d10_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4052875977392286131ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d10_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5726552155776137429ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d10_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12301733852913840123ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d11_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5024603887238306375ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d11_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6944923846855280086ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d11_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16413777519808162792ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d12_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6460998388932872036ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d12_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11074482259138235398ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d12_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11627139886327340953ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d13_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14188797946209751989ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d13_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5210907545453056363ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d13_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 4350009920651774826ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d13_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 320238206673995983ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d14_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7909395960357166201ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d14_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12132727128893714554ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d14_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8102955414916025846ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d14_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14833701678220131953ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d15_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1835339029540187538ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d15_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13569121630588500774ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d15_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1853123820182949633ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d15_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3526799998566820135ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d16_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17922551673262107270ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d16_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11206294614109742574ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d16_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7325138855630514083ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d17_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 908906514756225205ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d17_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16816831778287851865ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d17_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8761533357325106399ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d18_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17137034547225107859ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d18_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16988418591726530309ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d18_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3707816015411414935ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d19_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9173982231083828871ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d19_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12201780958245714846ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d20_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 18223411759134028539ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d20_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2111003468636914921ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d21_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14293426743461565068ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d21_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1627078010714603699ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d21_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9250845862693249471ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d22_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2983229477317394691ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d22_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3176788931876200652ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d22_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11249872143481629097ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d23_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17499988535354573684ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d23_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16698253568511411274ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d23_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 171829454418738128ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d23_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17690252403422344570ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d24_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 7208449255776057154ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d24_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2250356417092261240ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d24_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3741309320892120852ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d25_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15771821053727459486ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d25_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1344874542090724582ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d25_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 10181689580832800574ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d26_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 2028373396623648677ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d26_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 1244423220423279569ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d27_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 6692804645452964660ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d27_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13732860341203815012ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d27_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 15097227087140766475ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d27_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13388251372725575078ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d28_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13739508670701477831ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d28_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17772575971170316005ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d28_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 17962839839238080971ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d28_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12375141924764511890ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d28_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 9491714146108075412ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d29_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13708313833759999582ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d29_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11379977240713880810ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d30_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12142696123926867609ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d30_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3419197504651861266ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d30_5 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 12256012543393805258ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d31_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 5059125612810270515ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d31_4 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 13692407045088589550ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_1 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 14136671970145626836ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d_r0_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 8987975397280969955ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_0 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 16395704830582761007ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_2 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 11633750897076283540ull);
    vlSelf->tb_edt__DOT__dut__DOT__u_core__DOT__d_r1_3 = VL_SCOPED_RAND_RESET_I(1, __VscopeHash, 3829837246674615079ull);
    vlSelf->__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__s20 = 0;
    vlSelf->__Vdly__tb_edt__DOT__dut__DOT__u_core__DOT__k0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__tb_edt__DOT__tclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_edt__DOT__ref_clk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_edt__DOT__rclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_edt__DOT__jclk__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__tb_edt__DOT__pll_lock__0 = 0;
    vlSelf->__VactDidInit = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
}
