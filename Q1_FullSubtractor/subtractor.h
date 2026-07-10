#ifndef FULL_SUBTRACTOR_H
#define FULL_SUBTRACTOR_H

#include "systemc.h"

SC_MODULE(FullSubtractor) {
    sc_in<sc_uint<1> > a_in;
    sc_in<sc_uint<1> > b_in;
    sc_in<sc_uint<1> > bin_in;

    sc_out<sc_uint<1> > diff_out;
    sc_out<sc_uint<1> > bout_out;

    void subtract_process();

    SC_CTOR(FullSubtractor);
};

#endif
