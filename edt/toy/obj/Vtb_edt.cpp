// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtb_edt__pch.h"

//============================================================
// Constructors

Vtb_edt::Vtb_edt(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtb_edt__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vtb_edt::Vtb_edt(const char* _vcname__)
    : Vtb_edt(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtb_edt::~Vtb_edt() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtb_edt___024root___eval_debug_assertions(Vtb_edt___024root* vlSelf);
#endif  // VL_DEBUG
void Vtb_edt___024root___eval_static(Vtb_edt___024root* vlSelf);
void Vtb_edt___024root___eval_initial(Vtb_edt___024root* vlSelf);
void Vtb_edt___024root___eval_settle(Vtb_edt___024root* vlSelf);
void Vtb_edt___024root___eval(Vtb_edt___024root* vlSelf);

void Vtb_edt::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtb_edt::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtb_edt___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->clearTriggeredEvents();
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        vlSymsp->__Vm_didInit = true;
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtb_edt___024root___eval_static(&(vlSymsp->TOP));
        Vtb_edt___024root___eval_initial(&(vlSymsp->TOP));
        Vtb_edt___024root___eval_settle(&(vlSymsp->TOP));
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtb_edt___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

//============================================================
// Events and timing
bool Vtb_edt::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty(); }

uint64_t Vtb_edt::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtb_edt::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtb_edt___024root___eval_final(Vtb_edt___024root* vlSelf);

VL_ATTR_COLD void Vtb_edt::final() {
    Vtb_edt___024root___eval_final(&(vlSymsp->TOP));
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtb_edt::hierName() const { return vlSymsp->name(); }
const char* Vtb_edt::modelName() const { return "Vtb_edt"; }
unsigned Vtb_edt::threads() const { return 1; }
void Vtb_edt::prepareClone() const { contextp()->prepareClone(); }
void Vtb_edt::atClone() const {
    contextp()->threadPoolpOnClone();
}
