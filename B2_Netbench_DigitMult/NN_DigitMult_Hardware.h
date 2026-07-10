#ifndef NN_DIGITMULT_HARDWARE_H
#define NN_DIGITMULT_HARDWARE_H

#include <systemc.h>

#define DIGIT_WIDTH  32
#define RESULT_WIDTH 64

SC_MODULE(NN_DigitMult_Hardware) {
    // Inputs
    sc_in<sc_uint<DIGIT_WIDTH>> b, c;
    sc_in<bool>                 enable;

    // Outputs
    sc_out<sc_uint<DIGIT_WIDTH>> a0, a1; // low and high 32-bit of 64-bit product
    sc_out<bool>                 done;

    // Internal
    sc_uint<DIGIT_WIDTH> resultLow, resultHigh;

    // FSM States
    enum State { WAIT, EXECUTE, OUTPUT, FINISH };
    State state;

    void fsm_process();

    SC_CTOR(NN_DigitMult_Hardware);
};

#endif // NN_DIGITMULT_HARDWARE_H
