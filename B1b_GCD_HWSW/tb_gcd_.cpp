#include <systemc.h>
#include <iostream>
#include "input.h"
#include "gcd_hw.h"
#include "controller.h"

int sc_main(int argc, char* argv[]) {
    // Clock
    sc_clock clk("clk", 10, SC_NS);

    // Signals: InputModule <-> Controller (SW <-> SW)
    sc_signal<sc_uint<8>> a_sig;
    sc_signal<sc_uint<8>> b_sig;
    sc_signal<bool>        valid_sig;
    sc_signal<bool>        ready_sig;

    // Signals: Controller <-> GCD_HW (SW -> HW)
    sc_signal<sc_uint<8>> hw_a_sig;
    sc_signal<sc_uint<8>> hw_b_sig;
    sc_signal<bool>        start_sig;
    sc_signal<bool>        done_sig;
    sc_signal<bool>        idle_sig;
    sc_signal<sc_uint<8>> result_sig;

    // Module instantiation
    InputModule input_mod("InputModule");
    Controller  ctrl_mod("Controller");
    GCD_HW      hw_mod("GCD_HW");

    // Port binding: InputModule
    input_mod.a(a_sig);     input_mod.b(b_sig);
    input_mod.valid(valid_sig); input_mod.ready(ready_sig);
    input_mod.clk(clk);

    // Port binding: Controller
    ctrl_mod.a_in(a_sig);   ctrl_mod.b_in(b_sig);
    ctrl_mod.valid_in(valid_sig); ctrl_mod.ready_out(ready_sig);
    ctrl_mod.hw_a(hw_a_sig); ctrl_mod.hw_b(hw_b_sig);
    ctrl_mod.start_out(start_sig);
    ctrl_mod.done_in(done_sig); ctrl_mod.idle_in(idle_sig);
    ctrl_mod.result_in(result_sig);
    ctrl_mod.clk(clk);

    // Port binding: GCD_HW
    hw_mod.a(hw_a_sig);   hw_mod.b(hw_b_sig);
    hw_mod.start(start_sig);
    hw_mod.done(done_sig); hw_mod.idle(idle_sig);
    hw_mod.result(result_sig);
    hw_mod.clk(clk);

    // VCD trace
    sc_trace_file* tf = sc_create_vcd_trace_file("gcd_hw_sw_waveform");
    if (tf) {
        tf->set_time_unit(1, SC_NS);
        sc_trace(tf, clk,        "clk");
        sc_trace(tf, a_sig,      "A");
        sc_trace(tf, b_sig,      "B");
        sc_trace(tf, valid_sig,  "valid");
        sc_trace(tf, ready_sig,  "ready");
        sc_trace(tf, hw_a_sig,   "HW_A");
        sc_trace(tf, hw_b_sig,   "HW_B");
        sc_trace(tf, start_sig,  "start");
        sc_trace(tf, done_sig,   "done");
        sc_trace(tf, idle_sig,   "idle");
        sc_trace(tf, result_sig, "GCD_result");
    }

    std::cout << "Starting GCD HW/SW simulation..." << std::endl;
    sc_start();
    std::cout << "Simulation ended at: " << sc_time_stamp() << std::endl;

    if (tf) {
        sc_close_vcd_trace_file(tf);
        std::cout << "Waveform: gcd_hw_sw_waveform.vcd" << std::endl;
    }

    return 0;
}
