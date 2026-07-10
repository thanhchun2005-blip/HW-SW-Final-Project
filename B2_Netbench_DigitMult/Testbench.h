#ifndef TESTBENCH_H
#define TESTBENCH_H

#include <systemc.h>
#include "NN_DigitMult_Hardware.h"

SC_MODULE(Testbench) {
    sc_signal<sc_uint<DIGIT_WIDTH>> b_sig, c_sig;
    sc_signal<bool>                 enable_sig;
    sc_signal<sc_uint<DIGIT_WIDTH>> a0_sig, a1_sig;
    sc_signal<bool>                 done_sig;

    NN_DigitMult_Hardware* hw_module;

    void stimulus();

    SC_CTOR(Testbench);
    ~Testbench();
};

#endif // TESTBENCH_H
