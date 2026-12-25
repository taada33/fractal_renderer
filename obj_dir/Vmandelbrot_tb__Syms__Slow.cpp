// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vmandelbrot_tb__pch.h"


void Vmandelbrot_tb__Syms__ctor(Vmandelbrot_tb__Syms* vlSymsp, const char* namep) {
    // Setup top module instance
    VL_INPLACE_CONSTRUCT(vlSymsp->vlInst.TOP, vlSymsp, namep);
    // Check resources
    Verilated::stackCheck(2164);
    // Setup names of the model and of its top module instances
    vlSymsp->__Vm_topNames[0] = vlSymsp->name();
    vlSymsp->__Vm_topNames[1] = vlSymsp->__Vm_isRoot ? Verilated::catName(vlSymsp->name(), "mandelbrot_tb") : vlSymsp->name();
    // Setup sub module instances
    // Configure time unit / time precision
    vlSymsp->_vm_contextp__->timeunit(-12);
    vlSymsp->_vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
    // Setup export functions - final: 0
    // Setup export functions - final: 1
}

Vmandelbrot_tb__Syms::Vmandelbrot_tb__Syms(VerilatedContext* contextp, Vmandelbrot_tb* modelp, const char* namep, bool isRoot)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    , __Vm_isRoot{isRoot}
    , __Vm_didInit{modelp->m_didInit}
{
    Vmandelbrot_tb__Syms__ctor(this, namep);
}

void Vmandelbrot_tb__Syms__dtor(Vmandelbrot_tb__Syms* vlSymsp) {
    // Tear down scopes
    // Tear down sub module instances
    // Tear down top module instance
    VL_INPLACE_DESTRUCT(vlSymsp->vlInst.TOP);
}

Vmandelbrot_tb__Syms::~Vmandelbrot_tb__Syms() {
    Vmandelbrot_tb__Syms__dtor(this);
}
