#ifndef MUX_4BIT_4TO1_H
#define MUX_4BIT_4TO1_H

#include "systemc.h"
#include "mux_1bit_4to1.h"

SC_MODULE(mux_4bit_4to1) {
    sc_in<sc_uint<4> > data_in0;
    sc_in<sc_uint<4> > data_in1;
    sc_in<sc_uint<4> > data_in2;
    sc_in<sc_uint<4> > data_in3;
    sc_in<sc_uint<2> > sel_in;
    sc_out<sc_uint<4> > data_out;

    // Sub-module instances
    mux_1bit_4to1 mux_inst0;
    mux_1bit_4to1 mux_inst1;
    mux_1bit_4to1 mux_inst2;
    mux_1bit_4to1 mux_inst3;

    // Internal signals for bit-sliced inputs
    sc_signal<sc_uint<1> > s_din0_b0, s_din0_b1, s_din0_b2, s_din0_b3;
    sc_signal<sc_uint<1> > s_din1_b0, s_din1_b1, s_din1_b2, s_din1_b3;
    sc_signal<sc_uint<1> > s_din2_b0, s_din2_b1, s_din2_b2, s_din2_b3;
    sc_signal<sc_uint<1> > s_din3_b0, s_din3_b1, s_din3_b2, s_din3_b3;
    sc_signal<sc_uint<1> > s_dout_b0, s_dout_b1, s_dout_b2, s_dout_b3;

    void split_inputs_proc();
    void combine_outputs_proc();

    SC_CTOR(mux_4bit_4to1);
};

#endif // MUX_4BIT_4TO1_H
