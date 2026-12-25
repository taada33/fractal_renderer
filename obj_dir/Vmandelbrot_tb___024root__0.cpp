// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vmandelbrot_tb.h for the primary calling header

#include "Vmandelbrot_tb__pch.h"

extern "C" int python_pixel(int px, int py, int width, int height, int M, int N, int i_limit, const svOpenArrayHandle x, const svOpenArrayHandle y);

void Vmandelbrot_tb___024root____Vdpiimwrap_mandelbrot_tb__DOT__python_pixel__Vdpioc2_TOP(::IData/*31:0*/ px, ::IData/*31:0*/ py, ::IData/*31:0*/ width, ::IData/*31:0*/ height, ::IData/*31:0*/ M, ::IData/*31:0*/ N, ::IData/*31:0*/ i_limit, ::VlUnpacked<::QData/*63:0*/, 65> &x, ::VlUnpacked<::QData/*63:0*/, 65> &y, ::IData/*31:0*/ &python_pixel__Vfuncrtn) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root____Vdpiimwrap_mandelbrot_tb__DOT__python_pixel__Vdpioc2_TOP\n"); );
    // Body
    for (int __Vi0 = 0; __Vi0 < 65; ++__Vi0) {
        x[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 65; ++__Vi0) {
        y[__Vi0] = 0;
    }
    int px__Vcvt;
    px__Vcvt = px;
    int py__Vcvt;
    py__Vcvt = py;
    int width__Vcvt;
    width__Vcvt = width;
    int height__Vcvt;
    height__Vcvt = height;
    int M__Vcvt;
    M__Vcvt = M;
    int N__Vcvt;
    N__Vcvt = N;
    int i_limit__Vcvt;
    i_limit__Vcvt = i_limit;
    static const int x__Vopenprops__ulims[2] = {0, 64};
    static const int x__Vopenprops__plims[2] = {63, 0};
    static const VerilatedVarProps x__Vopenprops(VLVT_UINT64, VLVD_OUT|VLVF_DPI_CLAY|VLVF_SIGNED, VerilatedVarProps::Unpacked{}, 1, x__Vopenprops__ulims, VerilatedVarProps::Packed{}, 1, x__Vopenprops__plims);
    VerilatedDpiOpenVar x__Vopenarray (&x__Vopenprops, &x);
    static const int y__Vopenprops__ulims[2] = {0, 64};
    static const int y__Vopenprops__plims[2] = {63, 0};
    static const VerilatedVarProps y__Vopenprops(VLVT_UINT64, VLVD_OUT|VLVF_DPI_CLAY|VLVF_SIGNED, VerilatedVarProps::Unpacked{}, 1, y__Vopenprops__ulims, VerilatedVarProps::Packed{}, 1, y__Vopenprops__plims);
    VerilatedDpiOpenVar y__Vopenarray (&y__Vopenprops, &y);
    int python_pixel__Vfuncrtn__Vcvt;
    python_pixel__Vfuncrtn__Vcvt = python_pixel(px__Vcvt, py__Vcvt, width__Vcvt, height__Vcvt, M__Vcvt, N__Vcvt, i_limit__Vcvt, &x__Vopenarray, &y__Vopenarray);
    python_pixel__Vfuncrtn = (python_pixel__Vfuncrtn__Vcvt);
}

VlCoroutine Vmandelbrot_tb___024root___eval_initial__TOP__Vtiming__0(Vmandelbrot_tb___024root* vlSelf);

