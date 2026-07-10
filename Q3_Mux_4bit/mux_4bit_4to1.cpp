#include "mux_4bit_4to1.h"

mux_4bit_4to1::mux_4bit_4to1(sc_module_name name) :
    sc_module(name),
    mux_inst0("mux_bit_0_inst"),
    mux_inst1("mux_bit_1_inst"),
    mux_inst2("mux_bit_2_inst"),
    mux_inst3("mux_bit_3_inst")
{
    SC_METHOD(split_inputs_proc);
    sensitive << data_in0 << data_in1 << data_in2 << data_in3;

    SC_METHOD(combine_outputs_proc);
    sensitive << s_dout_b0 << s_dout_b1 << s_dout_b2 << s_dout_b3;

    // Connect bit 0
    mux_inst0.i0_in(s_din0_b0);
    mux_inst0.i1_in(s_din1_b0);
    mux_inst0.i2_in(s_din2_b0);
    mux_inst0.i3_in(s_din3_b0);
    mux_inst0.sel_in(sel_in);
    mux_inst0.z_out(s_dout_b0);

    // Connect bit 1
    mux_inst1.i0_in(s_din0_b1);
    mux_inst1.i1_in(s_din1_b1);
    mux_inst1.i2_in(s_din2_b1);
    mux_inst1.i3_in(s_din3_b1);
    mux_inst1.sel_in(sel_in);
    mux_inst1.z_out(s_dout_b1);

    // Connect bit 2
    mux_inst2.i0_in(s_din0_b2);
    mux_inst2.i1_in(s_din1_b2);
    mux_inst2.i2_in(s_din2_b2);
    mux_inst2.i3_in(s_din3_b2);
    mux_inst2.sel_in(sel_in);
    mux_inst2.z_out(s_dout_b2);

    // Connect bit 3
    mux_inst3.i0_in(s_din0_b3);
    mux_inst3.i1_in(s_din1_b3);
    mux_inst3.i2_in(s_din2_b3);
    mux_inst3.i3_in(s_din3_b3);
    mux_inst3.sel_in(sel_in);
    mux_inst3.z_out(s_dout_b3);
}

void mux_4bit_4to1::split_inputs_proc() {
    sc_uint<4> temp_d0 = data_in0.read();
    s_din0_b0.write((temp_d0 >> 0) & 1);
    s_din0_b1.write((temp_d0 >> 1) & 1);
    s_din0_b2.write((temp_d0 >> 2) & 1);
    s_din0_b3.write((temp_d0 >> 3) & 1);

    sc_uint<4> temp_d1 = data_in1.read();
    s_din1_b0.write((temp_d1 >> 0) & 1);
    s_din1_b1.write((temp_d1 >> 1) & 1);
    s_din1_b2.write((temp_d1 >> 2) & 1);
    s_din1_b3.write((temp_d1 >> 3) & 1);

    sc_uint<4> temp_d2 = data_in2.read();
    s_din2_b0.write((temp_d2 >> 0) & 1);
    s_din2_b1.write((temp_d2 >> 1) & 1);
    s_din2_b2.write((temp_d2 >> 2) & 1);
    s_din2_b3.write((temp_d2 >> 3) & 1);

    sc_uint<4> temp_d3 = data_in3.read();
    s_din3_b0.write((temp_d3 >> 0) & 1);
    s_din3_b1.write((temp_d3 >> 1) & 1);
    s_din3_b2.write((temp_d3 >> 2) & 1);
    s_din3_b3.write((temp_d3 >> 3) & 1);
}

void mux_4bit_4to1::combine_outputs_proc() {
    sc_uint<4> temp_val_out =
        (sc_uint<4>(s_dout_b3.read()) << 3) |
        (sc_uint<4>(s_dout_b2.read()) << 2) |
        (sc_uint<4>(s_dout_b1.read()) << 1) |
        (sc_uint<4>(s_dout_b0.read()) << 0);
    data_out.write(temp_val_out);
}
