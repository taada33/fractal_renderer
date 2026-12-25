// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VMANDELBROT_TB__SYMS_H_
#define VERILATED_VMANDELBROT_TB__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vmandelbrot_tb.h"

// INCLUDE MODULE CLASSES
#include "Vmandelbrot_tb___024root.h"

// DPI TYPES for DPI Export callbacks (Internal use)

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vmandelbrot_tb__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vmandelbrot_tb* const __Vm_modelp;
    const bool __Vm_isRoot;
    std::string __Vm_topNames[2];
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    union {
        struct {
            Vmandelbrot_tb___024root       TOP;
        } vlInst;
    };

    // CONSTRUCTORS
    Vmandelbrot_tb__Syms(VerilatedContext* contextp, Vmandelbrot_tb* modelp, const char* namep, bool isRoot);
    ~Vmandelbrot_tb__Syms();

    // METHODS
    const char* name() const { return vlInst.TOP.vlNamep; }
};

#endif  // guard
