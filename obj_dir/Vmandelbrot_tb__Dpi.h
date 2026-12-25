// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Prototypes for DPI import and export functions.
//
// Verilator includes this file in all generated .cpp files that use DPI functions.
// Manually include this file where DPI .c import functions are declared to ensure
// the C functions match the expectations of the DPI imports.

#ifndef VERILATED_VMANDELBROT_TB__DPI_H_
#define VERILATED_VMANDELBROT_TB__DPI_H_  // guard

#include "svdpi.h"

#ifdef __cplusplus
extern "C" {
#endif


    // DPI IMPORTS
    // DPI import at tb/mandelbrot_tb.sv:10:33
    extern int python_pixel(int px, int py, int width, int height, int M, int N, int i_limit, const svOpenArrayHandle x, const svOpenArrayHandle y);

#ifdef __cplusplus
}
#endif

#endif  // guard
