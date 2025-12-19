// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_vcd_c.h"
#include "Vtop__Syms.h"


void Vtop___024root__traceInitSub0(Vtop___024root* vlSelf, VerilatedVcd* tracep) VL_ATTR_COLD;

void Vtop___024root__traceInitTop(Vtop___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    {
        Vtop___024root__traceInitSub0(vlSelf, tracep);
    }
}

void Vtop___024root__traceInitSub0(Vtop___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    const int c = vlSymsp->__Vm_baseCode;
    if (false && tracep && c) {}  // Prevent unused
    // Body
    {
        tracep->declBit(c+54,"clk", false,-1);
        tracep->declBit(c+55,"rst", false,-1);
        tracep->declBus(c+56,"inst", false,-1, 31,0);
        tracep->declBus(c+57,"pc", false,-1, 31,0);
        tracep->declBus(c+58,"mem_addr", false,-1, 31,0);
        tracep->declBus(c+59,"mem_wdata", false,-1, 31,0);
        tracep->declBus(c+60,"mem_wmask", false,-1, 3,0);
        tracep->declBit(c+61,"mem_we", false,-1);
        tracep->declBit(c+62,"mem_re", false,-1);
        tracep->declBus(c+63,"mem_rdata", false,-1, 31,0);
        tracep->declBit(c+64,"trap_valid", false,-1);
        tracep->declBus(c+65,"trap_code", false,-1, 31,0);
        tracep->declBit(c+54,"top clk", false,-1);
        tracep->declBit(c+55,"top rst", false,-1);
        tracep->declBus(c+56,"top inst", false,-1, 31,0);
        tracep->declBus(c+57,"top pc", false,-1, 31,0);
        tracep->declBus(c+58,"top mem_addr", false,-1, 31,0);
        tracep->declBus(c+59,"top mem_wdata", false,-1, 31,0);
        tracep->declBus(c+60,"top mem_wmask", false,-1, 3,0);
        tracep->declBit(c+61,"top mem_we", false,-1);
        tracep->declBit(c+62,"top mem_re", false,-1);
        tracep->declBus(c+63,"top mem_rdata", false,-1, 31,0);
        tracep->declBit(c+64,"top trap_valid", false,-1);
        tracep->declBus(c+65,"top trap_code", false,-1, 31,0);
        tracep->declBus(c+18,"top pc_r", false,-1, 31,0);
        {int i; for (i=0; i<32; i++) {
                tracep->declBus(c+19+i*1,"top rf", true,(i+0), 31,0);}}
        tracep->declBus(c+66,"top opcode", false,-1, 6,0);
        tracep->declBus(c+67,"top funct3", false,-1, 2,0);
        tracep->declBus(c+68,"top funct7", false,-1, 6,0);
        tracep->declBus(c+69,"top rd", false,-1, 4,0);
        tracep->declBus(c+70,"top rs1", false,-1, 4,0);
        tracep->declBus(c+71,"top rs2", false,-1, 4,0);
        tracep->declBus(c+1,"top imm_i", false,-1, 31,0);
        tracep->declBus(c+72,"top imm_u", false,-1, 31,0);
        tracep->declBus(c+73,"top imm_s", false,-1, 31,0);
        tracep->declBus(c+2,"top rs1_val", false,-1, 31,0);
        tracep->declBus(c+3,"top rs2_val", false,-1, 31,0);
        tracep->declBus(c+4,"top mem_addr_r", false,-1, 31,0);
        tracep->declBus(c+5,"top mem_wdata_r", false,-1, 31,0);
        tracep->declBus(c+6,"top mem_wmask_r", false,-1, 3,0);
        tracep->declBit(c+7,"top mem_we_r", false,-1);
        tracep->declBit(c+8,"top mem_re_r", false,-1);
        tracep->declBit(c+51,"top trap_v_r", false,-1);
        tracep->declBus(c+52,"top trap_c_r", false,-1, 31,0);
        tracep->declBus(c+9,"top dnpc", false,-1, 31,0);
        tracep->declBit(c+10,"top wen", false,-1);
        tracep->declBus(c+69,"top waddr", false,-1, 4,0);
        tracep->declBus(c+11,"top wdata", false,-1, 31,0);
        tracep->declBus(c+12,"top eff_i", false,-1, 31,0);
        tracep->declBus(c+13,"top eff_s", false,-1, 31,0);
        tracep->declBus(c+14,"top aligned_i", false,-1, 31,0);
        tracep->declBus(c+15,"top aligned_s", false,-1, 31,0);
        tracep->declBus(c+16,"top ofs_i", false,-1, 1,0);
        tracep->declBus(c+17,"top ofs_s", false,-1, 1,0);
        tracep->declBit(c+74,"top is_ebreak", false,-1);
        tracep->declBus(c+53,"top i", false,-1, 31,0);
    }
}

