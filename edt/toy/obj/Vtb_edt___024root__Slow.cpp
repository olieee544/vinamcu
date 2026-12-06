// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtb_edt.h for the primary calling header

#include "Vtb_edt__pch.h"

void Vtb_edt___024root___ctor_var_reset(Vtb_edt___024root* vlSelf);

Vtb_edt___024root::Vtb_edt___024root(Vtb_edt__Syms* symsp, const char* namep)
    : __VdlySched{*symsp->_vm_contextp__}
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vtb_edt___024root___ctor_var_reset(this);
}

void Vtb_edt___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vtb_edt___024root::~Vtb_edt___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
