// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vmandelbrot_tb.h for the primary calling header

#include "Vmandelbrot_tb__pch.h"

void Vmandelbrot_tb___024root___ctor_var_reset(Vmandelbrot_tb___024root* vlSelf);

void Vmandelbrot_tb___024root__ctor(Vmandelbrot_tb___024root* vlSelf, Vmandelbrot_tb__Syms* symsp, const char* namep) {
    vlSelf->vlSymsp = symsp;
    vlSelf->vlNamep = strdup(namep);
    // Construct members
    VL_INPLACE_CONSTRUCT(vlSelf->__Vnontrivs.__VdlySched, *vlSelf->vlSymsp->_vm_contextp__);
    // Reset structure values
    Vmandelbrot_tb___024root___ctor_var_reset(vlSelf);
}

Vmandelbrot_tb___024root::Vmandelbrot_tb___024root(Vmandelbrot_tb__Syms* symsp, const char* namep) {
    Vmandelbrot_tb___024root__ctor(this, symsp, namep);
}

void Vmandelbrot_tb___024root__dtor(Vmandelbrot_tb___024root* vlSelf) {
    // Destroy members
    VL_INPLACE_DESTRUCT(vlSelf->__Vnontrivs.__VdlySched);
    VL_DO_DANGLING(std::free(const_cast<char*>(vlSelf->vlNamep)), vlSelf->vlNamep);
}

Vmandelbrot_tb___024root::~Vmandelbrot_tb___024root() {
    Vmandelbrot_tb___024root__dtor(this);
}
