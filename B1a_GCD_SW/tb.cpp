#include <systemc.h>
#include <iostream>
#include "Input.h"
#include "gcd_calculator.h"

int sc_main(int argc, char* argv[]) {
    // Signals
    sc_signal<sc_uint<8>> a_sig;
    sc_signal<sc_uint<8>> b_sig;
    sc_signal<bool>        valid_sig;
    sc_signal<bool>        ready_sig;
    sc_signal<sc_uint<8>> gcd_sig;
    sc_signal<bool>        done_sig;

    // 10 ns clock
    sc_clock clk("clk", 10, SC_NS);

    // Module instantiation
    InputModule input_mod("InputModule");
    GCDModule   gcd_mod("GCDModule");

    // Port binding
    input_mod.a(a_sig);     input_mod.b(b_sig);
    input_mod.valid(valid_sig); input_mod.ready(ready_sig);
    input_mod.clk(clk);

    gcd_mod.a(a_sig);       gcd_mod.b(b_sig);
    gcd_mod.valid(valid_sig); gcd_mod.ready(ready_sig);
    gcd_mod.gcd(gcd_sig);   gcd_mod.done(done_sig);
    gcd_mod.clk(clk);

    // VCD trace
    sc_trace_file* tf = sc_create_vcd_trace_file("gcd_waveform");
    if (tf) {
        tf->set_time_unit(1, SC_NS);
        sc_trace(tf, clk,       "clk");
        sc_trace(tf, a_sig,     "A");
        sc_trace(tf, b_sig,     "B");
        sc_trace(tf, valid_sig, "valid");
        sc_trace(tf, ready_sig, "ready");
        sc_trace(tf, gcd_sig,   "GCD_result");
        sc_trace(tf, done_sig,  "done");
    }

    std::cout << "Starting SystemC simulation..." << std::endl;
    sc_start();
    std::cout << "Simulation ended at: " << sc_time_stamp() << std::endl;

    if (tf) {
        sc_close_vcd_trace_file(tf);
        std::cout << "Waveform saved to: gcd_waveform.vcd" << std::endl;
    }

    return 0;
}
