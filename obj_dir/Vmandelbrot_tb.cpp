// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vmandelbrot_tb__pch.h"

//============================================================
// Constructors

Vmandelbrot_tb::Vmandelbrot_tb(VerilatedContext* _vcontextp__, const char* _vcname__)
    : Vmandelbrot_tb{_vcontextp__, _vcname__, true} {}

Vmandelbrot_tb::Vmandelbrot_tb(VerilatedContext* _vcontextp__, const char* _vcname__, bool _vcisRoot__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vmandelbrot_tb__Syms(contextp(), this, _vcname__, _vcisRoot__)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , rootp{&(vlSymsp->vlInst.TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vmandelbrot_tb::Vmandelbrot_tb(const char* _vcname__)
    : Vmandelbrot_tb(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vmandelbrot_tb::~Vmandelbrot_tb() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vmandelbrot_tb___024root___eval_debug_assertions(Vmandelbrot_tb___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vmandelbrot_tb___024root___eval_static(Vmandelbrot_tb___024root* vlSelf);
void Vmandelbrot_tb___024root___eval_initial(Vmandelbrot_tb___024root* vlSelf);
VL_ATTR_COLD bool Vmandelbrot_tb___024root___eval_stl(Vmandelbrot_tb___024root* vlSelf, ::CData/*0:0*/ firstIteration);
void Vmandelbrot_tb___024root___eval_sample(Vmandelbrot_tb___024root* vlSelf);
bool Vmandelbrot_tb___024root___eval_ico(Vmandelbrot_tb___024root* vlSelf, ::CData/*0:0*/ firstIteration);
bool Vmandelbrot_tb___024root___eval_act(Vmandelbrot_tb___024root* vlSelf);
bool Vmandelbrot_tb___024root___eval_inact(Vmandelbrot_tb___024root* vlSelf);
bool Vmandelbrot_tb___024root___eval_nba(Vmandelbrot_tb___024root* vlSelf);
bool Vmandelbrot_tb___024root___eval_obs(Vmandelbrot_tb___024root* vlSelf);
bool Vmandelbrot_tb___024root___eval_react(Vmandelbrot_tb___024root* vlSelf);
void Vmandelbrot_tb___024root___eval_postponed(Vmandelbrot_tb___024root* vlSelf);
VL_ATTR_COLD void Vmandelbrot_tb___024root___eval_final(Vmandelbrot_tb___024root* vlSelf);
VL_ATTR_COLD void Vmandelbrot_tb___024root___eval_dump_triggers__stl(Vmandelbrot_tb___024root* vlSelf);
VL_ATTR_COLD void Vmandelbrot_tb___024root___eval_dump_triggers__ico(Vmandelbrot_tb___024root* vlSelf);
VL_ATTR_COLD void Vmandelbrot_tb___024root___eval_dump_triggers__act(Vmandelbrot_tb___024root* vlSelf);
VL_ATTR_COLD void Vmandelbrot_tb___024root___eval_dump_triggers__nba(Vmandelbrot_tb___024root* vlSelf);
VL_ATTR_COLD void Vmandelbrot_tb___024root___eval_dump_triggers__obs(Vmandelbrot_tb___024root* vlSelf);
VL_ATTR_COLD void Vmandelbrot_tb___024root___eval_dump_triggers__react(Vmandelbrot_tb___024root* vlSelf);

void Vmandelbrot_tb::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vmandelbrot_tb::eval_step\n"); );
    m_evalLoop.eval();
}

void Vmandelbrot_tb::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vmandelbrot_tb___024root___eval_debug_assertions(&(vlSymsp->vlInst.TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vmandelbrot_tb::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
    vlSymsp->vlInst.TOP.__Vnontrivs.__VdlySched.cleanupForevered();
}

void Vmandelbrot_tb::evalStatic() {
    Vmandelbrot_tb___024root___eval_static(&(vlSymsp->vlInst.TOP));
}

void Vmandelbrot_tb::evalInitial() {
    Vmandelbrot_tb___024root___eval_initial(&(vlSymsp->vlInst.TOP));
}

bool Vmandelbrot_tb::evalStl(bool firstIteration) {
    return Vmandelbrot_tb___024root___eval_stl(&(vlSymsp->vlInst.TOP), firstIteration);
}

void Vmandelbrot_tb::evalSample() {
    Vmandelbrot_tb___024root___eval_sample(&(vlSymsp->vlInst.TOP));
}

bool Vmandelbrot_tb::evalIco(bool firstIteration) {
    return Vmandelbrot_tb___024root___eval_ico(&(vlSymsp->vlInst.TOP), firstIteration);
}

bool Vmandelbrot_tb::evalAct() {
    return Vmandelbrot_tb___024root___eval_act(&(vlSymsp->vlInst.TOP));
}

bool Vmandelbrot_tb::evalInact() {
    return Vmandelbrot_tb___024root___eval_inact(&(vlSymsp->vlInst.TOP));
}

bool Vmandelbrot_tb::evalNba() {
    return Vmandelbrot_tb___024root___eval_nba(&(vlSymsp->vlInst.TOP));
}

bool Vmandelbrot_tb::evalObs() {
    return Vmandelbrot_tb___024root___eval_obs(&(vlSymsp->vlInst.TOP));
}

bool Vmandelbrot_tb::evalReact() {
    return Vmandelbrot_tb___024root___eval_react(&(vlSymsp->vlInst.TOP));
}

void Vmandelbrot_tb::evalPostponed() {
    Vmandelbrot_tb___024root___eval_postponed(&(vlSymsp->vlInst.TOP));
}

void Vmandelbrot_tb::evalFinal() {
    Vmandelbrot_tb___024root___eval_final(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vmandelbrot_tb::dumpTriggersStl() {
    Vmandelbrot_tb___024root___eval_dump_triggers__stl(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vmandelbrot_tb::dumpTriggersIco() {
    Vmandelbrot_tb___024root___eval_dump_triggers__ico(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vmandelbrot_tb::dumpTriggersAct() {
    Vmandelbrot_tb___024root___eval_dump_triggers__act(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vmandelbrot_tb::dumpTriggersNba() {
    Vmandelbrot_tb___024root___eval_dump_triggers__nba(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vmandelbrot_tb::dumpTriggersObs() {
    Vmandelbrot_tb___024root___eval_dump_triggers__obs(&(vlSymsp->vlInst.TOP));
}

VL_ATTR_COLD void Vmandelbrot_tb::dumpTriggersReact() {
    Vmandelbrot_tb___024root___eval_dump_triggers__react(&(vlSymsp->vlInst.TOP));
}

//============================================================
// Events and timing
bool Vmandelbrot_tb::eventsPending() { return !vlSymsp->vlInst.TOP.__Vnontrivs.__VdlySched.empty() && !contextp()->gotFinish(); }

uint64_t Vmandelbrot_tb::nextTimeSlot() { return vlSymsp->vlInst.TOP.__Vnontrivs.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vmandelbrot_tb::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vmandelbrot_tb::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vmandelbrot_tb::hierName() const { return vlSymsp->name(); }
const char* Vmandelbrot_tb::modelName() const { return "Vmandelbrot_tb"; }
unsigned Vmandelbrot_tb::threads() const { return 1; }
void Vmandelbrot_tb::prepareClone() const { contextp()->prepareClone(); }
void Vmandelbrot_tb::atClone() const {
    contextp()->threadPoolpOnClone();
}
