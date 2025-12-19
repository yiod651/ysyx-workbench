// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_vcd_c.h"
#include "Vtop__Syms.h"


void Vtop___024root__traceChgSub0(Vtop___024root* vlSelf, VerilatedVcd* tracep);

void Vtop___024root__traceChgTop0(void* voidSelf, VerilatedVcd* tracep) {
    Vtop___024root* const __restrict vlSelf = static_cast<Vtop___024root*>(voidSelf);
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    // Body
    {
        Vtop___024root__traceChgSub0((&vlSymsp->TOP), tracep);
    }
}

void Vtop___024root__traceChgSub0(Vtop___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vluint32_t* const oldp = tracep->oldp(vlSymsp->__Vm_baseCode + 1);
    if (false && oldp) {}  // Prevent unused
    // Body
    {
        if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[1U])) {
            tracep->chgIData(oldp+0,(vlSelf->top__DOT__imm_i),32);
            tracep->chgIData(oldp+1,(vlSelf->top__DOT__rs1_val),32);
            tracep->chgIData(oldp+2,(vlSelf->top__DOT__rs2_val),32);
            tracep->chgIData(oldp+3,(vlSelf->top__DOT__mem_addr_r),32);
            tracep->chgIData(oldp+4,(vlSelf->top__DOT__mem_wdata_r),32);
            tracep->chgCData(oldp+5,(vlSelf->top__DOT__mem_wmask_r),4);
            tracep->chgBit(oldp+6,(vlSelf->top__DOT__mem_we_r));
            tracep->chgBit(oldp+7,(vlSelf->top__DOT__mem_re_r));
            tracep->chgIData(oldp+8,(vlSelf->top__DOT__dnpc),32);
            tracep->chgBit(oldp+9,(vlSelf->top__DOT__wen));
            tracep->chgIData(oldp+10,(vlSelf->top__DOT__wdata),32);
            tracep->chgIData(oldp+11,(vlSelf->top__DOT__eff_i),32);
            tracep->chgIData(oldp+12,(vlSelf->top__DOT__eff_s),32);
            tracep->chgIData(oldp+13,((0xfffffffcU 
                                       & vlSelf->top__DOT__eff_i)),32);
            tracep->chgIData(oldp+14,((0xfffffffcU 
                                       & vlSelf->top__DOT__eff_s)),32);
            tracep->chgCData(oldp+15,((3U & vlSelf->top__DOT__eff_i)),2);
            tracep->chgCData(oldp+16,((3U & vlSelf->top__DOT__eff_s)),2);
        }
        if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[2U])) {
            tracep->chgIData(oldp+17,(vlSelf->top__DOT__pc_r),32);
            tracep->chgIData(oldp+18,(vlSelf->top__DOT__rf[0]),32);
            tracep->chgIData(oldp+19,(vlSelf->top__DOT__rf[1]),32);
            tracep->chgIData(oldp+20,(vlSelf->top__DOT__rf[2]),32);
            tracep->chgIData(oldp+21,(vlSelf->top__DOT__rf[3]),32);
            tracep->chgIData(oldp+22,(vlSelf->top__DOT__rf[4]),32);
            tracep->chgIData(oldp+23,(vlSelf->top__DOT__rf[5]),32);
            tracep->chgIData(oldp+24,(vlSelf->top__DOT__rf[6]),32);
            tracep->chgIData(oldp+25,(vlSelf->top__DOT__rf[7]),32);
            tracep->chgIData(oldp+26,(vlSelf->top__DOT__rf[8]),32);
            tracep->chgIData(oldp+27,(vlSelf->top__DOT__rf[9]),32);
            tracep->chgIData(oldp+28,(vlSelf->top__DOT__rf[10]),32);
            tracep->chgIData(oldp+29,(vlSelf->top__DOT__rf[11]),32);
            tracep->chgIData(oldp+30,(vlSelf->top__DOT__rf[12]),32);
            tracep->chgIData(oldp+31,(vlSelf->top__DOT__rf[13]),32);
            tracep->chgIData(oldp+32,(vlSelf->top__DOT__rf[14]),32);
            tracep->chgIData(oldp+33,(vlSelf->top__DOT__rf[15]),32);
            tracep->chgIData(oldp+34,(vlSelf->top__DOT__rf[16]),32);
            tracep->chgIData(oldp+35,(vlSelf->top__DOT__rf[17]),32);
            tracep->chgIData(oldp+36,(vlSelf->top__DOT__rf[18]),32);
            tracep->chgIData(oldp+37,(vlSelf->top__DOT__rf[19]),32);
            tracep->chgIData(oldp+38,(vlSelf->top__DOT__rf[20]),32);
            tracep->chgIData(oldp+39,(vlSelf->top__DOT__rf[21]),32);
            tracep->chgIData(oldp+40,(vlSelf->top__DOT__rf[22]),32);
            tracep->chgIData(oldp+41,(vlSelf->top__DOT__rf[23]),32);
            tracep->chgIData(oldp+42,(vlSelf->top__DOT__rf[24]),32);
            tracep->chgIData(oldp+43,(vlSelf->top__DOT__rf[25]),32);
            tracep->chgIData(oldp+44,(vlSelf->top__DOT__rf[26]),32);
            tracep->chgIData(oldp+45,(vlSelf->top__DOT__rf[27]),32);
            tracep->chgIData(oldp+46,(vlSelf->top__DOT__rf[28]),32);
            tracep->chgIData(oldp+47,(vlSelf->top__DOT__rf[29]),32);
            tracep->chgIData(oldp+48,(vlSelf->top__DOT__rf[30]),32);
            tracep->chgIData(oldp+49,(vlSelf->top__DOT__rf[31]),32);
            tracep->chgBit(oldp+50,(vlSelf->top__DOT__trap_v_r));
            tracep->chgIData(oldp+51,(vlSelf->top__DOT__trap_c_r),32);
            tracep->chgIData(oldp+52,(vlSelf->top__DOT__i),32);
        }
        tracep->chgBit(oldp+53,(vlSelf->clk));
        tracep->chgBit(oldp+54,(vlSelf->rst));
        tracep->chgIData(oldp+55,(vlSelf->inst),32);
        tracep->chgIData(oldp+56,(vlSelf->pc),32);
        tracep->chgIData(oldp+57,(vlSelf->mem_addr),32);
        tracep->chgIData(oldp+58,(vlSelf->mem_wdata),32);
        tracep->chgCData(oldp+59,(vlSelf->mem_wmask),4);
        tracep->chgBit(oldp+60,(vlSelf->mem_we));
        tracep->chgBit(oldp+61,(vlSelf->mem_re));
        tracep->chgIData(oldp+62,(vlSelf->mem_rdata),32);
        tracep->chgBit(oldp+63,(vlSelf->trap_valid));
        tracep->chgIData(oldp+64,(vlSelf->trap_code),32);
        tracep->chgCData(oldp+65,((0x7fU & vlSelf->inst)),7);
        tracep->chgCData(oldp+66,((7U & (vlSelf->inst 
                                         >> 0xcU))),3);
        tracep->chgCData(oldp+67,((vlSelf->inst >> 0x19U)),7);
        tracep->chgCData(oldp+68,((0x1fU & (vlSelf->inst 
                                            >> 7U))),5);
        tracep->chgCData(oldp+69,((0x1fU & (vlSelf->inst 
                                            >> 0xfU))),5);
        tracep->chgCData(oldp+70,((0x1fU & (vlSelf->inst 
                                            >> 0x14U))),5);
        tracep->chgIData(oldp+71,((0xfffff000U & vlSelf->inst)),32);
        tracep->chgIData(oldp+72,((((- (IData)((vlSelf->inst 
                                                >> 0x1fU))) 
                                    << 0xcU) | ((0xfe0U 
                                                 & (vlSelf->inst 
                                                    >> 0x14U)) 
                                                | (0x1fU 
                                                   & (vlSelf->inst 
                                                      >> 7U))))),32);
        tracep->chgBit(oldp+73,((0x100073U == vlSelf->inst)));
    }
}

void Vtop___024root__traceCleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    Vtop___024root* const __restrict vlSelf = static_cast<Vtop___024root*>(voidSelf);
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    {
        vlSymsp->__Vm_activity = false;
        vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
        vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
        vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
    }
}
