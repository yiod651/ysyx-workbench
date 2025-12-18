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
        tracep->declBit(c+40,"clk", false,-1);
        tracep->declBit(c+41,"rst", false,-1);
        tracep->declBus(c+42,"pc", false,-1, 31,0);
        tracep->declBus(c+43,"inst", false,-1, 31,0);
        tracep->declBit(c+40,"top clk", false,-1);
        tracep->declBit(c+41,"top rst", false,-1);
        tracep->declBus(c+42,"top pc", false,-1, 31,0);
        tracep->declBus(c+43,"top inst", false,-1, 31,0);
        tracep->declBus(c+6,"top pc_r", false,-1, 31,0);
        {int i; for (i=0; i<32; i++) {
                tracep->declBus(c+7+i*1,"top rf", true,(i+0), 31,0);}}
        tracep->declBus(c+44,"top opcode", false,-1, 6,0);
        tracep->declBus(c+45,"top funct3", false,-1, 2,0);
        tracep->declBus(c+46,"top rd", false,-1, 4,0);
        tracep->declBus(c+47,"top rs1", false,-1, 4,0);
        tracep->declBus(c+1,"top imm_i", false,-1, 31,0);
        tracep->declBus(c+2,"top rs1_val", false,-1, 31,0);
        tracep->declBus(c+3,"top dnpc", false,-1, 31,0);
        tracep->declBit(c+4,"top wen", false,-1);
        tracep->declBus(c+46,"top waddr", false,-1, 4,0);
        tracep->declBus(c+5,"top wdata", false,-1, 31,0);
        tracep->declBus(c+39,"top i", false,-1, 31,0);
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
        tracep->fullIData(oldp+3,(vlSelf->top__DOT__dnpc),32);
        tracep->fullBit(oldp+4,(vlSelf->top__DOT__wen));
        tracep->fullIData(oldp+5,(vlSelf->top__DOT__wdata),32);
        tracep->fullIData(oldp+6,(vlSelf->top__DOT__pc_r),32);
        tracep->fullIData(oldp+7,(vlSelf->top__DOT__rf[0]),32);
        tracep->fullIData(oldp+8,(vlSelf->top__DOT__rf[1]),32);
        tracep->fullIData(oldp+9,(vlSelf->top__DOT__rf[2]),32);
        tracep->fullIData(oldp+10,(vlSelf->top__DOT__rf[3]),32);
        tracep->fullIData(oldp+11,(vlSelf->top__DOT__rf[4]),32);
        tracep->fullIData(oldp+12,(vlSelf->top__DOT__rf[5]),32);
        tracep->fullIData(oldp+13,(vlSelf->top__DOT__rf[6]),32);
        tracep->fullIData(oldp+14,(vlSelf->top__DOT__rf[7]),32);
        tracep->fullIData(oldp+15,(vlSelf->top__DOT__rf[8]),32);
        tracep->fullIData(oldp+16,(vlSelf->top__DOT__rf[9]),32);
        tracep->fullIData(oldp+17,(vlSelf->top__DOT__rf[10]),32);
        tracep->fullIData(oldp+18,(vlSelf->top__DOT__rf[11]),32);
        tracep->fullIData(oldp+19,(vlSelf->top__DOT__rf[12]),32);
        tracep->fullIData(oldp+20,(vlSelf->top__DOT__rf[13]),32);
        tracep->fullIData(oldp+21,(vlSelf->top__DOT__rf[14]),32);
        tracep->fullIData(oldp+22,(vlSelf->top__DOT__rf[15]),32);
        tracep->fullIData(oldp+23,(vlSelf->top__DOT__rf[16]),32);
        tracep->fullIData(oldp+24,(vlSelf->top__DOT__rf[17]),32);
        tracep->fullIData(oldp+25,(vlSelf->top__DOT__rf[18]),32);
        tracep->fullIData(oldp+26,(vlSelf->top__DOT__rf[19]),32);
        tracep->fullIData(oldp+27,(vlSelf->top__DOT__rf[20]),32);
        tracep->fullIData(oldp+28,(vlSelf->top__DOT__rf[21]),32);
        tracep->fullIData(oldp+29,(vlSelf->top__DOT__rf[22]),32);
        tracep->fullIData(oldp+30,(vlSelf->top__DOT__rf[23]),32);
        tracep->fullIData(oldp+31,(vlSelf->top__DOT__rf[24]),32);
        tracep->fullIData(oldp+32,(vlSelf->top__DOT__rf[25]),32);
        tracep->fullIData(oldp+33,(vlSelf->top__DOT__rf[26]),32);
        tracep->fullIData(oldp+34,(vlSelf->top__DOT__rf[27]),32);
        tracep->fullIData(oldp+35,(vlSelf->top__DOT__rf[28]),32);
        tracep->fullIData(oldp+36,(vlSelf->top__DOT__rf[29]),32);
        tracep->fullIData(oldp+37,(vlSelf->top__DOT__rf[30]),32);
        tracep->fullIData(oldp+38,(vlSelf->top__DOT__rf[31]),32);
        tracep->fullIData(oldp+39,(vlSelf->top__DOT__i),32);
        tracep->fullBit(oldp+40,(vlSelf->clk));
        tracep->fullBit(oldp+41,(vlSelf->rst));
        tracep->fullIData(oldp+42,(vlSelf->pc),32);
        tracep->fullIData(oldp+43,(vlSelf->inst),32);
        tracep->fullCData(oldp+44,((0x7fU & vlSelf->inst)),7);
        tracep->fullCData(oldp+45,((7U & (vlSelf->inst 
                                          >> 0xcU))),3);
        tracep->fullCData(oldp+46,((0x1fU & (vlSelf->inst 
                                             >> 7U))),5);
        tracep->fullCData(oldp+47,((0x1fU & (vlSelf->inst 
                                             >> 0xfU))),5);
    }
}
