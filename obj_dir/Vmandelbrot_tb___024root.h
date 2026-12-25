// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vmandelbrot_tb.h for the primary calling header

#ifndef VERILATED_VMANDELBROT_TB___024ROOT_H_
#define VERILATED_VMANDELBROT_TB___024ROOT_H_  // guard

#include "verilated.h"
#include "verilated_timing.h"


class Vmandelbrot_tb__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vmandelbrot_tb___024root final {
  public:

    // TRIVIALLY CONSTRUCTIBLE STATE
    ::CData/*0:0*/ mandelbrot_tb__DOT__clk;
    ::IData/*31:0*/ __Vi;
    ::VlUnpacked<::QData/*63:0*/, 1> __VstlTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VicoTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggered;
    ::VlUnpacked<::QData/*63:0*/, 1> __VactTriggeredAcc;
    ::VlUnpacked<::QData/*63:0*/, 1> __VnbaTriggered;

    // NOT TRIVIALLY CONSTRUCTIBLE STATE
    union {
        struct {
            ::VlDelayScheduler __VdlySched;
        } __Vnontrivs;
    };

    // INTERNAL VARIABLES
    Vmandelbrot_tb__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vmandelbrot_tb___024root(Vmandelbrot_tb__Syms* symsp, const char* namep);
    ~Vmandelbrot_tb___024root();
    VL_UNCOPYABLE(Vmandelbrot_tb___024root);
    VL_UNMOVABLE(Vmandelbrot_tb___024root);

    // INTERNAL METHODS
};


#endif  // guard
