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
    vlSelf->top__DOT__mem_we_r = 0U;
    if ((1U & (~ (IData)((0x13U == (0x707fU & vlSelf->inst)))))) {
        if ((1U & (~ ((IData)((0x33U == (0x707fU & vlSelf->inst))) 
                      & (0U == (vlSelf->inst >> 0x19U)))))) {
            if ((0x37U != (0x7fU & vlSelf->inst))) {
                if ((1U & (~ (IData)((0x67U == (0x707fU 
                                                & vlSelf->inst)))))) {
                    if ((1U & (~ (IData)((0x2003U == 
                                          (0x707fU 
                                           & vlSelf->inst)))))) {
                        if ((1U & (~ (IData)((0x4003U 
                                              == (0x707fU 
                                                  & vlSelf->inst)))))) {
                            if ((IData)((0x2023U == 
                                         (0x707fU & vlSelf->inst)))) {
                                vlSelf->top__DOT__mem_we_r = 1U;
                            } else if ((IData)((0x23U 
                                                == 
                                                (0x707fU 
                                                 & vlSelf->inst)))) {
                                vlSelf->top__DOT__mem_we_r = 1U;
                            }
                        }
                    }
                }
            }
        }
    }
    vlSelf->top__DOT__mem_re_r = 0U;
    if ((1U & (~ (IData)((0x13U == (0x707fU & vlSelf->inst)))))) {
        if ((1U & (~ ((IData)((0x33U == (0x707fU & vlSelf->inst))) 
                      & (0U == (vlSelf->inst >> 0x19U)))))) {
            if ((0x37U != (0x7fU & vlSelf->inst))) {
                if ((1U & (~ (IData)((0x67U == (0x707fU 
                                                & vlSelf->inst)))))) {
                    if ((IData)((0x2003U == (0x707fU 
                                             & vlSelf->inst)))) {
                        vlSelf->top__DOT__mem_re_r = 1U;
                    } else if ((IData)((0x4003U == 
                                        (0x707fU & vlSelf->inst)))) {
                        vlSelf->top__DOT__mem_re_r = 1U;
                    }
                }
            }
        }
    }
    vlSelf->top__DOT__imm_i = (((- (IData)((vlSelf->inst 
                                            >> 0x1fU))) 
                                << 0xcU) | (vlSelf->inst 
                                            >> 0x14U));
    vlSelf->top__DOT__wen = 0U;
    if ((IData)((0x13U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    } else if (((IData)((0x33U == (0x707fU & vlSelf->inst))) 
                & (0U == (vlSelf->inst >> 0x19U)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    } else if ((0x37U == (0x7fU & vlSelf->inst))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    } else if ((IData)((0x67U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    } else if ((IData)((0x2003U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    } else if ((IData)((0x4003U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wen = (0U != (0x1fU & (vlSelf->inst 
                                                 >> 7U)));
    }
    vlSelf->pc = vlSelf->top__DOT__pc_r;
    vlSelf->trap_valid = vlSelf->top__DOT__trap_v_r;
    vlSelf->trap_code = vlSelf->top__DOT__trap_c_r;
    vlSelf->top__DOT__rs2_val = ((0U == (0x1fU & (vlSelf->inst 
                                                  >> 0x14U)))
                                  ? 0U : vlSelf->top__DOT__rf
                                 [(0x1fU & (vlSelf->inst 
                                            >> 0x14U))]);
    vlSelf->top__DOT__rs1_val = ((0U == (0x1fU & (vlSelf->inst 
                                                  >> 0xfU)))
                                  ? 0U : vlSelf->top__DOT__rf
                                 [(0x1fU & (vlSelf->inst 
                                            >> 0xfU))]);
    vlSelf->mem_we = vlSelf->top__DOT__mem_we_r;
    vlSelf->mem_re = vlSelf->top__DOT__mem_re_r;
    vlSelf->top__DOT__dnpc = ((IData)(4U) + vlSelf->top__DOT__pc_r);
    if ((1U & (~ (IData)((0x13U == (0x707fU & vlSelf->inst)))))) {
        if ((1U & (~ ((IData)((0x33U == (0x707fU & vlSelf->inst))) 
                      & (0U == (vlSelf->inst >> 0x19U)))))) {
            if ((0x37U != (0x7fU & vlSelf->inst))) {
                if ((IData)((0x67U == (0x707fU & vlSelf->inst)))) {
                    vlSelf->top__DOT__dnpc = (0xfffffffeU 
                                              & (vlSelf->top__DOT__rs1_val 
                                                 + vlSelf->top__DOT__imm_i));
                }
            }
        }
    }
    vlSelf->top__DOT__eff_i = (vlSelf->top__DOT__rs1_val 
                               + vlSelf->top__DOT__imm_i);
    vlSelf->top__DOT__eff_s = (vlSelf->top__DOT__rs1_val 
                               + (((- (IData)((vlSelf->inst 
                                               >> 0x1fU))) 
                                   << 0xcU) | ((0xfe0U 
                                                & (vlSelf->inst 
                                                   >> 0x14U)) 
                                               | (0x1fU 
                                                  & (vlSelf->inst 
                                                     >> 7U)))));
    vlSelf->top__DOT__wdata = 0U;
    if ((IData)((0x13U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wdata = (vlSelf->top__DOT__rs1_val 
                                   + vlSelf->top__DOT__imm_i);
    } else if (((IData)((0x33U == (0x707fU & vlSelf->inst))) 
                & (0U == (vlSelf->inst >> 0x19U)))) {
        vlSelf->top__DOT__wdata = (vlSelf->top__DOT__rs1_val 
                                   + vlSelf->top__DOT__rs2_val);
    } else if ((0x37U == (0x7fU & vlSelf->inst))) {
        vlSelf->top__DOT__wdata = (0xfffff000U & vlSelf->inst);
    } else if ((IData)((0x67U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wdata = ((IData)(4U) + vlSelf->top__DOT__pc_r);
    } else if ((IData)((0x2003U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wdata = ((0x1fU >= (0x18U 
                                              & (vlSelf->top__DOT__eff_i 
                                                 << 3U)))
                                    ? (vlSelf->mem_rdata 
                                       >> (0x18U & 
                                           (vlSelf->top__DOT__eff_i 
                                            << 3U)))
                                    : 0U);
    } else if ((IData)((0x4003U == (0x707fU & vlSelf->inst)))) {
        vlSelf->top__DOT__wdata = ((0x1fU >= (0x18U 
                                              & (vlSelf->top__DOT__eff_i 
                                                 << 3U)))
                                    ? (0xffU & (vlSelf->mem_rdata 
                                                >> 
                                                (0x18U 
                                                 & (vlSelf->top__DOT__eff_i 
                                                    << 3U))))
                                    : 0U);
    }
    vlSelf->top__DOT__mem_wmask_r = 0U;
    if ((1U & (~ (IData)((0x13U == (0x707fU & vlSelf->inst)))))) {
        if ((1U & (~ ((IData)((0x33U == (0x707fU & vlSelf->inst))) 
                      & (0U == (vlSelf->inst >> 0x19U)))))) {
            if ((0x37U != (0x7fU & vlSelf->inst))) {
                if ((1U & (~ (IData)((0x67U == (0x707fU 
                                                & vlSelf->inst)))))) {
                    if ((1U & (~ (IData)((0x2003U == 
                                          (0x707fU 
                                           & vlSelf->inst)))))) {
                        if ((1U & (~ (IData)((0x4003U 
                                              == (0x707fU 
                                                  & vlSelf->inst)))))) {
                            if ((IData)((0x2023U == 
                                         (0x707fU & vlSelf->inst)))) {
                                vlSelf->top__DOT__mem_wmask_r = 0xfU;
                            } else if ((IData)((0x23U 
                                                == 
                                                (0x707fU 
                                                 & vlSelf->inst)))) {
                                vlSelf->top__DOT__mem_wmask_r 
                                    = (0xfU & ((IData)(1U) 
                                               << (3U 
                                                   & vlSelf->top__DOT__eff_s)));
                            }
                        }
                    }
                }
            }
        }
    }
    vlSelf->top__DOT__mem_addr_r = 0U;
    if ((1U & (~ (IData)((0x13U == (0x707fU & vlSelf->inst)))))) {
        if ((1U & (~ ((IData)((0x33U == (0x707fU & vlSelf->inst))) 
                      & (0U == (vlSelf->inst >> 0x19U)))))) {
            if ((0x37U != (0x7fU & vlSelf->inst))) {
                if ((1U & (~ (IData)((0x67U == (0x707fU 
                                                & vlSelf->inst)))))) {
                    if ((IData)((0x2003U == (0x707fU 
                                             & vlSelf->inst)))) {
                        vlSelf->top__DOT__mem_addr_r 
                            = (0xfffffffcU & vlSelf->top__DOT__eff_i);
                    } else if ((IData)((0x4003U == 
                                        (0x707fU & vlSelf->inst)))) {
                        vlSelf->top__DOT__mem_addr_r 
                            = (0xfffffffcU & vlSelf->top__DOT__eff_i);
                    } else if ((IData)((0x2023U == 
                                        (0x707fU & vlSelf->inst)))) {
                        vlSelf->top__DOT__mem_addr_r 
                            = (0xfffffffcU & vlSelf->top__DOT__eff_s);
                    } else if ((IData)((0x23U == (0x707fU 
                                                  & vlSelf->inst)))) {
                        vlSelf->top__DOT__mem_addr_r 
                            = (0xfffffffcU & vlSelf->top__DOT__eff_s);
                    }
                }
            }
        }
    }
    vlSelf->top__DOT__mem_wdata_r = 0U;
    if ((1U & (~ (IData)((0x13U == (0x707fU & vlSelf->inst)))))) {
        if ((1U & (~ ((IData)((0x33U == (0x707fU & vlSelf->inst))) 
                      & (0U == (vlSelf->inst >> 0x19U)))))) {
            if ((0x37U != (0x7fU & vlSelf->inst))) {
                if ((1U & (~ (IData)((0x67U == (0x707fU 
                                                & vlSelf->inst)))))) {
                    if ((1U & (~ (IData)((0x2003U == 
                                          (0x707fU 
                                           & vlSelf->inst)))))) {
                        if ((1U & (~ (IData)((0x4003U 
                                              == (0x707fU 
                                                  & vlSelf->inst)))))) {
                            if ((IData)((0x2023U == 
                                         (0x707fU & vlSelf->inst)))) {
                                vlSelf->top__DOT__mem_wdata_r 
                                    = ((0x1fU >= (0x18U 
                                                  & (vlSelf->top__DOT__eff_s 
                                                     << 3U)))
                                        ? (vlSelf->top__DOT__rs2_val 
                                           << (0x18U 
                                               & (vlSelf->top__DOT__eff_s 
                                                  << 3U)))
                                        : 0U);
                            } else if ((IData)((0x23U 
                                                == 
                                                (0x707fU 
                                                 & vlSelf->inst)))) {
                                vlSelf->top__DOT__mem_wdata_r 
                                    = ((0x1fU >= (0x18U 
                                                  & (vlSelf->top__DOT__eff_s 
                                                     << 3U)))
                                        ? ((0xffU & vlSelf->top__DOT__rs2_val) 
                                           << (0x18U 
                                               & (vlSelf->top__DOT__eff_s 
                                                  << 3U)))
                                        : 0U);
                            }
                        }
                    }
                }
            }
        }
    }
    vlSelf->mem_wmask = vlSelf->top__DOT__mem_wmask_r;
    vlSelf->mem_addr = vlSelf->top__DOT__mem_addr_r;
    vlSelf->mem_wdata = vlSelf->top__DOT__mem_wdata_r;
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
    vlSelf->inst = VL_RAND_RESET_I(32);
    vlSelf->pc = VL_RAND_RESET_I(32);
    vlSelf->mem_addr = VL_RAND_RESET_I(32);
    vlSelf->mem_wdata = VL_RAND_RESET_I(32);
    vlSelf->mem_wmask = VL_RAND_RESET_I(4);
    vlSelf->mem_we = VL_RAND_RESET_I(1);
    vlSelf->mem_re = VL_RAND_RESET_I(1);
    vlSelf->mem_rdata = VL_RAND_RESET_I(32);
    vlSelf->trap_valid = VL_RAND_RESET_I(1);
    vlSelf->trap_code = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__pc_r = VL_RAND_RESET_I(32);
    for (int __Vi0=0; __Vi0<32; ++__Vi0) {
        vlSelf->top__DOT__rf[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->top__DOT__imm_i = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__rs1_val = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__rs2_val = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__mem_addr_r = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__mem_wdata_r = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__mem_wmask_r = VL_RAND_RESET_I(4);
    vlSelf->top__DOT__mem_we_r = VL_RAND_RESET_I(1);
    vlSelf->top__DOT__mem_re_r = VL_RAND_RESET_I(1);
    vlSelf->top__DOT__trap_v_r = VL_RAND_RESET_I(1);
    vlSelf->top__DOT__trap_c_r = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__dnpc = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__wen = VL_RAND_RESET_I(1);
    vlSelf->top__DOT__wdata = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__eff_i = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__eff_s = VL_RAND_RESET_I(32);
    vlSelf->top__DOT__i = VL_RAND_RESET_I(32);
    for (int __Vi0=0; __Vi0<3; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = VL_RAND_RESET_I(1);
    }
}