void Vtop___024root__traceFullTop0(void* voidSelf, VerilatedVcd* tracep) VL_ATTR_COLD;
void Vtop___024root__traceChgTop0(void* voidSelf, VerilatedVcd* tracep);
void Vtop___024root__traceCleanup(void* voidSelf, VerilatedVcd* /*unused*/);

void Vtop___024root__traceRegister(Vtop___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    {
        tracep->addFullCb(&Vtop___024root__traceFullTop0, vlSelf);
        tracep->addChgCb(&Vtop___024root__traceChgTop0, vlSelf);
        tracep->addCleanupCb(&Vtop___024root__traceCleanup, vlSelf);
    }
}

void Vtop___024root__traceFullSub0(Vtop___024root* vlSelf, VerilatedVcd* tracep) VL_ATTR_COLD;

void Vtop___024root__traceFullTop0(void* voidSelf, VerilatedVcd* tracep) {
    Vtop___024root* const __restrict vlSelf = static_cast<Vtop___024root*>(voidSelf);
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    {
        Vtop___024root__traceFullSub0((&vlSymsp->TOP), tracep);
    }
}

void Vtop___024root__traceFullSub0(Vtop___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vluint32_t* const oldp = tracep->oldp(vlSymsp->__Vm_baseCode);
    if (false && oldp) {}  // Prevent unused
    // Body
    {
        tracep->fullIData(oldp+1,(vlSelf->top__DOT__imm_i),32);
        tracep->fullIData(oldp+2,(vlSelf->top__DOT__rs1_val),32);
        tracep->fullIData(oldp+3,(vlSelf->top__DOT__rs2_val),32);
        tracep->fullIData(oldp+4,(vlSelf->top__DOT__mem_addr_r),32);
        tracep->fullIData(oldp+5,(vlSelf->top__DOT__mem_wdata_r),32);
        tracep->fullCData(oldp+6,(vlSelf->top__DOT__mem_wmask_r),4);
        tracep->fullBit(oldp+7,(vlSelf->top__DOT__mem_we_r));
        tracep->fullBit(oldp+8,(vlSelf->top__DOT__mem_re_r));
        tracep->fullIData(oldp+9,(vlSelf->top__DOT__dnpc),32);
        tracep->fullBit(oldp+10,(vlSelf->top__DOT__wen));
        tracep->fullIData(oldp+11,(vlSelf->top__DOT__wdata),32);
        tracep->fullIData(oldp+12,(vlSelf->top__DOT__eff_i),32);
        tracep->fullIData(oldp+13,(vlSelf->top__DOT__eff_s),32);
        tracep->fullIData(oldp+14,((0xfffffffcU & vlSelf->top__DOT__eff_i)),32);
        tracep->fullIData(oldp+15,((0xfffffffcU & vlSelf->top__DOT__eff_s)),32);
        tracep->fullCData(oldp+16,((3U & vlSelf->top__DOT__eff_i)),2);
        tracep->fullCData(oldp+17,((3U & vlSelf->top__DOT__eff_s)),2);
        tracep->fullIData(oldp+18,(vlSelf->top__DOT__pc_r),32);
        tracep->fullIData(oldp+19,(vlSelf->top__DOT__rf[0]),32);
        tracep->fullIData(oldp+20,(vlSelf->top__DOT__rf[1]),32);
        tracep->fullIData(oldp+21,(vlSelf->top__DOT__rf[2]),32);
        tracep->fullIData(oldp+22,(vlSelf->top__DOT__rf[3]),32);
        tracep->fullIData(oldp+23,(vlSelf->top__DOT__rf[4]),32);
        tracep->fullIData(oldp+24,(vlSelf->top__DOT__rf[5]),32);
        tracep->fullIData(oldp+25,(vlSelf->top__DOT__rf[6]),32);
        tracep->fullIData(oldp+26,(vlSelf->top__DOT__rf[7]),32);
        tracep->fullIData(oldp+27,(vlSelf->top__DOT__rf[8]),32);
        tracep->fullIData(oldp+28,(vlSelf->top__DOT__rf[9]),32);
        tracep->fullIData(oldp+29,(vlSelf->top__DOT__rf[10]),32);
        tracep->fullIData(oldp+30,(vlSelf->top__DOT__rf[11]),32);
        tracep->fullIData(oldp+31,(vlSelf->top__DOT__rf[12]),32);
        tracep->fullIData(oldp+32,(vlSelf->top__DOT__rf[13]),32);
        tracep->fullIData(oldp+33,(vlSelf->top__DOT__rf[14]),32);
        tracep->fullIData(oldp+34,(vlSelf->top__DOT__rf[15]),32);
        tracep->fullIData(oldp+35,(vlSelf->top__DOT__rf[16]),32);
        tracep->fullIData(oldp+36,(vlSelf->top__DOT__rf[17]),32);
        tracep->fullIData(oldp+37,(vlSelf->top__DOT__rf[18]),32);
        tracep->fullIData(oldp+38,(vlSelf->top__DOT__rf[19]),32);
        tracep->fullIData(oldp+39,(vlSelf->top__DOT__rf[20]),32);
        tracep->fullIData(oldp+40,(vlSelf->top__DOT__rf[21]),32);
        tracep->fullIData(oldp+41,(vlSelf->top__DOT__rf[22]),32);
        tracep->fullIData(oldp+42,(vlSelf->top__DOT__rf[23]),32);
        tracep->fullIData(oldp+43,(vlSelf->top__DOT__rf[24]),32);
        tracep->fullIData(oldp+44,(vlSelf->top__DOT__rf[25]),32);
        tracep->fullIData(oldp+45,(vlSelf->top__DOT__rf[26]),32);
        tracep->fullIData(oldp+46,(vlSelf->top__DOT__rf[27]),32);
        tracep->fullIData(oldp+47,(vlSelf->top__DOT__rf[28]),32);
        tracep->fullIData(oldp+48,(vlSelf->top__DOT__rf[29]),32);
        tracep->fullIData(oldp+49,(vlSelf->top__DOT__rf[30]),32);
        tracep->fullIData(oldp+50,(vlSelf->top__DOT__rf[31]),32);
        tracep->fullBit(oldp+51,(vlSelf->top__DOT__trap_v_r));
        tracep->fullIData(oldp+52,(vlSelf->top__DOT__trap_c_r),32);
        tracep->fullIData(oldp+53,(vlSelf->top__DOT__i),32);
        tracep->fullBit(oldp+54,(vlSelf->clk));
        tracep->fullBit(oldp+55,(vlSelf->rst));
        tracep->fullIData(oldp+56,(vlSelf->inst),32);
        tracep->fullIData(oldp+57,(vlSelf->pc),32);
        tracep->fullIData(oldp+58,(vlSelf->mem_addr),32);
        tracep->fullIData(oldp+59,(vlSelf->mem_wdata),32);
        tracep->fullCData(oldp+60,(vlSelf->mem_wmask),4);
        tracep->fullBit(oldp+61,(vlSelf->mem_we));
        tracep->fullBit(oldp+62,(vlSelf->mem_re));
        tracep->fullIData(oldp+63,(vlSelf->mem_rdata),32);
        tracep->fullBit(oldp+64,(vlSelf->trap_valid));
        tracep->fullIData(oldp+65,(vlSelf->trap_code),32);
        tracep->fullCData(oldp+66,((0x7fU & vlSelf->inst)),7);
        tracep->fullCData(oldp+67,((7U & (vlSelf->inst 
                                          >> 0xcU))),3);
        tracep->fullCData(oldp+68,((vlSelf->inst >> 0x19U)),7);
        tracep->fullCData(oldp+69,((0x1fU & (vlSelf->inst 
                                             >> 7U))),5);
        tracep->fullCData(oldp+70,((0x1fU & (vlSelf->inst 
                                             >> 0xfU))),5);
        tracep->fullCData(oldp+71,((0x1fU & (vlSelf->inst 
                                             >> 0x14U))),5);
        tracep->fullIData(oldp+72,((0xfffff000U & vlSelf->inst)),32);
        tracep->fullIData(oldp+73,((((- (IData)((vlSelf->inst 
                                                 >> 0x1fU))) 
                                     << 0xcU) | ((0xfe0U 
                                                  & (vlSelf->inst 
                                                     >> 0x14U)) 
                                                 | (0x1fU 
                                                    & (vlSelf->inst 
                                                       >> 7U))))),32);
        tracep->fullBit(oldp+74,((0x100073U == vlSelf->inst)));
    }
}
