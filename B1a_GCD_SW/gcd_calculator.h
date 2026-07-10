#ifndef GCD_CALCULATOR_H
#define GCD_CALCULATOR_H

#include <systemc.h>
#include <iostream>

SC_MODULE(GCDModule) {
    // Input ports <- InputModule
    sc_in<sc_uint<8>> a;     // Operand A (8-bit)
    sc_in<sc_uint<8>> b;     // Operand B (8-bit)
    sc_in<bool>       valid; // =1: a, b are valid

    // Output ports -> InputModule / Testbench
    sc_out<bool>       ready; // =1: ready for new input
    sc_out<sc_uint<8>> gcd;   // GCD result
    sc_out<bool>       done;  // =1: result valid (1-cycle pulse)

    // Clock
    sc_in<bool> clk;

    void gcd_process() {
        ready.write(true);
        done.write(false);
        gcd.write(0);

        while (true) {
            // IDLE: wait for valid=1
            ready.write(true);
            done.write(false);
            while (!valid.read()) { wait(); }

            sc_uint<8> x = a.read();
            sc_uint<8> y = b.read();
            ready.write(false);
            wait();

            // COMPUTE: Euclid algorithm
            sc_uint<8> result = 0;
            if (x == 0 && y == 0) {
                result = 0;
            } else if (x == 0) {
                result = y;
            } else if (y == 0) {
                result = x;
            } else {
                while (x != y) {
                    if (x > y) x = x - y;
                    else       y = y - x;
                    wait();
                }
                result = x;
            }

            // DONE: output result
            gcd.write(result);
            done.write(true);
            std::cout << "[GCD] GCD(" << a.read() << ", " << b.read()
                      << ") = " << result << " Time=" << sc_time_stamp() << std::endl;
            wait(); // Hold done=1 for 1 clock cycle

            done.write(false);
            wait();
        }
    }

    SC_CTOR(GCDModule) {
        SC_THREAD(gcd_process);
        sensitive << clk.pos();
    }
};

#endif // GCD_CALCULATOR_H
