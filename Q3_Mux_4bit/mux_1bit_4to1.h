#ifndef MUX_1BIT_4TO1_H
#define MUX_1BIT_4TO1_H

#include "systemc.h"

SC_MODULE(mux_1bit_4to1) {
    sc_in<sc_uint<1> > i0_in;
    sc_in<sc_uint<1> > i1_in;
    sc_in<sc_uint<1> > i2_in;
    sc_in<sc_uint<1> > i3_in;
    sc_in<sc_uint<2> > sel_in;
    sc_out<sc_uint<1> > z_out;

    void process_mux() {
        sc_uint<2> current_sel = sel_in.read();
        switch (current_sel) {
            case 0: z_out.write(i0_in.read()); break;
            case 1: z_out.write(i1_in.read()); break;
            case 2: z_out.write(i2_in.read()); break;
            case 3: z_out.write(i3_in.read()); break;
            default: z_out.write(0); break;
        }
    }

    mux_1bit_4to1(sc_module_name name) : sc_module(name) {
        SC_HAS_PROCESS(mux_1bit_4to1);
        SC_METHOD(process_mux);
        sensitive << i0_in << i1_in << i2_in << i3_in << sel_in;
    }
};

#endif