void Vmandelbrot_tb___024root___eval_initial(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_initial\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_initial__TOP
        ::IData/*31:0*/ __Vinline_0__eval_initial__TOP_mandelbrot_tb__DOT__count;
        __Vinline_0__eval_initial__TOP_mandelbrot_tb__DOT__count = 0;
        ::IData/*31:0*/ __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__Vfuncout_0;
        __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__Vfuncout_0 = 0;
        ::VlUnpacked<::QData/*63:0*/, 65> __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__x_1;
        for (int __Vi0 = 0; __Vi0 < 65; ++__Vi0) {
            __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__x_1[__Vi0] = 0;
        }
        ::VlUnpacked<::QData/*63:0*/, 65> __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__y_2;
        for (int __Vi0 = 0; __Vi0 < 65; ++__Vi0) {
            __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__y_2[__Vi0] = 0;
        }
        Vmandelbrot_tb___024root____Vdpiimwrap_mandelbrot_tb__DOT__python_pixel__Vdpioc2_TOP(0x00000064U, 0x0000004bU, 0x00000200U, 0x00000180U, 4U, 0x0000001eU, 0x00000040U, __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__x_1, __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__y_2, __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__Vfuncout_0);
        __Vinline_0__eval_initial__TOP_mandelbrot_tb__DOT__count 
            = __Vinline_0__eval_initial__TOP___Vfunc_mandelbrot_tb__DOT__python_pixel__Vdpioc2__Vfuncout_0;
        VL_WRITEF_NX("C returned: %0d\n",1, '~',32,__Vinline_0__eval_initial__TOP_mandelbrot_tb__DOT__count);
        VL_FINISH_MT("tb/mandelbrot_tb.sv", 113, "");
    }
    Vmandelbrot_tb___024root___eval_initial__TOP__Vtiming__0(vlSelf);
}

void Vmandelbrot_tb___024root___eval_sample(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_sample\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vmandelbrot_tb___024root___dump_triggers__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG

bool Vmandelbrot_tb___024root___eval_ico(Vmandelbrot_tb___024root* vlSelf, ::CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_ico\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VicoTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[0U]) 
                                     | (::IData)((::IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vmandelbrot_tb___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    return (0U);
}

void Vmandelbrot_tb___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in);
#ifdef VL_DEBUG
VL_ATTR_COLD void Vmandelbrot_tb___024root___dump_triggers__act(const ::VlUnpacked<::QData/*63:0*/, 1> &triggers, const ::std::string &tag);
#endif  // VL_DEBUG
bool Vmandelbrot_tb___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in);

bool Vmandelbrot_tb___024root___eval_act(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_act\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (::QData)((::IData)(vlSelfRef.__Vnontrivs.__VdlySched.awaitingCurrentTime()));
    }
    Vmandelbrot_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vmandelbrot_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vmandelbrot_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vmandelbrot_tb___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        {
            // Inlined CFunc: _timing_resume
            if ((((1ULL & vlSelfRef.__VactTriggered[0U])) != 0ULL)) {
                vlSelfRef.__Vnontrivs.__VdlySched.resume();
            }
        }
    }
    return (__VactExecute);
}

bool Vmandelbrot_tb___024root___eval_inact(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_inact\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__Vnontrivs.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("tb/mandelbrot_tb.sv", 1, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vmandelbrot_tb___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out);

bool Vmandelbrot_tb___024root___eval_nba(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_nba\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    ::CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vmandelbrot_tb___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        Vmandelbrot_tb___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vmandelbrot_tb___024root___eval_obs(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_obs\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vmandelbrot_tb___024root___eval_react(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_react\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vmandelbrot_tb___024root___eval_postponed(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_postponed\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VlCoroutine Vmandelbrot_tb___024root___eval_initial__TOP__Vtiming__0(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__Vnontrivs.__VdlySched.delay(5ULL, 
                                                         nullptr, 
                                                         "tb/mandelbrot_tb.sv", 
                                                         30);
        vlSelfRef.mandelbrot_tb__DOT__clk = (1U & (~ (::IData)(vlSelfRef.mandelbrot_tb__DOT__clk)));
    }
    co_return;
}

bool Vmandelbrot_tb___024root___trigger_anySet__ico(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___trigger_anySet__ico\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

bool Vmandelbrot_tb___024root___trigger_anySet__act(const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___trigger_anySet__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((::IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

void Vmandelbrot_tb___024root___trigger_orInto__act_vec_vec(::VlUnpacked<::QData/*63:0*/, 1> &out, const ::VlUnpacked<::QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((::IData)(1U) + n);
    } while ((0U >= n));
}

void Vmandelbrot_tb___024root___trigger_clear__act(::VlUnpacked<::QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___trigger_clear__act\n"); );
    // Locals
    ::IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((::IData)(1U) + n);
    } while ((1U > n));
}

#ifdef VL_DEBUG
void Vmandelbrot_tb___024root___eval_debug_assertions(Vmandelbrot_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vmandelbrot_tb___024root___eval_debug_assertions\n"); );
    Vmandelbrot_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
