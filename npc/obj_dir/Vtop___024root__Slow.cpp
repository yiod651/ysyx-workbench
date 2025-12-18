// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "Vtop___024root.h"
#include "Vtop__Syms.h"

//==========


void Vtop___024root___ctor_var_reset(Vtop___024root* vlSelf);

Vtop___024root::Vtop___024root(const char* _vcname__)
    : VerilatedModule(_vcname__)
 {
    // Reset structure values
    Vtop___024root___ctor_var_reset(this);
}

void Vtop___024root::__Vconfigure(Vtop__Syms* _vlSymsp, bool first) {
    if (false && first) {}  // Prevent unused
    this->vlSymsp = _vlSymsp;
}

Vtop___024root::~Vtop___024root() {
}

void Vtop___024root___settle__TOP__2(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___settle__TOP__2\n"); );
    // Body
    vlSelf->top__DOT__imm_i = (((- (IData)((vlSelf->inst 
                                            >> 0x1fU))) 
                                << 0xcU) | (vlSelf->inst 
                                            >> 0x14U));
    vlSelf->top__DOT__wen = 0U;
    if ((IData)((0x13U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    } else if ((IData)((0x67U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    }
    vlSelf->pc = vlSelf->top__DOT__pc_r;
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

void Vtop___024root___eval_initial(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vclklast__TOP__clk = vlSelf->clk;
}

void Vtop___024root___eval_settle(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_settle\n"); );
    // Body
    Vtop___024root___settle__TOP__2(vlSelf);
    vlSelf->__Vm_traceActivity[2U] = 1U;
    vlSelf->__Vm_traceActivity[1U] = 1U;
    vlSelf->__Vm_traceActivity[0U] = 1U;
}

void Vtop___024root___final(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___final\n"); );
}

void Vtop___024root___ctor_var_reset(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->rst = VL_RAND_RESET_I(1);
    vlSelf->pc = VL_RAND_RESET_I(32);
    vlSelf->inst = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__pc_r = VL_RAND_RESET_I(32);
    for (int __Vi0=0; __Vi0<32; ++__Vi0) {
        vlSelf->top__DOT__rf[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->top__DOT__imm_i = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__rs1_val = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__dnpc = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__wen = VL_RAND_RESET_I(1);
    vlSelf->top__DOT__wdata = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__i = VL_RAND_RESET_I(32);
    for (int __Vi0=0; __Vi0<3; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = VL_RAND_RESET_I(1);
    }
}
