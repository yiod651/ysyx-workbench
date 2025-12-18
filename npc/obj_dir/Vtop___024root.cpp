// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop___024root.h"
#include "Vtop__Syms.h"

//==========

VL_INLINE_OPT void Vtop___024root___combo__TOP__1(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___combo__TOP__1\n"); );
    // Body
    vlSelf->top__DOT__imm_i = (((- (IData)((vlSelf->inst 
                                            >> 0x1fU))) 
                                << 0xcU) | (vlSelf->inst 
                                            >> 0x14U));
}

VL_INLINE_OPT void Vtop___024root___sequent__TOP__3(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___sequent__TOP__3\n"); );
    // Variables
    CData/*0:0*/ __Vdlyvset__top__DOT__rf__v0;
    CData/*4:0*/ __Vdlyvdim0__top__DOT__rf__v32;
    CData/*0:0*/ __Vdlyvset__top__DOT__rf__v32;
    CData/*0:0*/ __Vdlyvset__top__DOT__rf__v33;
    IData/*31:0*/ __Vdlyvval__top__DOT__rf__v32;
    // Body
    if (vlSelf->rst) {
        vlSelf->top__DOT__i = 0x20U;
    }
    __Vdlyvset__top__DOT__rf__v0 = 0U;
    __Vdlyvset__top__DOT__rf__v32 = 0U;
    __Vdlyvset__top__DOT__rf__v33 = 0U;
    vlSelf->top__DOT__pc_r = ((IData)(vlSelf->rst) ? 0U
                               : vlSelf->top__DOT__dnpc);
    if (vlSelf->rst) {
        __Vdlyvset__top__DOT__rf__v0 = 1U;
    } else {
        if (vlSelf->top__DOT__wen) {
            __Vdlyvval__top__DOT__rf__v32 = vlSelf->top__DOT__wdata;
            __Vdlyvset__top__DOT__rf__v32 = 1U;
            __Vdlyvdim0__top__DOT__rf__v32 = (0x1fU 
                                              & (vlSelf->inst 
                                                 >> 7U));
        }
        __Vdlyvset__top__DOT__rf__v33 = 1U;
    }
    if (__Vdlyvset__top__DOT__rf__v0) {
        vlSelf->top__DOT__rf[0U] = 0U;
        vlSelf->top__DOT__rf[1U] = 0U;
        vlSelf->top__DOT__rf[2U] = 0U;
        vlSelf->top__DOT__rf[3U] = 0U;
        vlSelf->top__DOT__rf[4U] = 0U;
        vlSelf->top__DOT__rf[5U] = 0U;
        vlSelf->top__DOT__rf[6U] = 0U;
        vlSelf->top__DOT__rf[7U] = 0U;
        vlSelf->top__DOT__rf[8U] = 0U;
        vlSelf->top__DOT__rf[9U] = 0U;
        vlSelf->top__DOT__rf[0xaU] = 0U;
        vlSelf->top__DOT__rf[0xbU] = 0U;
        vlSelf->top__DOT__rf[0xcU] = 0U;
        vlSelf->top__DOT__rf[0xdU] = 0U;
        vlSelf->top__DOT__rf[0xeU] = 0U;
        vlSelf->top__DOT__rf[0xfU] = 0U;
        vlSelf->top__DOT__rf[0x10U] = 0U;
        vlSelf->top__DOT__rf[0x11U] = 0U;
        vlSelf->top__DOT__rf[0x12U] = 0U;
        vlSelf->top__DOT__rf[0x13U] = 0U;
        vlSelf->top__DOT__rf[0x14U] = 0U;
        vlSelf->top__DOT__rf[0x15U] = 0U;
        vlSelf->top__DOT__rf[0x16U] = 0U;
        vlSelf->top__DOT__rf[0x17U] = 0U;
        vlSelf->top__DOT__rf[0x18U] = 0U;
        vlSelf->top__DOT__rf[0x19U] = 0U;
        vlSelf->top__DOT__rf[0x1aU] = 0U;
        vlSelf->top__DOT__rf[0x1bU] = 0U;
        vlSelf->top__DOT__rf[0x1cU] = 0U;
        vlSelf->top__DOT__rf[0x1dU] = 0U;
        vlSelf->top__DOT__rf[0x1eU] = 0U;
        vlSelf->top__DOT__rf[0x1fU] = 0U;
    }
    if (__Vdlyvset__top__DOT__rf__v32) {
        vlSelf->top__DOT__rf[__Vdlyvdim0__top__DOT__rf__v32] 
            = __Vdlyvval__top__DOT__rf__v32;
    }
    if (__Vdlyvset__top__DOT__rf__v33) {
        vlSelf->top__DOT__rf[0U] = 0U;
    }
    vlSelf->pc = vlSelf->top__DOT__pc_r;
}

VL_INLINE_OPT void Vtop___024root___combo__TOP__4(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___combo__TOP__4\n"); );
    // Body
    vlSelf->top__DOT__wen = 0U;
    if ((IData)((0x13U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    } else if ((IData)((0x67U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    }
    vlSelf->top__DOT__rs1_val = ((0U == (0x1fU & (vlSelf->inst 
                                                  >> 0xfU)))
                                  ? 0U : vlSelf->top__DOT__rf
                                 [(0x1fU & (vlSelf->inst 
                                            >> 0xfU))]);
    vlSelf->top__DOT__dnpc = ((IData)(4U) + vlSelf->top__DOT__pc_r);
    if ((1U & (~ (IData)((0x13U == (0x707fU & vlSelf->inst)))))) {
        if ((IData)((0x67U == (0x707fU & vlSelf->inst)))) {
            vlSelf->top__DOT__dnpc = (0xfffffffeU & 
                                      (vlSelf->top__DOT__rs1_val 
                                       + vlSelf->top__DOT__imm_i));
        }
    }
    vlSelf->top__DOT__wdata = 0U;
    if ((IData)((0x13U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wdata = (vlSelf->top__DOT__rs1_val 
                                   + vlSelf->top__DOT__imm_i);
    } else if ((IData)((0x67U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wdata = ((IData)(4U) + vlSelf->top__DOT__pc_r);
    }
}

void Vtop___024root___eval(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval\n"); );
    // Body
    Vtop___024root___combo__TOP__1(vlSelf);
    vlSelf->__Vm_traceActivity[1U] = 1U;
    if (((IData)(vlSelf->clk) & (~ (IData)(vlSelf->__Vclklast__TOP__clk)))) {
        Vtop___024root___sequent__TOP__3(vlSelf);
        vlSelf->__Vm_traceActivity[2U] = 1U;
    }
    Vtop___024root___combo__TOP__4(vlSelf);
    // Final
    vlSelf->__Vclklast__TOP__clk = vlSelf->clk;
}

QData Vtop___024root___change_request_1(Vtop___024root* vlSelf);

VL_INLINE_OPT QData Vtop___024root___change_request(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___change_request\n"); );
    // Body
    return (Vtop___024root___change_request_1(vlSelf));
}

VL_INLINE_OPT QData Vtop___024root___change_request_1(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___change_request_1\n"); );
    // Body
    // Change detection
    QData __req = false;  // Logically a bool
    return __req;
}

#ifdef VL_DEBUG
void Vtop___024root___eval_debug_assertions(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst & 0xfeU))) {
        Verilated::overWidthError("rst");}
}
#endif  // VL_DEBUG
