#ifndef GCD_HW_H
#define GCD_HW_H

#include <systemc.h>
#include <iostream>

SC_MODULE(GCD_HW) {
    // Control signals (HW side - ap_ctrl_hs style)
    sc_in<bool>  start; // Pulse: begin GCD computation
    sc_out<bool> done;  // Pulse: result is ready (1 cycle)
    sc_out<bool> idle;  // =1: waiting for start

    // Data signals
    sc_in<sc_uint<8>>  a;      // Operand A (latched at start)
    sc_in<sc_uint<8>>  b;      // Operand B (latched at start)
    sc_out<sc_uint<8>> result; // GCD output

    // Clock
    sc_in<bool> clk;

    void gcd_compute() {
        idle.write(true);
        done.write(false);
        result.write(0);

        while (true) {
            // IDLE: wait for start pulse
            idle.write(true);
            done.write(false);
            while (!start.read()) { wait(); }

            sc_uint<8> x = a.read();
            sc_uint<8> y = b.read();
            idle.write(false);
            wait();

            // COMPUTE: Euclid subtraction
            if (x == 0) {
                // GCD(0, y) = y
            } else if (y == 0) {
                x = x; // GCD(x, 0) = x
            } else {
                while (x != y) {
                    if (x > y) x -= y;
                    else       y -= x;
                    wait();
                }
            }

            sc_uint<8> res = (y == 0) ? x : (x == 0 ? y : x);

            // DONE: output result
            result.write(res);
            done.write(true);
            wait(); // hold done for 1 cycle
            done.write(false);
            wait();
        }
    }

    SC_CTOR(GCD_HW) {
        SC_THREAD(gcd_compute);
        sensitive << clk.pos();
    }
};

#endif // GCD_HW_H
