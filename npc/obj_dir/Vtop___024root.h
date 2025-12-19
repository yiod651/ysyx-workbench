// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtop.h for the primary calling header

#ifndef VERILATED_VTOP___024ROOT_H_
#define VERILATED_VTOP___024ROOT_H_  // guard

#include "verilated_heavy.h"

//==========

class Vtop__Syms;
class Vtop_VerilatedVcd;


//----------

VL_MODULE(Vtop___024root) {
  public:

    // PORTS
    VL_IN8(clk,0,0);
    VL_IN8(rst,0,0);
    VL_OUT8(mem_wmask,3,0);
    VL_OUT8(mem_we,0,0);
    VL_OUT8(mem_re,0,0);
    VL_OUT8(trap_valid,0,0);
    VL_IN(inst,31,0);
    VL_OUT(pc,31,0);
    VL_OUT(mem_addr,31,0);
    VL_OUT(mem_wdata,31,0);
    VL_IN(mem_rdata,31,0);
    VL_OUT(trap_code,31,0);

    // LOCAL SIGNALS
    CData/*3:0*/ top__DOT__mem_wmask_r;
    CData/*0:0*/ top__DOT__mem_we_r;
    CData/*0:0*/ top__DOT__mem_re_r;
    CData/*0:0*/ top__DOT__trap_v_r;
    CData/*0:0*/ top__DOT__wen;
    IData/*31:0*/ top__DOT__pc_r;
    IData/*31:0*/ top__DOT__imm_i;
    IData/*31:0*/ top__DOT__rs1_val;
    IData/*31:0*/ top__DOT__rs2_val;
    IData/*31:0*/ top__DOT__mem_addr_r;
    IData/*31:0*/ top__DOT__mem_wdata_r;
    IData/*31:0*/ top__DOT__trap_c_r;
    IData/*31:0*/ top__DOT__dnpc;
    IData/*31:0*/ top__DOT__wdata;
    IData/*31:0*/ top__DOT__eff_i;
    IData/*31:0*/ top__DOT__eff_s;
    IData/*31:0*/ top__DOT__i;
    VlUnpacked<IData/*31:0*/, 32> top__DOT__rf;

    // LOCAL VARIABLES
    CData/*0:0*/ __Vclklast__TOP__clk;
    VlUnpacked<CData/*0:0*/, 3> __Vm_traceActivity;

    // INTERNAL VARIABLES
    Vtop__Syms* vlSymsp;  // Symbol table

    // CONSTRUCTORS
  private:
    VL_UNCOPYABLE(Vtop___024root);  ///< Copying not allowed
  public:
    Vtop___024root(const char* name);
    ~Vtop___024root();

    // INTERNAL METHODS
    void __Vconfigure(Vtop__Syms* symsp, bool first);
} VL_ATTR_ALIGNED(VL_CACHE_LINE_BYTES);

//----------


#endif  // guard
