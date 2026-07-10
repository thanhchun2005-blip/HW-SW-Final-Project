#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <systemc.h>
#include <iostream>

SC_MODULE(Controller) {
    // Interface with InputModule (SW <-> SW)
    sc_in<sc_uint<8>> a_in;
    sc_in<sc_uint<8>> b_in;
    sc_in<bool>       valid_in;
    sc_out<bool>      ready_out;

    // Interface with GCD_HW (SW -> HW)
    sc_out<sc_uint<8>> hw_a;
    sc_out<sc_uint<8>> hw_b;
    sc_out<bool>       start_out;
    sc_in<bool>        done_in;
    sc_in<bool>        idle_in;
    sc_in<sc_uint<8>>  result_in;

    // Clock
    sc_in<bool> clk;

    void ctrl_process() {
        ready_out.write(false);
        start_out.write(false);
        hw_a.write(0);
        hw_b.write(0);

        wait();
        while (!idle_in.read()) { wait(); }

        while (true) {
            // Step 1: Tell InputModule we are ready
            ready_out.write(true);

            // Step 2: Wait for valid data
            while (!valid_in.read()) { wait(); }
            sc_uint<8> a_val = a_in.read();
            sc_uint<8> b_val = b_in.read();
            ready_out.write(false);
            wait();

            // Step 3: Forward data to GCD_HW, send start
            hw_a.write(a_val);
            hw_b.write(b_val);
            wait();
            start_out.write(true);
            wait();
            start_out.write(false);

            // Step 4: Wait for GCD_HW to finish
            while (!done_in.read()) { wait(); }

            // Step 5: Read and display result
            sc_uint<8> gcd_val = result_in.read();
            std::cout << "[Ctrl ] GCD(" << a_val << ", " << b_val
                      << ") = " << gcd_val << " at " << sc_time_stamp() << std::endl;
            wait();
        }
    }

    SC_CTOR(Controller) {
        SC_THREAD(ctrl_process);
        sensitive << clk.pos();
    }
};

#endif // CONTROLLER_H
