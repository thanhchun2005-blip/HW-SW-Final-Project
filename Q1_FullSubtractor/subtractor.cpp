#include "subtractor.h"

FullSubtractor::FullSubtractor(sc_module_name name) :
    sc_module(name) {
    SC_METHOD(subtract_process);
    sensitive << a_in << b_in << bin_in;
}

void FullSubtractor::subtract_process() {
    sc_uint<1> a_val   = a_in.read();
    sc_uint<1> b_val   = b_in.read();
    sc_uint<1> bin_val = bin_in.read();

    sc_uint<1> diff_val = a_val ^ b_val ^ bin_val;
    sc_uint<1> bout_val = (~a_val & b_val) | (bin_val & ~(a_val ^ b_val));

    diff_out.write(diff_val);
    bout_out.write(bout_val);
}
